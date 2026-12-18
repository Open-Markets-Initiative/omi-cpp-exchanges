#pragma once

// Generated Nse Futures and Options Basic simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Nse Nnf)--> [gateway] --(ipc)--> [engine]
// participants --(Nse Nnf)--> [NnfDirect gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [mtbt] Mtbt market data

#include "protocols/orderentry/Gateway.hpp"
#include "protocols/orderentry/nnfdirect/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/mtbt/PacketPublisher.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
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

        std::puts("nse-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway10001_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway10002_port);
        std::printf("  order-entry  %s:%u  10003's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway10003_port);
        std::printf("  feed Mtbt      %s:%u\n", cfg.mtbt_feed.host.c_str(), (unsigned)cfg.mtbt_feed.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog mtbt_rec("recordings/marketdata/Mtbt.dat");
        net::UdpMulticastPublisher mtbt_mc(cfg.mtbt_feed.host, cfg.mtbt_feed.port);
        sim::mtbt::PacketPublisher mtbt("1", [&](const char* s, std::size_t n) { mtbt_rec(s, n); mtbt_mc(s, n); });

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gateway10001("gateway10001 -> sequencer");
        sim::IpcQueue to_sequencer_gateway10002("gateway10002 -> sequencer");
        sim::IpcQueue to_sequencer_gateway10003("gateway10003 -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gateway10001("engine -> gateway10001");
        sim::IpcQueue to_clients_gateway10002("engine -> gateway10002");
        sim::IpcQueue to_clients_gateway10003("engine -> gateway10003");
        sim::IpcQueue to_mtbt("engine -> mtbt");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (NseFo.Basic.v20260907.Ipc.Transforms.xml).
        sim::IpcEventServer mtbt_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (NseFo.Basic.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(t.aggressor_side.get().value()) == 'B') {
                    auto mtbt_trade_buy_aggressor = sim::to_mtbt_trade_buy_aggressor(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                }
                if (static_cast<char>(t.aggressor_side.get().value()) == 'S') {
                    auto mtbt_trade_sell_aggressor = sim::to_mtbt_trade_sell_aggressor(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                }
                mtbt.flush();
            },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // order_canceled_message -> the feeds its transforms declare (NseFo.Basic.v20260907.Ipc.Transforms.xml).
                auto mtbt_order_cancellation = sim::to_mtbt_order_cancellation(c);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_accepted_message& a) {
                // order_accepted_message -> the feeds its transforms declare (NseFo.Basic.v20260907.Ipc.Transforms.xml).
                if (a.price.get().has_value()) {
                    auto mtbt_new_order = sim::to_mtbt_new_order(a);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // order_eliminated_message -> the feeds its transforms declare (NseFo.Basic.v20260907.Ipc.Transforms.xml).
                if (e.price.get().has_value()) {
                    auto mtbt_order_elimination = sim::to_mtbt_order_elimination(e);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                }
                if (!e.price.get().has_value()) {
                    auto mtbt_order_elimination_market = sim::to_mtbt_order_elimination_market(e);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                }
                mtbt.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // order_replaced_message -> the feeds its transforms declare (NseFo.Basic.v20260907.Ipc.Transforms.xml).
                if (w.price.get().has_value()) {
                    auto mtbt_order_modification = sim::to_mtbt_order_modification(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                }
                if (!w.price.get().has_value()) {
                    auto mtbt_order_modification_market = sim::to_mtbt_order_modification_market(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                }
                mtbt.flush();
            });

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway10001_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_sequencer_gateway10001, b, n);
        };
        sim::orderentry::Gateway<decltype(gateway10001_emit)> gateway10001(gateway10001_emit, 1, 3);
        gateway10001.allow("10001", "maker001");
        gateway10001.allow("10002", "taker001");
        gateway10001.allow("10003", "tester01");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway10001_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway10001.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway10001.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway10001.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway10001.on_event(e); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway10001.on_event(w); });

        // TakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway10002_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_sequencer_gateway10002, b, n);
        };
        sim::orderentry::Gateway<decltype(gateway10002_emit)> gateway10002(gateway10002_emit, 2, 3);
        gateway10002.allow("10001", "maker001");
        gateway10002.allow("10002", "taker001");
        gateway10002.allow("10003", "tester01");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway10002_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway10002.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway10002.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway10002.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway10002.on_event(e); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway10002.on_event(w); });

        // 10003's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway10003_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_sequencer_gateway10003, b, n);
        };
        sim::orderentry::Gateway<decltype(gateway10003_emit)> gateway10003(gateway10003_emit, 3, 3);
        gateway10003.allow("10001", "maker001");
        gateway10003.allow("10002", "taker001");
        gateway10003.allow("10003", "tester01");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway10003_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway10003.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway10003.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway10003.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway10003.on_event(e); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway10003.on_event(w); });

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients_gateway10001, b, n);
            sim::write_blocking(to_clients_gateway10002, b, n);
            sim::write_blocking(to_clients_gateway10003, b, n);
            sim::write_blocking(to_mtbt, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit)> engine_component(event_emit, trades);
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::write_blocking(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gateway10001 -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gateway10001");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "10001", "maker001", makerbasic_send);
        const std::size_t makerbasic_client = gateway10001.connect([&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); });
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/6350880, /*spread*/40, /*size*/300, /*levels*/3, /*tick*/1);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gateway10002 -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gateway10002");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "10002", "taker001", takerbasic_send);
        const std::size_t takerbasic_client = gateway10002.connect([&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); });
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/6350880, /*cross*/80, /*size*/150, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gateway10001_order_entry;
        std::map<int, std::size_t> gateway10001_sessions;
        std::unique_ptr<net::TcpServer> gateway10002_order_entry;
        std::map<int, std::size_t> gateway10002_sessions;
        std::unique_ptr<net::TcpServer> gateway10003_order_entry;
        std::map<int, std::size_t> gateway10003_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gateway10001_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway10001_port);
            gateway10002_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway10002_port);
            gateway10003_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway10003_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(to_sequencer_gateway10001, to_sequencer_gateway10002, to_sequencer_gateway10003); });
        sim::Component mtbt_thread("mtbt", [&] {
            const bool worked = to_mtbt.read([&](std::string_view message) { mtbt_events.on_message(message); });
            // A feed that has published nothing for 3 seconds says its session is alive, or over.
            mtbt.idle();
            return worked;
        });
        sim::Component gateway10001_thread("gateway10001", [&] {
            bool worked = to_clients_gateway10001.read([&](std::string_view message) { gateway10001_events.on_message(message); });
            worked = from_makerbasic.read([&](std::string_view bytes) { gateway10001.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway10001_order_entry) worked = gateway10001_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway10001.on_bytes(gateway10001_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway10001_sessions.find(fd); gone != gateway10001_sessions.end()) {
                    gateway10001.disconnect(gone->second);
                    gateway10001_sessions.erase(gone);
                }
            }, [&](int fd) { gateway10001_sessions.emplace(fd, gateway10001.connect([server = gateway10001_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            return worked;
        });
        sim::Component gateway10002_thread("gateway10002", [&] {
            bool worked = to_clients_gateway10002.read([&](std::string_view message) { gateway10002_events.on_message(message); });
            worked = from_takerbasic.read([&](std::string_view bytes) { gateway10002.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway10002_order_entry) worked = gateway10002_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway10002.on_bytes(gateway10002_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway10002_sessions.find(fd); gone != gateway10002_sessions.end()) {
                    gateway10002.disconnect(gone->second);
                    gateway10002_sessions.erase(gone);
                }
            }, [&](int fd) { gateway10002_sessions.emplace(fd, gateway10002.connect([server = gateway10002_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            return worked;
        });
        sim::Component gateway10003_thread("gateway10003", [&] {
            bool worked = to_clients_gateway10003.read([&](std::string_view message) { gateway10003_events.on_message(message); });
            if (gateway10003_order_entry) worked = gateway10003_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway10003.on_bytes(gateway10003_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway10003_sessions.find(fd); gone != gateway10003_sessions.end()) {
                    gateway10003.disconnect(gone->second);
                    gateway10003_sessions.erase(gone);
                }
            }, [&](int fd) { gateway10003_sessions.emplace(fd, gateway10003.connect([server = gateway10003_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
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

        engine_thread.start();
        sequencer_thread.start();
        mtbt_thread.start();
        gateway10001_thread.start();
        gateway10002_thread.start();
        gateway10003_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gateway10001, &to_sequencer_gateway10002, &to_sequencer_gateway10003, &sequenced, &to_clients_gateway10001, &to_clients_gateway10002, &to_clients_gateway10003, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gateway10001_thread, &gateway10002_thread, &gateway10003_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gateway10001, &to_sequencer_gateway10002, &to_sequencer_gateway10003, &sequenced, &to_clients_gateway10001, &to_clients_gateway10002, &to_clients_gateway10003, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gateway10001_thread, &gateway10002_thread, &gateway10003_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gateway10001, &to_sequencer_gateway10002, &to_sequencer_gateway10003, &sequenced, &to_clients_gateway10001, &to_clients_gateway10002, &to_clients_gateway10003, &to_mtbt, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gateway10001_thread, &gateway10002_thread, &gateway10003_thread, &mtbt_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000)) && settled;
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
        gateway10001_thread.stop();
        to_clients_gateway10001.close();
        from_makerbasic.close();
        gateway10002_thread.stop();
        to_clients_gateway10002.close();
        from_takerbasic.close();
        gateway10003_thread.stop();
        to_clients_gateway10003.close();
        sequencer_thread.stop();
        to_sequencer_gateway10001.close();
        to_sequencer_gateway10002.close();
        to_sequencer_gateway10003.close();
        engine_thread.stop();
        sequenced.close();
        mtbt_thread.stop();
        to_mtbt.close();

        std::printf("nse-simulator: trader %s (%s) entered %llu, canceled %llu, order_confirmation=%llu, order_modification_confirmation=%llu, order_response=%llu, invalid_length_response=%llu, order_cancellation_confirmation_order_entry_body=%llu, trade_confirmation=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? "signed on" : "not signed on",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().order_confirmation_message,
            (unsigned long long)makerbasic.answers().order_modification_confirmation_message,
            (unsigned long long)makerbasic.answers().order_response_message,
            (unsigned long long)makerbasic.answers().invalid_message_length_response_message,
            (unsigned long long)makerbasic.answers().order_cancellation_confirmation_order_entry_body,
            (unsigned long long)makerbasic.answers().trade_confirmation_message);
        std::printf("nse-simulator: trader %s: cancels answered under the number each order was confirmed with - %llu of %llu: %llu confirmed, %llu refused\n", makerbasic.name().c_str(),
                    (unsigned long long)(makerbasic.cancels_confirmed() + makerbasic.cancels_refused()), (unsigned long long)makerbasic.canceled(),
                    (unsigned long long)makerbasic.cancels_confirmed(), (unsigned long long)makerbasic.cancels_refused());
        std::printf("nse-simulator: trader %s (%s) entered %llu, canceled %llu, order_confirmation=%llu, order_modification_confirmation=%llu, order_response=%llu, invalid_length_response=%llu, order_cancellation_confirmation_order_entry_body=%llu, trade_confirmation=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? "signed on" : "not signed on",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().order_confirmation_message,
            (unsigned long long)takerbasic.answers().order_modification_confirmation_message,
            (unsigned long long)takerbasic.answers().order_response_message,
            (unsigned long long)takerbasic.answers().invalid_message_length_response_message,
            (unsigned long long)takerbasic.answers().order_cancellation_confirmation_order_entry_body,
            (unsigned long long)takerbasic.answers().trade_confirmation_message);
        std::printf("nse-simulator: trader %s: cancels answered under the number each order was confirmed with - %llu of %llu: %llu confirmed, %llu refused\n", takerbasic.name().c_str(),
                    (unsigned long long)(takerbasic.cancels_confirmed() + takerbasic.cancels_refused()), (unsigned long long)takerbasic.canceled(),
                    (unsigned long long)takerbasic.cancels_confirmed(), (unsigned long long)takerbasic.cancels_refused());
        std::printf("nse-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
