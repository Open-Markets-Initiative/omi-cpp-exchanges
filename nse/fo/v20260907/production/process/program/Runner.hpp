#pragma once

// Generated Nse Futures and Options Production simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Nse Nnf)--> [gateway] --(ipc)--> [engine]
// participants --(Nse Nnf Direct)--> [NnfDirect gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [mtbt] Mtbt market data

#include "protocols/orderentry/Gateway.hpp"
#include "protocols/orderentry/nnfdirect/Gateway.hpp"
#include "protocols/orderentry/nnfdirect/Router.hpp"
#include "traders/Orders.hpp"
#include "traders/nnfdirect/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/mtbt/PacketPublisher.hpp"
#include "protocols/replay/recovery/ReplayServer.hpp"
#include "protocols/replay/recovery/MtbtRecoveryClient.hpp"
#include "protocols/replay/snapshot/ReplayServer.hpp"
#include "protocols/replay/snapshot/MtbtSnapshotClient.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "protocols/ipc/Routes.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "day/Day.hpp"
#include "operations/Operations.hpp"
#include "restart/Restart.hpp"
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

        std::puts("nse-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u\n", cfg.order_entry.host.c_str(), (unsigned)cfg.order_entry.port);
        std::printf("  order-entry  %s:%u  NnfDirect\n", cfg.order_entry_nnfdirect.host.c_str(), (unsigned)cfg.order_entry_nnfdirect.port);
        std::printf("  feed Mtbt Source1 %s:%u\n", cfg.mtbt_feed_source1.host.c_str(), (unsigned)cfg.mtbt_feed_source1.port);
        std::printf("  feed Mtbt Source2 %s:%u\n", cfg.mtbt_feed_source2.host.c_str(), (unsigned)cfg.mtbt_feed_source2.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog mtbt_rec("recordings/marketdata/Mtbt.dat");
        net::UdpMulticastPublisher mtbt_mc_source1(cfg.mtbt_feed_source1.host, cfg.mtbt_feed_source1.port);
        net::UdpMulticastPublisher mtbt_mc_source2(cfg.mtbt_feed_source2.host, cfg.mtbt_feed_source2.port);
        sim::mtbt::PacketPublisher mtbt("1", [&](const char* s, std::size_t n) { mtbt_rec(s, n); mtbt_mc_source1(s, n); mtbt_mc_source2(s, n); });

        // Replay services: each is served the feed's messages and hands them to its own clients.
        sim::MessageQueue to_recovery("mtbt -> recovery");
        sim::replay::recovery::Server<std::function<void(const char*, std::size_t)>> recovery("1");
        sim::MessageQueue to_snapshot("mtbt -> snapshot");
        sim::replay::snapshot::Server<std::function<void(const char*, std::size_t)>> snapshot("1");

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer("gateway -> sequencer");
        sim::IpcQueue to_sequencer_gatewaynnfdirect("gatewaynnfdirect -> sequencer");
        sim::IpcQueue from_day("scheduler -> sequencer");
        sim::IpcQueue from_operations("operations -> sequencer");
        sim::IpcQueue from_operations_day("operations -> scheduler");
        sim::IpcQueue from_day_operations("scheduler -> operations");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients("engine -> gateway");
        sim::IpcQueue to_clients_gatewaynnfdirect("engine -> gatewaynnfdirect");
        sim::IpcQueue to_mtbt("engine -> mtbt");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
        sim::IpcRouteEventServer mtbt_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(t.aggressor_side.get().value()) == 'B' && static_cast<char>(t.auction.get().value()) != 'O') {
                    auto mtbt_trade_buy_aggressor = sim::to_mtbt_trade_buy_aggressor(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                }
                if (static_cast<char>(t.aggressor_side.get().value()) == 'S' && static_cast<char>(t.auction.get().value()) != 'O') {
                    auto mtbt_trade_sell_aggressor = sim::to_mtbt_trade_sell_aggressor(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                }
                if (static_cast<char>(t.auction.get().value()) == 'O') {
                    auto mtbt_trade_pre_open = sim::to_mtbt_trade_pre_open(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // order_canceled_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(c.display.get().value()) == 'Y' && c.price.get().has_value()) {
                    auto mtbt_order_cancellation = sim::to_mtbt_order_cancellation(c);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                }
                if (!c.price.get().has_value() && static_cast<char>(c.display.get().value()) != 'N') {
                    auto mtbt_order_cancellation_market = sim::to_mtbt_order_cancellation_market(c);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // order_eliminated_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(e.display.get().value()) == 'Y' && e.price.get().has_value()) {
                    auto mtbt_order_elimination = sim::to_mtbt_order_elimination(e);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                }
                if (!e.price.get().has_value() && static_cast<char>(e.display.get().value()) != 'N') {
                    auto mtbt_order_elimination_market = sim::to_mtbt_order_elimination_market(e);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // order_replaced_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && w.price.get().has_value()) {
                    auto mtbt_order_modification = sim::to_mtbt_order_modification(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                }
                if (!w.price.get().has_value() && static_cast<char>(w.display.get().value()) != 'N') {
                    auto mtbt_order_modification_market = sim::to_mtbt_order_modification_market(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                }
                if (w.trigger_price.get().value() != 0) {
                    auto mtbt_order_withheld = sim::to_mtbt_order_withheld(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::trade_broken_message& x) {
                // trade_broken_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(x.aggressor_side.get().value()) == 'B' && static_cast<char>(x.auction.get().value()) != 'O') {
                    auto mtbt_trade_cancel_buy_aggressor = sim::to_mtbt_trade_cancel_buy_aggressor(x);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                }
                if (static_cast<char>(x.aggressor_side.get().value()) == 'S' && static_cast<char>(x.auction.get().value()) != 'O') {
                    auto mtbt_trade_cancel_sell_aggressor = sim::to_mtbt_trade_cancel_sell_aggressor(x);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                }
                if (static_cast<char>(x.auction.get().value()) == 'O') {
                    auto mtbt_trade_cancel_pre_open = sim::to_mtbt_trade_cancel_pre_open(x);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_published_message& o) {
                // order_published_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                auto mtbt_new_order = sim::to_mtbt_new_order(o);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                mtbt.flush();
            });

        // Order entry: each client's session reaches the engine as framed Ipc messages.
        auto gateway_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::nnf_gateway_inbound_sequencer>(to_sequencer, b, n);
        };
        sim::orderentry::Gateway<decltype(gateway_emit)> gateway(gateway_emit, 1, 2);
        gateway.allow("10001", "maker001");
        gateway.allow("10002", "taker001");
        gateway.allow("10003", "direct01");
        gateway.allow("10011", "limit001");
        gateway.allow("10012", "limit002");
        gateway.allow("10013", "close001");
        gateway.allow("10014", "suspend1");
        gateway.allow("10015", "client01");
        gateway.allow("10016", "debar001");
        gateway.allow("10021", "corpmgr1");
        gateway.allow("10022", "branch01");
        gateway.allow("10023", "dealer01");
        gateway.allow("10024", "dealer02");
        gateway.allow("10031", "openval1");
        // Served, it numbers orders from those it keeps: the book a venue started again carries on
        // holds the orders it numbered before.
        if (serve) gateway.keep(cfg.restart_orders + ".gateway");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer client_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });

        // Order entry: each client's session reaches the engine as framed Ipc messages.
        auto gatewaynnfdirect_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::nnf_direct_gateway_inbound_sequencer>(to_sequencer_gatewaynnfdirect, b, n);
        };
        sim::orderentry::nnfdirect::Gateway<decltype(gatewaynnfdirect_emit)> gatewaynnfdirect(gatewaynnfdirect_emit, 2, 2);
        gatewaynnfdirect.allow("10001", "maker001");
        gatewaynnfdirect.allow("10002", "taker001");
        gatewaynnfdirect.allow("10003", "direct01");
        gatewaynnfdirect.allow("10011", "limit001");
        gatewaynnfdirect.allow("10012", "limit002");
        gatewaynnfdirect.allow("10013", "close001");
        gatewaynnfdirect.allow("10014", "suspend1");
        gatewaynnfdirect.allow("10015", "client01");
        gatewaynnfdirect.allow("10016", "debar001");
        gatewaynnfdirect.allow("10021", "corpmgr1");
        gatewaynnfdirect.allow("10022", "branch01");
        gatewaynnfdirect.allow("10023", "dealer01");
        gatewaynnfdirect.allow("10024", "dealer02");
        gatewaynnfdirect.allow("10031", "openval1");
        // The boxes it admits: what each signs on with, and the keys its connection is sealed with.
        gatewaynnfdirect.allow_box(1001u, "12345", "SESSKEY1", "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f", "a0a1a2a3a4a5a6a7", 1LL, "b0b1b2b3b4b5b6b7b8b9babb");
        // Served, it numbers orders from those it keeps: the book a venue started again carries on
        // holds the orders it numbered before.
        if (serve) gatewaynnfdirect.keep(cfg.restart_orders + ".gatewaynnfdirect");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaynnfdirect_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaynnfdirect.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaynnfdirect.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaynnfdirect.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaynnfdirect.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaynnfdirect.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaynnfdirect.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaynnfdirect.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gatewaynnfdirect.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaynnfdirect.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gatewaynnfdirect.on_event(g); });

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::matching_engine_nnf_gateway>(to_clients, b, n);
            sim::routes::carry<sim::routes::matching_engine_nnf_direct_gateway>(to_clients_gatewaynnfdirect, b, n);
            sim::routes::carry<sim::routes::matching_engine_mtbt_feed>(to_mtbt, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit), sim::instruments> engine_component(event_emit, trades);
        engine_component.rule(cfg);   // its trading rules, as the venue's settings give them
        // The trading day: it asks the engine for each change of phase over the Ipc, on a link of
        // its own. A served venue asks on the clock, at the seconds its simulator.ini gives; the
        // startup run asks between its turns.
        auto day_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::trading_day_inbound_sequencer>(from_day, b, n); };
        // Market operations, answered each decision on the market state it asked.
        auto day_answer = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::trading_day_market_operations>(from_day_operations, b, n); };
        sim::components::Day<decltype(day_emit), decltype(day_answer)> day_component(day_emit, day_answer);
        // Served again, the halts it decided before, read back from its first engine's sequencer's journal.
        if (serve) sim::restart::read_journal(cfg.restart_journal, [&](std::string_view m) { day_component.recovered(m); });
        day_component.within(cfg.day_within);   // the seconds each change may be asked for at random past its time
        day_component.off(cfg.day_off);   // the changes the settings turn off for a served day
        // Served, from when its day started: kept the first time, so a venue started again carries
        // its day on rather than starting it over.
        if (serve) day_component.serve(cfg.day_at, sim::restart::day_started(cfg.restart_day));
        // The venue's market operations: what its supervisor asks - a match broken - put in order with the
        // orders bound for the engine, on a link of its own to its sequencer. A served venue listens for the
        // supervisor on the port its simulator.ini gives; the startup run has no supervisor.
        auto operations_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::market_operations_inbound_sequencer>(from_operations, b, n); };
        // A halt, or its lift, asked of the trading day, which decides it.
        auto operations_ask_day = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::market_operations_trading_day>(from_operations_day, b, n); };
        sim::components::Operations<decltype(operations_emit), decltype(operations_ask_day)> operations_component(operations_emit, operations_ask_day);
        if (serve) operations_component.supervise(cfg.supervisor_port);   // the supervisor's requests, where the settings give a port
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::inbound_sequencer_matching_engine>(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);
        // Served, it keeps everything it hands the engine, and carries on the day a journal already
        // there holds: the startup run keeps nothing, so it is the same every time.
        if (serve) sequencer_component.keep(cfg.restart_journal);

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gateway -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gateway");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "10001", "maker001", makerbasic_send);
        makerbasic.orders().trade(sim::instruments[0]);
        const std::size_t makerbasic_client = gateway.connect([&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); });
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/6350880, /*spread*/40, /*size*/300, /*levels*/3, /*tick*/20);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gateway -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gateway");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "10002", "taker001", takerbasic_send);
        takerbasic.orders().trade(sim::instruments[0]);
        const std::size_t takerbasic_client = gateway.connect([&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); });
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/6350880, /*cross*/80, /*size*/150, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();
        sim::MessageQueue to_directmaker("gatewaynnfdirect -> directmaker");
        sim::MessageQueue from_directmaker("directmaker -> gatewaynnfdirect");
        auto directmaker_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_directmaker, b, n); };
        sim::traders::nnfdirect::Trader<decltype(directmaker_send)> directmaker("DirectMaker", "10003", "direct01", directmaker_send);
        directmaker.through(1001u, "12345", "SESSKEY1", "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f", "a0a1a2a3a4a5a6a7", 1LL, "b0b1b2b3b4b5b6b7b8b9babb");
        directmaker.orders().trade(sim::instruments[0]);
        auto directmaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_directmaker, b, n); };
        std::size_t directmaker_client = gatewaynnfdirect.connect(directmaker_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(directmaker.orders())>> directmaker_strategy(/*mid*/6350880, /*spread*/40, /*size*/300, /*levels*/3, /*tick*/20);
        int directmaker_ticks = 0;
        std::chrono::steady_clock::time_point directmaker_paced{};   // when a served trader next orders
        sim::Turn directmaker_turn;
        directmaker.login();

        // The listening socket belongs to the gateway thread; --serve is what opens it.
        std::unique_ptr<net::TcpServer> order_entry;
        std::map<int, std::size_t> sessions;
        std::unique_ptr<net::TcpServer> gatewaynnfdirect_order_entry;
        std::map<int, std::size_t> gatewaynnfdirect_sessions;
        std::unique_ptr<sim::orderentry::nnfdirect::Router<decltype(gatewaynnfdirect)>> gatewaynnfdirect_router;   // where its boxes ask for it, over Tls
        std::unique_ptr<net::TcpServer> recovery_server;
        std::map<int, std::size_t> recovery_sessions;
        std::unique_ptr<net::TcpServer> snapshot_server;
        std::map<int, std::size_t> snapshot_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.order_entry.port);
            gatewaynnfdirect_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry_nnfdirect.host, cfg.order_entry_nnfdirect.port);
            gatewaynnfdirect_router = std::make_unique<sim::orderentry::nnfdirect::Router<decltype(gatewaynnfdirect)>>(gatewaynnfdirect, cfg.order_entry_nnfdirect_router_address, cfg.order_entry_nnfdirect.port, cfg.order_entry_nnfdirect_router.host, cfg.order_entry_nnfdirect_router.port, cfg.order_entry_nnfdirect_router_certificate, cfg.order_entry_nnfdirect_router_key);
            recovery_server = std::make_unique<net::TcpServer>(cfg.recovery_replay_host, cfg.recovery_replay_port);
            snapshot_server = std::make_unique<net::TcpServer>(cfg.snapshot_replay_host, cfg.snapshot_replay_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(to_sequencer, to_sequencer_gatewaynnfdirect, from_day, from_operations); });
        // The trading day reads market operations' requests of the market state, and lifts what is open once its day has ended.
        sim::Component day_thread("day", [&] {
            bool worked = day_component.step();
            worked = from_operations_day.read([&](std::string_view message) { day_component.heard(message); }) || worked;
            if (day_component.due() > 0 && day_component.asked() == day_component.due()) day_component.close();
            return worked;
        });
        sim::Component operations_thread("operations", [&] {
            bool worked = operations_component.step();
            worked = from_day_operations.read([&](std::string_view message) { operations_component.decided(message); }) || worked;
            return worked;
        });
        sim::Component mtbt_thread("mtbt", [&] {
            const bool worked = to_mtbt.read([&](std::string_view message) { mtbt_events.on_message(message); });
            // A feed that has published nothing for 3 seconds says its session is alive, or over.
            mtbt.idle();
            return worked;
        });
        sim::Component recovery_thread("recovery", [&] {
            bool worked = to_recovery.read([&](std::string_view message) { recovery.on_message(message.data(), message.size()); });
            if (recovery_server) worked = recovery_server->poll([&](int fd, std::string_view bytes) {
                recovery.on_bytes(recovery_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = recovery_sessions.find(fd); gone != recovery_sessions.end()) {
                    recovery.disconnect(gone->second);
                    recovery_sessions.erase(gone);
                }
            }, [&](int fd) { recovery_sessions.emplace(fd, recovery.connect([server = recovery_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            recovery.tick();
            for (auto session = recovery_sessions.begin(); session != recovery_sessions.end(); ) {
                if (!recovery.ended(session->second)) { ++session; continue; }
                if (recovery_server && !recovery_server->drained(session->first)) { ++session; continue; }
                if (recovery_server) recovery_server->close(session->first);
                recovery.disconnect(session->second);
                session = recovery_sessions.erase(session);
                worked = true;
            }
            return recovery.pump() || worked;
        });
        sim::Component snapshot_thread("snapshot", [&] {
            bool worked = to_snapshot.read([&](std::string_view message) { snapshot.on_message(message.data(), message.size()); });
            if (snapshot_server) worked = snapshot_server->poll([&](int fd, std::string_view bytes) {
                snapshot.on_bytes(snapshot_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = snapshot_sessions.find(fd); gone != snapshot_sessions.end()) {
                    snapshot.disconnect(gone->second);
                    snapshot_sessions.erase(gone);
                }
            }, [&](int fd) { snapshot_sessions.emplace(fd, snapshot.connect([server = snapshot_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            snapshot.tick();
            for (auto session = snapshot_sessions.begin(); session != snapshot_sessions.end(); ) {
                if (!snapshot.ended(session->second)) { ++session; continue; }
                if (snapshot_server && !snapshot_server->drained(session->first)) { ++session; continue; }
                if (snapshot_server) snapshot_server->close(session->first);
                snapshot.disconnect(session->second);
                session = snapshot_sessions.erase(session);
                worked = true;
            }
            return snapshot.pump() || worked;
        });
        sim::Component gateway_thread("gateway", [&] {
            bool worked = to_clients.read([&](std::string_view message) { client_events.on_message(message); });
            worked = from_makerbasic.read([&](std::string_view bytes) { gateway.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic.read([&](std::string_view bytes) { gateway.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (order_entry) worked = order_entry->poll([&](int fd, std::string_view bytes) {
                gateway.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway.connect([server = order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            return worked;
        });
        sim::Component gatewaynnfdirect_thread("gatewaynnfdirect", [&] {
            bool worked = to_clients_gatewaynnfdirect.read([&](std::string_view message) { gatewaynnfdirect_events.on_message(message); });
            worked = from_directmaker.read([&](std::string_view bytes) { gatewaynnfdirect.on_bytes(directmaker_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewaynnfdirect_order_entry) worked = gatewaynnfdirect_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewaynnfdirect.on_bytes(gatewaynnfdirect_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewaynnfdirect_sessions.find(fd); gone != gatewaynnfdirect_sessions.end()) {
                    gatewaynnfdirect.disconnect(gone->second);
                    gatewaynnfdirect_sessions.erase(gone);
                }
            }, [&](int fd) { gatewaynnfdirect_sessions.emplace(fd, gatewaynnfdirect.connect([server = gatewaynnfdirect_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            if (gatewaynnfdirect_router) worked = gatewaynnfdirect_router->poll() || worked;
            gatewaynnfdirect.tick();
            if (gatewaynnfdirect.ended(directmaker_client)) {
                gatewaynnfdirect.disconnect(directmaker_client);
                directmaker_client = gatewaynnfdirect.connect(directmaker_reply);
                worked = true;
            }
            for (auto session = gatewaynnfdirect_sessions.begin(); session != gatewaynnfdirect_sessions.end(); ) {
                if (!gatewaynnfdirect.ended(session->second)) { ++session; continue; }
                if (gatewaynnfdirect_order_entry) gatewaynnfdirect_order_entry->close(session->first);
                gatewaynnfdirect.disconnect(session->second);
                session = gatewaynnfdirect_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component makerbasic_thread("makerbasic", [&] {
            bool worked = to_makerbasic.read([&](std::string_view bytes) { makerbasic.on_bytes(bytes.data(), bytes.size()); });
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
        sim::Component directmaker_thread("directmaker", [&] {
            bool worked = to_directmaker.read([&](std::string_view bytes) { directmaker.on_bytes(bytes.data(), bytes.size()); });
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (directmaker.logged_in() && sim::clock::paced() >= directmaker_paced) {
                    directmaker_strategy.step(directmaker.orders());
                    ++directmaker_ticks;
                    directmaker_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!directmaker_turn.asked()) return worked;
            if (directmaker.logged_in()) { directmaker_strategy.step(directmaker.orders()); ++directmaker_ticks; }
            directmaker_turn.taken();
            return true;
        });

        engine_thread.start();
        sequencer_thread.start();
        day_thread.start();
        operations_thread.start();
        mtbt_thread.start();
        gateway_thread.start();
        gatewaynnfdirect_thread.start();
        recovery_thread.start();
        snapshot_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();
        directmaker_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer, &to_sequencer_gatewaynnfdirect, &sequenced, &to_clients, &to_clients_gatewaynnfdirect, &from_day, &from_operations, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_directmaker, &from_directmaker, &to_recovery, &to_snapshot }, { &engine_thread, &sequencer_thread, &gateway_thread, &gatewaynnfdirect_thread, &day_thread, &operations_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread, &directmaker_thread, &recovery_thread, &snapshot_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                for (const auto& scheduled : decltype(day_component)::schedule) {
                    if (!(tick == scheduled.tick)) continue;
                    day_component.request(scheduled);
                    settled = sim::quiesce({ &to_sequencer, &to_sequencer_gatewaynnfdirect, &sequenced, &to_clients, &to_clients_gatewaynnfdirect, &from_day, &from_operations, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_directmaker, &from_directmaker, &to_recovery, &to_snapshot }, { &engine_thread, &sequencer_thread, &gateway_thread, &gatewaynnfdirect_thread, &day_thread, &operations_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread, &directmaker_thread, &recovery_thread, &snapshot_thread }, std::chrono::milliseconds(5000)) && settled;
                }
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer, &to_sequencer_gatewaynnfdirect, &sequenced, &to_clients, &to_clients_gatewaynnfdirect, &from_day, &from_operations, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_directmaker, &from_directmaker, &to_recovery, &to_snapshot }, { &engine_thread, &sequencer_thread, &gateway_thread, &gatewaynnfdirect_thread, &day_thread, &operations_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread, &directmaker_thread, &recovery_thread, &snapshot_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer, &to_sequencer_gatewaynnfdirect, &sequenced, &to_clients, &to_clients_gatewaynnfdirect, &from_day, &from_operations, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_directmaker, &from_directmaker, &to_recovery, &to_snapshot }, { &engine_thread, &sequencer_thread, &gateway_thread, &gatewaynnfdirect_thread, &day_thread, &operations_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread, &directmaker_thread, &recovery_thread, &snapshot_thread }, std::chrono::milliseconds(5000)) && settled;
                directmaker_turn.ask();
                settled = directmaker_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer, &to_sequencer_gatewaynnfdirect, &sequenced, &to_clients, &to_clients_gatewaynnfdirect, &from_day, &from_operations, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_directmaker, &from_directmaker, &to_recovery, &to_snapshot }, { &engine_thread, &sequencer_thread, &gateway_thread, &gatewaynnfdirect_thread, &day_thread, &operations_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread, &directmaker_thread, &recovery_thread, &snapshot_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            for (const auto& scheduled : decltype(day_component)::schedule) {
                if (!(scheduled.tick >= 20)) continue;
                day_component.request(scheduled);
                settled = sim::quiesce({ &to_sequencer, &to_sequencer_gatewaynnfdirect, &sequenced, &to_clients, &to_clients_gatewaynnfdirect, &from_day, &from_operations, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_directmaker, &from_directmaker, &to_recovery, &to_snapshot }, { &engine_thread, &sequencer_thread, &gateway_thread, &gatewaynnfdirect_thread, &day_thread, &operations_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread, &directmaker_thread, &recovery_thread, &snapshot_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("nse-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("nse-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("nse-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic_thread.stop();
        to_makerbasic.close();
        takerbasic_thread.stop();
        to_takerbasic.close();
        directmaker_thread.stop();
        to_directmaker.close();
        gateway_thread.stop();
        to_clients.close();
        from_makerbasic.close();
        from_takerbasic.close();
        gatewaynnfdirect_thread.stop();
        to_clients_gatewaynnfdirect.close();
        from_directmaker.close();
        day_thread.stop();
        operations_thread.stop();
        sequencer_thread.stop();
        to_sequencer.close();
        to_sequencer_gatewaynnfdirect.close();
        from_day.close();
        from_operations.close();
        engine_thread.stop();
        sequenced.close();
        mtbt_thread.stop();
        to_mtbt.close();
        recovery_thread.stop();
        to_recovery.close();
        snapshot_thread.stop();
        to_snapshot.close();

        // Recovery self-check: a client that missed the second half of the day asks for it, and is served exactly that run,
        // each message under its own number; one asking past the last message published is refused.
        {
            struct watcher {
                int answer = -1;   // -1 unanswered, 1 accepted, 0 refused
                std::uint64_t messages = 0, first = 0, last = 0;
                bool ordered = true;
                void answered(bool accepted) { answer = accepted ? 1 : 0; }
                void message(std::uint64_t sequence, std::string_view) {
                    if (messages == 0) first = sequence;
                    else if (sequence != last + 1) ordered = false;
                    last = sequence;
                    ++messages;
                }
            };
            auto ask = [&](std::uint64_t from, std::uint64_t to) {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { recovery.on_bytes(session, b, n); };
                sim::replay::recovery::mtbtrecovery::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = recovery.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(recovery.stream(), from, to);
                recovery.pump();
                recovery.disconnect(session);
                return watched;
            };
            const std::uint64_t to = recovery.seen();
            const std::uint64_t from = to / 2 + 1;
            const auto missed = ask(from, to);
            const auto past = ask(to + 1, to + 1);
            std::printf("nse-simulator: Recovery served %llu messages, %llu to %llu%s, of the %llu to %llu asked for%s; asked past the last, %s\n",
                        (unsigned long long)missed.messages, (unsigned long long)missed.first, (unsigned long long)missed.last, missed.ordered ? " in order" : " out of order",
                        (unsigned long long)from, (unsigned long long)to, missed.answer == 1 ? "" : " (refused)", past.answer == 0 ? "refused" : "not refused");
        }
        // Snapshot self-check: a client asks for the book, and is served it as of the last message published.
        {
            struct watcher {
                int answer = -1;   // -1 unanswered, 1 accepted, 0 refused
                std::uint64_t as_of = 0, records = 0, orders = 0;
                void answered(bool accepted) { answer = accepted ? 1 : 0; }
                void snapshot(std::uint64_t last, std::uint64_t count) { as_of = last; records = count; }
                void message(std::string_view) { ++orders; }
            };
            auto ask = [&] {
                watcher watched;
                std::size_t session = 0;
                auto to_service = [&](const char* b, std::size_t n) { snapshot.on_bytes(session, b, n); };
                sim::replay::snapshot::mtbtsnapshot::Client<decltype(to_service), watcher> reader(to_service, watched);
                session = snapshot.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
                reader.request(snapshot.stream());
                snapshot.pump();
                snapshot.disconnect(session);
                return watched;
            };
            const auto served = ask();
            std::printf("nse-simulator: Snapshot served %llu orders (its header says %llu) as of message %llu of %llu%s; %zu resting\n",
                        (unsigned long long)served.orders, (unsigned long long)served.records, (unsigned long long)served.as_of,
                        (unsigned long long)snapshot.seen(), served.answer == 1 ? "" : " (refused)", snapshot.held());
        }

        std::printf("nse-simulator: trader %s (%s) entered %llu, canceled %llu, order_confirmation=%llu, order_response=%llu, order_cancellation_confirmation_order_entry_body=%llu, invalid_length_response=%llu, order_modification_confirmation=%llu, trade_confirmation=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? "signed on" : "not signed on",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().order_confirmation_message,
            (unsigned long long)makerbasic.answers().order_response_message,
            (unsigned long long)makerbasic.answers().order_cancellation_confirmation_order_entry_body,
            (unsigned long long)makerbasic.answers().invalid_message_length_response_message,
            (unsigned long long)makerbasic.answers().order_modification_confirmation_message,
            (unsigned long long)makerbasic.answers().trade_confirmation_message);
        std::printf("nse-simulator: trader %s: cancels answered under the number each order was confirmed with - %llu of %llu: %llu confirmed, %llu refused\n", makerbasic.name().c_str(),
                    (unsigned long long)(makerbasic.cancels_confirmed() + makerbasic.cancels_refused()), (unsigned long long)makerbasic.canceled(),
                    (unsigned long long)makerbasic.cancels_confirmed(), (unsigned long long)makerbasic.cancels_refused());
        std::printf("nse-simulator: trader %s (%s) entered %llu, canceled %llu, order_confirmation=%llu, order_response=%llu, order_cancellation_confirmation_order_entry_body=%llu, invalid_length_response=%llu, order_modification_confirmation=%llu, trade_confirmation=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? "signed on" : "not signed on",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().order_confirmation_message,
            (unsigned long long)takerbasic.answers().order_response_message,
            (unsigned long long)takerbasic.answers().order_cancellation_confirmation_order_entry_body,
            (unsigned long long)takerbasic.answers().invalid_message_length_response_message,
            (unsigned long long)takerbasic.answers().order_modification_confirmation_message,
            (unsigned long long)takerbasic.answers().trade_confirmation_message);
        std::printf("nse-simulator: trader %s: cancels answered under the number each order was confirmed with - %llu of %llu: %llu confirmed, %llu refused\n", takerbasic.name().c_str(),
                    (unsigned long long)(takerbasic.cancels_confirmed() + takerbasic.cancels_refused()), (unsigned long long)takerbasic.canceled(),
                    (unsigned long long)takerbasic.cancels_confirmed(), (unsigned long long)takerbasic.cancels_refused());
        std::printf("nse-simulator: trader %s (%s) entered %llu, canceled %llu, order_confirmation=%llu, order_response=%llu, order_cancellation_confirmation_order_entry_body=%llu, invalid_length_response=%llu, order_modification_confirmation=%llu, trade_confirmation=%llu\n",
                    directmaker.name().c_str(), directmaker.logged_in() ? "signed on" : "not signed on",
                    (unsigned long long)directmaker.entered(), (unsigned long long)directmaker.canceled(),
            (unsigned long long)directmaker.answers().order_confirmation_message,
            (unsigned long long)directmaker.answers().order_response_message,
            (unsigned long long)directmaker.answers().order_cancellation_confirmation_order_entry_body,
            (unsigned long long)directmaker.answers().invalid_message_length_response_message,
            (unsigned long long)directmaker.answers().order_modification_confirmation_message,
            (unsigned long long)directmaker.answers().trade_confirmation_message);
        std::printf("nse-simulator: trader %s: cancels answered under the number each order was confirmed with - %llu of %llu: %llu confirmed, %llu refused\n", directmaker.name().c_str(),
                    (unsigned long long)(directmaker.cancels_confirmed() + directmaker.cancels_refused()), (unsigned long long)directmaker.canceled(),
                    (unsigned long long)directmaker.cancels_confirmed(), (unsigned long long)directmaker.cancels_refused());
        std::printf("nse-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
