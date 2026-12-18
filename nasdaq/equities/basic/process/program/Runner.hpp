#pragma once

// Generated Nasdaq Stock Market Basic simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(SoupBin Tcp)--> [gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [totalview] TotalView market data

#include "protocols/orderentry/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/totalview/PacketPublisher.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "protocols/ipc/Routes.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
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

        std::puts("nasdaq-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymaker1_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytaker1_port);
        std::printf("  order-entry  %s:%u  TESTER's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytester_port);
        std::printf("  feed TotalView %s:%u\n", cfg.totalview_feed.host.c_str(), (unsigned)cfg.totalview_feed.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog totalview_rec("recordings/marketdata/TotalView.dat");
        net::UdpMulticastPublisher totalview_mc(cfg.totalview_feed.host, cfg.totalview_feed.port);
        sim::totalview::PacketPublisher totalview("NSMTV00001", [&](const char* s, std::size_t n) { totalview_rec(s, n); totalview_mc(s, n); });

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gatewaymaker1("gatewaymaker1 -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytaker1("gatewaytaker1 -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytester("gatewaytester -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gatewaymaker1("engine -> gatewaymaker1");
        sim::IpcQueue to_clients_gatewaytaker1("engine -> gatewaytaker1");
        sim::IpcQueue to_clients_gatewaytester("engine -> gatewaytester");
        sim::IpcQueue to_totalview("engine -> totalview");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (NsmEquities.Basic.Ipc.Transforms.xml).
        sim::IpcRouteEventServer totalview_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
                if (t.replaced_order_id.get().value() != 0) {
                    auto totalview_replaced_traded = sim::to_totalview_replaced_traded(t);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                }
                auto totalview_order_executed = sim::to_totalview_order_executed(t);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // order_rested_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
                auto totalview_add_order = sim::to_totalview_add_order(o);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // order_canceled_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
                auto totalview_order_delete = sim::to_totalview_order_delete(c);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // order_replaced_message -> the feeds its transforms declare (NsmEquities.Basic.Ipc.Transforms.xml).
                if (w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replace = sim::to_totalview_order_replace(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                }
                if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_away = sim::to_totalview_order_replaced_away(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                }
                totalview.flush();
            });

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaymaker1_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::basic_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaymaker1, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaymaker1_emit)> gatewaymaker1(gatewaymaker1_emit, 1, 3);
        gatewaymaker1.allow("MAKER1", "maker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaymaker1_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymaker1.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymaker1.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymaker1.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymaker1.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymaker1.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaymaker1.on_event(w); });

        // TakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaytaker1_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::basic_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaytaker1, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytaker1_emit)> gatewaytaker1(gatewaytaker1_emit, 2, 3);
        gatewaytaker1.allow("TAKER1", "taker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytaker1_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytaker1.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytaker1.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytaker1.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytaker1.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytaker1.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytaker1.on_event(w); });

        // TESTER's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaytester_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::basic_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaytester, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytester_emit)> gatewaytester(gatewaytester_emit, 3, 3);
        gatewaytester.allow("TESTER", "tester0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytester_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytester.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytester.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytester.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytester.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytester.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytester.on_event(w); });

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::basic_matching_engine_ouch_gateway>(to_clients_gatewaymaker1, b, n);
            sim::routes::carry<sim::routes::basic_matching_engine_ouch_gateway>(to_clients_gatewaytaker1, b, n);
            sim::routes::carry<sim::routes::basic_matching_engine_ouch_gateway>(to_clients_gatewaytester, b, n);
            sim::routes::carry<sim::routes::basic_matching_engine_total_view_feed>(to_totalview, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit)> engine_component(event_emit, trades);
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::basic_inbound_sequencer_matching_engine>(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gatewaymaker1 -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gatewaymaker1");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "MAKER1", "maker10000", makerbasic_send);
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gatewaymaker1.connect(makerbasic_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/10000, /*spread*/200, /*size*/100, /*levels*/3, /*tick*/100);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gatewaytaker1 -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gatewaytaker1");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "TAKER1", "taker10000", takerbasic_send);
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gatewaytaker1.connect(takerbasic_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/10000, /*cross*/100, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gatewaymaker1_order_entry;
        std::map<int, std::size_t> gatewaymaker1_sessions;
        std::unique_ptr<net::TcpServer> gatewaytaker1_order_entry;
        std::map<int, std::size_t> gatewaytaker1_sessions;
        std::unique_ptr<net::TcpServer> gatewaytester_order_entry;
        std::map<int, std::size_t> gatewaytester_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gatewaymaker1_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaymaker1_port);
            gatewaytaker1_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytaker1_port);
            gatewaytester_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytester_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(to_sequencer_gatewaymaker1, to_sequencer_gatewaytaker1, to_sequencer_gatewaytester); });
        sim::Component totalview_thread("totalview", [&] {
            const bool worked = to_totalview.read([&](std::string_view message) { totalview_events.on_message(message); });
            // A feed that has published nothing for a second says its session is alive, or over.
            totalview.idle();
            return worked;
        });
        sim::Component gatewaymaker1_thread("gatewaymaker1", [&] {
            bool worked = to_clients_gatewaymaker1.read([&](std::string_view message) { gatewaymaker1_events.on_message(message); });
            worked = from_makerbasic.read([&](std::string_view bytes) { gatewaymaker1.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaymaker1_order_entry) worked = gatewaymaker1_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaymaker1.on_bytes(gatewaymaker1_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaymaker1_sessions.find(fd); gone != gatewaymaker1_sessions.end()) {
                    gatewaymaker1.disconnect(gone->second);
                    gatewaymaker1_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaymaker1_sessions.emplace(fd, gatewaymaker1.connect([server = gatewaymaker1_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaymaker1.tick();
            if (gatewaymaker1.ended(makerbasic_client)) {
                gatewaymaker1.disconnect(makerbasic_client);
                makerbasic_client = gatewaymaker1.connect(makerbasic_reply);
                worked = true;
            }
            for (auto session = gatewaymaker1_sessions.begin(); session != gatewaymaker1_sessions.end(); ) {
                if (!gatewaymaker1.ended(session->second)) { ++session; continue; }
                if (gatewaymaker1_order_entry) gatewaymaker1_order_entry->close(session->first);
                gatewaymaker1.disconnect(session->second);
                session = gatewaymaker1_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewaytaker1_thread("gatewaytaker1", [&] {
            bool worked = to_clients_gatewaytaker1.read([&](std::string_view message) { gatewaytaker1_events.on_message(message); });
            worked = from_takerbasic.read([&](std::string_view bytes) { gatewaytaker1.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaytaker1_order_entry) worked = gatewaytaker1_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaytaker1.on_bytes(gatewaytaker1_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaytaker1_sessions.find(fd); gone != gatewaytaker1_sessions.end()) {
                    gatewaytaker1.disconnect(gone->second);
                    gatewaytaker1_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaytaker1_sessions.emplace(fd, gatewaytaker1.connect([server = gatewaytaker1_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaytaker1.tick();
            if (gatewaytaker1.ended(takerbasic_client)) {
                gatewaytaker1.disconnect(takerbasic_client);
                takerbasic_client = gatewaytaker1.connect(takerbasic_reply);
                worked = true;
            }
            for (auto session = gatewaytaker1_sessions.begin(); session != gatewaytaker1_sessions.end(); ) {
                if (!gatewaytaker1.ended(session->second)) { ++session; continue; }
                if (gatewaytaker1_order_entry) gatewaytaker1_order_entry->close(session->first);
                gatewaytaker1.disconnect(session->second);
                session = gatewaytaker1_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewaytester_thread("gatewaytester", [&] {
            bool worked = to_clients_gatewaytester.read([&](std::string_view message) { gatewaytester_events.on_message(message); });
            if (gatewaytester_order_entry) worked = gatewaytester_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaytester.on_bytes(gatewaytester_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaytester_sessions.find(fd); gone != gatewaytester_sessions.end()) {
                    gatewaytester.disconnect(gone->second);
                    gatewaytester_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaytester_sessions.emplace(fd, gatewaytester.connect([server = gatewaytester_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewaytester.tick();
            for (auto session = gatewaytester_sessions.begin(); session != gatewaytester_sessions.end(); ) {
                if (!gatewaytester.ended(session->second)) { ++session; continue; }
                if (gatewaytester_order_entry) gatewaytester_order_entry->close(session->first);
                gatewaytester.disconnect(session->second);
                session = gatewaytester_sessions.erase(session);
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

        // The start of the day, as the TotalView feed starts: before anything else it publishes.
        {
            sim::ipc_ns::phase_announced_message start{};
            start.timestamp.set(sim::send_time_nanos());
            auto totalview_start_of_messages = sim::to_totalview_start_of_messages(start);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_start_of_messages), sizeof totalview_start_of_messages);
            for (const auto instrument : sim::listed_instruments) {
                auto totalview_stock_directory = sim::to_totalview_stock_directory(start, instrument);
                totalview.publish_message(reinterpret_cast<const char*>(&totalview_stock_directory), sizeof totalview_stock_directory);
            }
            auto totalview_start_of_system_hours = sim::to_totalview_start_of_system_hours(start);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_start_of_system_hours), sizeof totalview_start_of_system_hours);
            auto totalview_start_of_market_hours = sim::to_totalview_start_of_market_hours(start);
            totalview.publish_message(reinterpret_cast<const char*>(&totalview_start_of_market_hours), sizeof totalview_start_of_market_hours);
            totalview.flush();
        }
        engine_thread.start();
        sequencer_thread.start();
        totalview_thread.start();
        gatewaymaker1_thread.start();
        gatewaytaker1_thread.start();
        gatewaytester_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gatewaymaker1, &to_sequencer_gatewaytaker1, &to_sequencer_gatewaytester, &sequenced, &to_clients_gatewaymaker1, &to_clients_gatewaytaker1, &to_clients_gatewaytester, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gatewaymaker1_thread, &gatewaytaker1_thread, &gatewaytester_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymaker1, &to_sequencer_gatewaytaker1, &to_sequencer_gatewaytester, &sequenced, &to_clients_gatewaymaker1, &to_clients_gatewaytaker1, &to_clients_gatewaytester, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gatewaymaker1_thread, &gatewaytaker1_thread, &gatewaytester_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymaker1, &to_sequencer_gatewaytaker1, &to_sequencer_gatewaytester, &sequenced, &to_clients_gatewaymaker1, &to_clients_gatewaytaker1, &to_clients_gatewaytester, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gatewaymaker1_thread, &gatewaytaker1_thread, &gatewaytester_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("nasdaq-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("nasdaq-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("nasdaq-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic_thread.stop();
        to_makerbasic.close();
        takerbasic_thread.stop();
        to_takerbasic.close();
        gatewaymaker1_thread.stop();
        to_clients_gatewaymaker1.close();
        from_makerbasic.close();
        gatewaytaker1_thread.stop();
        to_clients_gatewaytaker1.close();
        from_takerbasic.close();
        gatewaytester_thread.stop();
        to_clients_gatewaytester.close();
        sequencer_thread.stop();
        to_sequencer_gatewaymaker1.close();
        to_sequencer_gatewaytaker1.close();
        to_sequencer_gatewaytester.close();
        engine_thread.stop();
        sequenced.close();
        totalview_thread.stop();
        to_totalview.close();

        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, order_accepted=%llu, replaced=%llu, order_executed=%llu, canceled=%llu, rejected_order=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? makerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().order_accepted_message,
            (unsigned long long)makerbasic.answers().replaced_message,
            (unsigned long long)makerbasic.answers().order_executed_message,
            (unsigned long long)makerbasic.answers().canceled_message,
            (unsigned long long)makerbasic.answers().rejected_order_message);
        if (makerbasic.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", makerbasic.name().c_str(),
                        (unsigned long long)makerbasic.silences(), makerbasic.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, order_accepted=%llu, replaced=%llu, order_executed=%llu, canceled=%llu, rejected_order=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? takerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().order_accepted_message,
            (unsigned long long)takerbasic.answers().replaced_message,
            (unsigned long long)takerbasic.answers().order_executed_message,
            (unsigned long long)takerbasic.answers().canceled_message,
            (unsigned long long)takerbasic.answers().rejected_order_message);
        if (takerbasic.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", takerbasic.name().c_str(),
                        (unsigned long long)takerbasic.silences(), takerbasic.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
