#pragma once

// Generated IEX Options Basic simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Fix)--> [gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [deep] Deep market data

#include "protocols/orderentry/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/deep/PacketPublisher.hpp"
#include <memory>
#include "protocols/marketdata/deep/book/Book.hpp"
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

        std::puts("iex-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymaker1_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytaker1_port);
        std::printf("  order-entry  %s:%u  TESTER's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytester_port);
        std::printf("  feed Deep      %s:%u\n", cfg.deep_feed.host.c_str(), (unsigned)cfg.deep_feed.port);
        std::printf("  recording    dir=%s fix-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog deep_rec("recordings/marketdata/Deep.dat");
        net::UdpMulticastPublisher deep_mc(cfg.deep_feed.host, cfg.deep_feed.port);
        sim::deep::PacketPublisher deep("", [&](const char* s, std::size_t n) { deep_rec(s, n); deep_mc(s, n); });
        const auto deep_book_held = std::make_unique<sim::deep::book::MarketByOrder>();   // Iex.IexOptions.Options.Basic.Ipc.MarketByOrder: what the feed says of an order, it reads here
        auto& deep_book = *deep_book_held;

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gatewaymaker1("gatewaymaker1 -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytaker1("gatewaytaker1 -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytester("gatewaytester -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gatewaymaker1("engine -> gatewaymaker1");
        sim::IpcQueue to_clients_gatewaytaker1("engine -> gatewaytaker1");
        sim::IpcQueue to_clients_gatewaytester("engine -> gatewaytester");
        sim::IpcQueue to_deep("engine -> deep");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (IexOptions.Basic.Ipc.Transforms.xml).
        sim::IpcRouteEventServer deep_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // Deep keeps a book of the venue's own messages (Iex.IexOptions.Options.Basic.Ipc.MarketByOrder): it takes the message first.
                const auto deep_booked = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
                // trade_message -> the feeds its transforms declare (IexOptions.Basic.Ipc.Transforms.xml).
                if (t.replaced_order_id.get().value() != 0) {
                    auto deep_replaced_traded = sim::to_deep_replaced_traded(t);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_replaced_traded), sizeof deep_replaced_traded);
                }
                if (deep_booked.reported) {
                    auto deep_order_execution = sim::to_deep_order_execution(t, deep_booked);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_order_execution), sizeof deep_order_execution);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // Deep keeps a book of the venue's own messages (Iex.IexOptions.Options.Basic.Ipc.MarketByOrder): it takes the message first.
                deep_book.order_add(static_cast<sim::deep::book::OrderId>(o.order_id.get().value()), static_cast<sim::deep::book::Key>(o.instrument_id.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deep::book::Side::Bid : sim::deep::book::Side::Ask, static_cast<sim::deep::book::Price>(o.price.get().value()) * sim::deep::book::price_scale(8), static_cast<sim::deep::book::Quantity>(o.quantity.get().value()));
                // order_rested_message -> the feeds its transforms declare (IexOptions.Basic.Ipc.Transforms.xml).
                auto deep_add_order = sim::to_deep_add_order(o);
                deep.publish_message(reinterpret_cast<const char*>(&deep_add_order), sizeof deep_add_order);
                deep.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // Deep keeps a book of the venue's own messages (Iex.IexOptions.Options.Basic.Ipc.MarketByOrder): it takes the message first.
                deep_book.order_delete(static_cast<sim::deep::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexOptions.Basic.Ipc.Transforms.xml).
                auto deep_delete_order = sim::to_deep_delete_order(c);
                deep.publish_message(reinterpret_cast<const char*>(&deep_delete_order), sizeof deep_delete_order);
                deep.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // Deep keeps a book of the venue's own messages (Iex.IexOptions.Options.Basic.Ipc.MarketByOrder): it takes the message first.
                deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value()));
                if (static_cast<char>(w.arrival.get().value()) == 'N') { deep_book.order_add(static_cast<sim::deep::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deep::book::Key>(w.instrument_id.get().value()), static_cast<char>(w.side.get().value()) == 'B' ? sim::deep::book::Side::Bid : sim::deep::book::Side::Ask, static_cast<sim::deep::book::Price>(w.price.get().value()) * sim::deep::book::price_scale(8), static_cast<sim::deep::book::Quantity>(w.quantity.get().value())); }
                // order_replaced_message -> the feeds its transforms declare (IexOptions.Basic.Ipc.Transforms.xml).
                if (static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deep_replaced_delete = sim::to_deep_replaced_delete(w);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_replaced_delete), sizeof deep_replaced_delete);
                }
                if (w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deep_replaced_add = sim::to_deep_replaced_add(w);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_replaced_add), sizeof deep_replaced_add);
                }
                deep.flush();
            });

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaymaker1_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::basic_fix_gateway_inbound_sequencer>(to_sequencer_gatewaymaker1, b, n);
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
            sim::routes::carry<sim::routes::basic_fix_gateway_inbound_sequencer>(to_sequencer_gatewaytaker1, b, n);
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
            sim::routes::carry<sim::routes::basic_fix_gateway_inbound_sequencer>(to_sequencer_gatewaytester, b, n);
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
            sim::routes::carry<sim::routes::basic_matching_engine_fix_gateway>(to_clients_gatewaymaker1, b, n);
            sim::routes::carry<sim::routes::basic_matching_engine_fix_gateway>(to_clients_gatewaytaker1, b, n);
            sim::routes::carry<sim::routes::basic_matching_engine_fix_gateway>(to_clients_gatewaytester, b, n);
            sim::routes::carry<sim::routes::basic_matching_engine_deep_feed>(to_deep, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit), sim::instruments> engine_component(event_emit, trades);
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
        makerbasic.orders().trade(sim::instruments[0]);
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gatewaymaker1.connect(makerbasic_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/1000000000, /*spread*/10000000, /*size*/10, /*levels*/3, /*tick*/5000000);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gatewaytaker1 -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gatewaytaker1");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "TAKER1", "taker10000", takerbasic_send);
        takerbasic.orders().trade(sim::instruments[0]);
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gatewaytaker1.connect(takerbasic_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/1000000000, /*cross*/20000000, /*size*/5, /*period*/3);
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
        sim::Component deep_thread("deep", [&] {
            return to_deep.read([&](std::string_view message) { deep_events.on_message(message); });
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

        // The start of the day, as the Deep feed starts: before anything else it publishes.
        {
            sim::ipc_ns::phase_announced_message start{};
            start.timestamp.set(sim::send_time_nanos());
            for (const auto instrument : sim::listed_instruments) {
                auto deep_symbol_mapping = sim::to_deep_symbol_mapping(start, instrument);
                deep.publish_message(reinterpret_cast<const char*>(&deep_symbol_mapping), sizeof deep_symbol_mapping);
            }
            for (const auto instrument : sim::listed_instruments) {
                auto deep_trading_status = sim::to_deep_trading_status(start, instrument);
                deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
            }
            deep.flush();
        }
        engine_thread.start();
        sequencer_thread.start();
        deep_thread.start();
        gatewaymaker1_thread.start();
        gatewaytaker1_thread.start();
        gatewaytester_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gatewaymaker1, &to_sequencer_gatewaytaker1, &to_sequencer_gatewaytester, &sequenced, &to_clients_gatewaymaker1, &to_clients_gatewaytaker1, &to_clients_gatewaytester, &to_deep, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gatewaymaker1_thread, &gatewaytaker1_thread, &gatewaytester_thread, &deep_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymaker1, &to_sequencer_gatewaytaker1, &to_sequencer_gatewaytester, &sequenced, &to_clients_gatewaymaker1, &to_clients_gatewaytaker1, &to_clients_gatewaytester, &to_deep, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gatewaymaker1_thread, &gatewaytaker1_thread, &gatewaytester_thread, &deep_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymaker1, &to_sequencer_gatewaytaker1, &to_sequencer_gatewaytester, &sequenced, &to_clients_gatewaymaker1, &to_clients_gatewaytaker1, &to_clients_gatewaytester, &to_deep, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic }, { &engine_thread, &sequencer_thread, &gatewaymaker1_thread, &gatewaytaker1_thread, &gatewaytester_thread, &deep_thread, &makerbasic_thread, &takerbasic_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("iex-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("iex-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("iex-simulator: stopping");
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
        deep_thread.stop();
        to_deep.close();

        std::printf("iex-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, OrderCancelReject=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? makerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().ExecutionReport,
            (unsigned long long)makerbasic.answers().OrderCancelReject);
        std::printf("iex-simulator: trader %s (%s) entered %llu, canceled %llu, ExecutionReport=%llu, OrderCancelReject=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? takerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().ExecutionReport,
            (unsigned long long)takerbasic.answers().OrderCancelReject);
        std::printf("iex-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
