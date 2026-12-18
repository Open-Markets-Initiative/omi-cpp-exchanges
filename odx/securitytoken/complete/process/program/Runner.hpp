#pragma once

// Generated Odx Security Token Complete simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Fix)--> [gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [itch] Itch market data

#include "protocols/orderentry/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/itch/PacketPublisher.hpp"
#include "protocols/replay/itchtcp/ReplayServer.hpp"
#include "protocols/replay/itchtcp/SoupBinClient.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "protocols/ipc/Routes.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "day/Day.hpp"
#include "MarketDataLog.hpp"
#include "SimulatorConfiguration.hpp"
#include "net/Network.hpp"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <csignal>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <type_traits>

#include "Settings.hpp"

namespace program {

// --serve runs until interrupted; the handler only asks, the run does the stopping.
inline std::atomic<bool> serving{true};
inline void on_interrupt(int) { serving.store(false, std::memory_order_release); }

// The venue's run, from its options: the startup run, or with --serve the live venue.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;
        const bool serve = options.serve;

        std::puts("odx-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymakerbasic_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytakerbasic_port);
        std::printf("  feed Itch      %s:%u\n", cfg.itch_feed.host.c_str(), (unsigned)cfg.itch_feed.port);
        std::printf("  recording    dir=%s fix-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog itch_rec("recordings/marketdata/Itch.dat");
        sim::itch::PacketPublisher itch("ODXSTDAY01", [&](const char* s, std::size_t n) { itch_rec(s, n); });
        sim::ItchSeconds itch_seconds;   // the second its seconds message last said

        // Replay services: each is served the feed's messages and hands them to its own clients.
        sim::MessageQueue to_itchtcp("itch -> itchtcp");
        sim::replay::itchtcp::Server<std::function<void(const char*, std::size_t)>, sim::clock::Nanos> itchtcp("ODXSTDAY01");
        itchtcp.allow("MAKER1", "maker10000");
        itchtcp.allow("TAKER1", "taker10000");
        itchtcp.allow("TESTER", "tester0000");

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer");
        sim::IpcQueue from_day("scheduler -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gatewaymakerbasic("engine -> gatewaymakerbasic");
        sim::IpcQueue to_clients_gatewaytakerbasic("engine -> gatewaytakerbasic");
        sim::IpcQueue to_itch("engine -> itch");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (OdxSecurityToken.Ipc.Transforms.xml).
        sim::IpcRouteEventServer itch_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_order_executed_with_price = sim::to_itch_order_executed_with_price(t);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_order_executed_with_price), sizeof itch_order_executed_with_price);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_executed_with_price), sizeof itch_order_executed_with_price);
                }
                if (static_cast<char>(t.auction.get().value()) != 'N') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_crossed_sell = sim::to_itch_crossed_sell(t);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_crossed_sell), sizeof itch_crossed_sell);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_crossed_sell), sizeof itch_crossed_sell);
                }
                if (static_cast<char>(t.auction.get().value()) != 'N') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(t, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_crossed_buy = sim::to_itch_crossed_buy(t);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_crossed_buy), sizeof itch_crossed_buy);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_crossed_buy), sizeof itch_crossed_buy);
                }
                itch.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // order_rested_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(o, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_order_added = sim::to_itch_order_added(o);
                itch.publish_message(reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_added), sizeof itch_order_added);
                itch.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // order_canceled_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(c, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_order_deleted = sim::to_itch_order_deleted(c);
                itch.publish_message(reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_deleted), sizeof itch_order_deleted);
                itch.flush();
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // order_eliminated_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(e, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_order_expired = sim::to_itch_order_expired(e);
                itch.publish_message(reinterpret_cast<const char*>(&itch_order_expired), sizeof itch_order_expired);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_expired), sizeof itch_order_expired);
                itch.flush();
            },
            [&](const sim::ipc_ns::phase_announced_message& s) {
                // phase_announced_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if ((static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'C')) {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_system_event = sim::to_itch_system_event(s);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_system_event), sizeof itch_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    // A message for each tick of the table the instrument is listed under.
                    for (const auto& tick : sim::ticks_of_ticktable(s.orderbook.get_trimmed().value())) {
                        auto itch_price_tick_size = sim::to_itch_price_tick_size(s, tick);
                        itch.publish_message(reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_price_tick_size), sizeof itch_price_tick_size);
                    }
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_orderbook_directory = sim::to_itch_orderbook_directory(s);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_orderbook_directory), sizeof itch_orderbook_directory);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'V' || static_cast<char>(s.announcement.get().value()) == 'T')) {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_trading_state = sim::to_itch_trading_state(s);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_trading_state), sizeof itch_trading_state);
                }
                if ((static_cast<char>(s.announcement.get().value()) == '1' || static_cast<char>(s.announcement.get().value()) == '2' || static_cast<char>(s.announcement.get().value()) == '3' || static_cast<char>(s.announcement.get().value()) == '4' || static_cast<char>(s.announcement.get().value()) == '5' || static_cast<char>(s.announcement.get().value()) == '6' || static_cast<char>(s.announcement.get().value()) == '7' || static_cast<char>(s.announcement.get().value()) == '8')) {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(s, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_order_book_state = sim::to_itch_order_book_state(s);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_order_book_state), sizeof itch_order_book_state);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_order_book_state), sizeof itch_order_book_state);
                }
                itch.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                // cross_completed_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(q, itch_second)) {
                    itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                }
                auto itch_equilibrium_crossed = sim::to_itch_equilibrium_crossed(q);
                itch.publish_message(reinterpret_cast<const char*>(&itch_equilibrium_crossed), sizeof itch_equilibrium_crossed);
                sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_equilibrium_crossed), sizeof itch_equilibrium_crossed);
                itch.flush();
            },
            [&](const sim::ipc_ns::imbalance_indicated_message& i) {
                // imbalance_indicated_message -> the feeds its transforms declare (OdxSecurityToken.Ipc.Transforms.xml).
                if (static_cast<char>(i.imbalance_direction.get().value()) != 'O') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(i, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_equilibrium_price = sim::to_itch_equilibrium_price(i);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_equilibrium_price), sizeof itch_equilibrium_price);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_equilibrium_price), sizeof itch_equilibrium_price);
                }
                if (static_cast<char>(i.imbalance_direction.get().value()) == 'O') {
                    if (odx::odxsecuritytoken::pts::itch::v1_2::seconds_message itch_second{}; itch_seconds.due(i, itch_second)) {
                        itch.publish_message(reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                        sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_second), sizeof itch_second);
                    }
                    auto itch_equilibrium_none = sim::to_itch_equilibrium_none(i);
                    itch.publish_message(reinterpret_cast<const char*>(&itch_equilibrium_none), sizeof itch_equilibrium_none);
                    sim::write_blocking(to_itchtcp, reinterpret_cast<const char*>(&itch_equilibrium_none), sizeof itch_equilibrium_none);
                }
                itch.flush();
            });

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_fix_gateway_inbound_sequencer>(to_sequencer_gatewaymakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 2);
        gatewaymakerbasic.allow("MAKER1", "maker10000");
        gatewaymakerbasic.allow("TESTER", "tester0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaymakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymakerbasic.on_event(j); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gatewaymakerbasic.on_event(k); });

        // TakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_fix_gateway_inbound_sequencer>(to_sequencer_gatewaytakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytakerbasic_emit)> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 2);
        gatewaytakerbasic.allow("TAKER1", "taker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytakerbasic.on_event(j); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gatewaytakerbasic.on_event(k); });

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_matching_engine_fix_gateway>(to_clients_gatewaymakerbasic, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_fix_gateway>(to_clients_gatewaytakerbasic, b, n);
            sim::routes::carry<sim::routes::complete_matching_engine_itch_feed>(to_itch, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit)> engine_component(event_emit, trades);
        // The trading day: it asks the engine for each change of phase over the Ipc, on a link of
        // its own. A served venue asks on the clock, at the seconds its simulator.ini gives; the
        // startup run asks between its turns.
        auto day_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::complete_trading_day_inbound_sequencer>(from_day, b, n); };
        sim::components::Day<decltype(day_emit)> day_component(day_emit);
        day_component.off(cfg.day_off);   // the changes the settings turn off for a served day
        if (serve) day_component.serve(cfg.day_at);
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gatewaymakerbasic -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gatewaymakerbasic");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "MAKER1", "maker10000", makerbasic_send);
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/100000, /*spread*/200, /*size*/100, /*levels*/3, /*tick*/100);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gatewaytakerbasic -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gatewaytakerbasic");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "TAKER1", "taker10000", takerbasic_send);
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gatewaytakerbasic.connect(takerbasic_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/100000, /*cross*/400, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gatewaymakerbasic_order_entry;
        std::map<int, std::size_t> gatewaymakerbasic_sessions;
        std::unique_ptr<net::TcpServer> gatewaytakerbasic_order_entry;
        std::map<int, std::size_t> gatewaytakerbasic_sessions;
        std::unique_ptr<net::TcpServer> itchtcp_server;
        std::map<int, std::size_t> itchtcp_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gatewaymakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaymakerbasic_port);
            gatewaytakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytakerbasic_port);
            itchtcp_server = std::make_unique<net::TcpServer>(cfg.itchtcp_replay_host, cfg.itchtcp_replay_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, from_day); });
        sim::Component day_thread("day", [&] { return day_component.step(); });
        sim::Component itch_thread("itch", [&] {
            return to_itch.read([&](std::string_view message) { itch_events.on_message(message); });
        });
        sim::Component itchtcp_thread("itchtcp", [&] {
            bool worked = to_itchtcp.read([&](std::string_view message) { itchtcp.on_message(message.data(), message.size()); });
            if (itchtcp_server) worked = itchtcp_server->poll([&](int fd, std::string_view bytes) {
                itchtcp.on_bytes(itchtcp_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = itchtcp_sessions.find(fd); gone != itchtcp_sessions.end()) {
                    itchtcp.disconnect(gone->second);
                    itchtcp_sessions.erase(gone);
                }
            }, [&](int fd) { itchtcp_sessions.emplace(fd, itchtcp.connect([server = itchtcp_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            itchtcp.tick();
            for (auto session = itchtcp_sessions.begin(); session != itchtcp_sessions.end(); ) {
                if (!itchtcp.ended(session->second)) { ++session; continue; }
                if (itchtcp_server) itchtcp_server->close(session->first);
                itchtcp.disconnect(session->second);
                session = itchtcp_sessions.erase(session);
                worked = true;
            }
            return itchtcp.pump() || worked;
        });
        sim::Component gatewaymakerbasic_thread("gatewaymakerbasic", [&] {
            bool worked = to_clients_gatewaymakerbasic.read([&](std::string_view message) { gatewaymakerbasic_events.on_message(message); });
            worked = from_makerbasic.read([&](std::string_view bytes) { gatewaymakerbasic.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaymakerbasic_order_entry) worked = gatewaymakerbasic_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaymakerbasic.on_bytes(gatewaymakerbasic_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaymakerbasic_sessions.find(fd); gone != gatewaymakerbasic_sessions.end()) {
                    gatewaymakerbasic.disconnect(gone->second);
                    gatewaymakerbasic_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaymakerbasic_sessions.emplace(fd, gatewaymakerbasic.connect([server = gatewaymakerbasic_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaymakerbasic.tick();
            if (gatewaymakerbasic.ended(makerbasic_client)) {
                gatewaymakerbasic.disconnect(makerbasic_client);
                makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);
                worked = true;
            }
            for (auto session = gatewaymakerbasic_sessions.begin(); session != gatewaymakerbasic_sessions.end(); ) {
                if (!gatewaymakerbasic.ended(session->second)) { ++session; continue; }
                if (gatewaymakerbasic_order_entry) gatewaymakerbasic_order_entry->close(session->first);
                gatewaymakerbasic.disconnect(session->second);
                session = gatewaymakerbasic_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewaytakerbasic_thread("gatewaytakerbasic", [&] {
            bool worked = to_clients_gatewaytakerbasic.read([&](std::string_view message) { gatewaytakerbasic_events.on_message(message); });
            worked = from_takerbasic.read([&](std::string_view bytes) { gatewaytakerbasic.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaytakerbasic_order_entry) worked = gatewaytakerbasic_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaytakerbasic.on_bytes(gatewaytakerbasic_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaytakerbasic_sessions.find(fd); gone != gatewaytakerbasic_sessions.end()) {
                    gatewaytakerbasic.disconnect(gone->second);
                    gatewaytakerbasic_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaytakerbasic_sessions.emplace(fd, gatewaytakerbasic.connect([server = gatewaytakerbasic_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaytakerbasic.tick();
            if (gatewaytakerbasic.ended(takerbasic_client)) {
                gatewaytakerbasic.disconnect(takerbasic_client);
                takerbasic_client = gatewaytakerbasic.connect(takerbasic_reply);
                worked = true;
            }
            for (auto session = gatewaytakerbasic_sessions.begin(); session != gatewaytakerbasic_sessions.end(); ) {
                if (!gatewaytakerbasic.ended(session->second)) { ++session; continue; }
                if (gatewaytakerbasic_order_entry) gatewaytakerbasic_order_entry->close(session->first);
                gatewaytakerbasic.disconnect(session->second);
                session = gatewaytakerbasic_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component makerbasic_thread("makerbasic", [&] {
            bool worked = to_makerbasic.read([&](std::string_view bytes) { makerbasic.on_bytes(bytes.data(), bytes.size()); });
            makerbasic.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (makerbasic.logged_in() && sim::clock::paced() >= makerbasic_paced) {
                    makerbasic_strategy.step(makerbasic.orders());
                    ++makerbasic_ticks;
                    makerbasic_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!makerbasic_turn.asked()) return worked;
            if (makerbasic.logged_in()) { makerbasic_strategy.step(makerbasic.orders()); ++makerbasic_ticks; }
            makerbasic_turn.taken();
            return true;
        });
        sim::Component takerbasic_thread("takerbasic", [&] {
            bool worked = to_takerbasic.read([&](std::string_view bytes) { takerbasic.on_bytes(bytes.data(), bytes.size()); });
            takerbasic.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (takerbasic.logged_in() && sim::clock::paced() >= takerbasic_paced) {
                    takerbasic_strategy.step(takerbasic.orders());
                    ++takerbasic_ticks;
                    takerbasic_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!takerbasic_turn.asked()) return worked;
            if (takerbasic.logged_in()) { takerbasic_strategy.step(takerbasic.orders()); ++takerbasic_ticks; }
            takerbasic_turn.taken();
            return true;
        });

        engine_thread.start();
        sequencer_thread.start();
        day_thread.start();
        itch_thread.start();
        gatewaymakerbasic_thread.start();
        gatewaytakerbasic_thread.start();
        itchtcp_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_day, &to_itch, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_itchtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &day_thread, &itch_thread, &makerbasic_thread, &takerbasic_thread, &itchtcp_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                for (const auto& scheduled : decltype(day_component)::schedule) {
                    if (!(tick == scheduled.tick)) continue;
                    day_component.request(scheduled);
                    settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_day, &to_itch, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_itchtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &day_thread, &itch_thread, &makerbasic_thread, &takerbasic_thread, &itchtcp_thread }, std::chrono::milliseconds(5000)) && settled;
                }
                day_component.indicate();
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_day, &to_itch, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_itchtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &day_thread, &itch_thread, &makerbasic_thread, &takerbasic_thread, &itchtcp_thread }, std::chrono::milliseconds(5000)) && settled;
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_day, &to_itch, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_itchtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &day_thread, &itch_thread, &makerbasic_thread, &takerbasic_thread, &itchtcp_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_day, &to_itch, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_itchtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &day_thread, &itch_thread, &makerbasic_thread, &takerbasic_thread, &itchtcp_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            for (const auto& scheduled : decltype(day_component)::schedule) {
                if (!(scheduled.tick >= 20)) continue;
                day_component.request(scheduled);
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &from_day, &to_itch, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_itchtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &day_thread, &itch_thread, &makerbasic_thread, &takerbasic_thread, &itchtcp_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("odx-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("odx-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("odx-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic_thread.stop();
        to_makerbasic.close();
        takerbasic_thread.stop();
        to_takerbasic.close();
        gatewaymakerbasic_thread.stop();
        to_clients_gatewaymakerbasic.close();
        from_makerbasic.close();
        gatewaytakerbasic_thread.stop();
        to_clients_gatewaytakerbasic.close();
        from_takerbasic.close();
        day_thread.stop();
        sequencer_thread.stop();
        to_sequencer_gatewaymakerbasic.close();
        to_sequencer_gatewaytakerbasic.close();
        from_day.close();
        engine_thread.stop();
        sequenced.close();
        itch_thread.stop();
        to_itch.close();
        itchtcp_thread.stop();
        to_itchtcp.close();

        // ItchTcp self-check: a client logs in and is served the stream.
        {
            struct watcher {
                std::uint64_t messages = 0;
                std::uint64_t resume = 0;
                bool over = false;
                char refused = 0;
                void accepted(std::string_view, std::uint64_t sequence) { resume = sequence; }
                void rejected(sim::replay::itchtcp::soupbin::status reason) { refused = static_cast<char>(reason); }
                void message(std::string_view) { ++messages; }
                void ended() { over = true; }
                void silent() { over = true; }
            } watched;
            std::size_t session = 0;
            auto to_service = [&](const char* b, std::size_t n) { itchtcp.on_bytes(session, b, n); };
            sim::replay::itchtcp::soupbin::Client<decltype(to_service), watcher> reader(to_service, watched);
            session = itchtcp.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
            reader.login("MAKER1", "maker10000", {}, 1);   // from the first message of the session
            itchtcp.pump();
            std::printf("odx-simulator: ItchTcp served %llu messages%s, resume from %llu\n",
                        (unsigned long long)watched.messages, watched.over ? " then ended the session" : "", (unsigned long long)watched.resume);
        }

        std::printf("odx-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, OrderCancelReject=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? makerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().ExecutionReport,
            (unsigned long long)makerbasic.answers().OrderCancelReject);
        std::printf("odx-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, OrderCancelReject=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? takerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().ExecutionReport,
            (unsigned long long)takerbasic.answers().OrderCancelReject);
        std::printf("odx-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
