#pragma once

// Generated Nasdaq Stock Market Open simulator — entry point.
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
#include "traders/CaptureQuotes.hpp"
#include "traders/CaptureRequests.hpp"
#include "protocols/marketdata/totalview/PacketPublisher.hpp"
#include "protocols/replay/glimpse/ReplayServer.hpp"
#include "protocols/replay/glimpse/SoupBinClient.hpp"
#include "protocols/replay/totalviewtcp/ReplayServer.hpp"
#include "protocols/replay/totalviewtcp/SoupBinClient.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "protocols/ipc/Routes.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "store/Store.hpp"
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
        std::printf("  order-entry  %s:%u  MakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymakerbasic_port);
        std::printf("  order-entry  %s:%u  TakerBasic's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytakerbasic_port);
        std::printf("  order-entry  %s:%u  Replay's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayreplay_port);
        std::printf("  order-entry  %s:%u  Requests's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayrequests_port);
        std::printf("  feed TotalView %s:%u\n", cfg.totalview_feed.host.c_str(), (unsigned)cfg.totalview_feed.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog totalview_rec("recordings/marketdata/TotalView.dat");
        net::UdpMulticastPublisher totalview_mc(cfg.totalview_feed.host, cfg.totalview_feed.port);
        sim::totalview::PacketPublisher totalview("NSMTV00001", [&](const char* s, std::size_t n) { totalview_rec(s, n); totalview_mc(s, n); });

        // Replay services: each is served the feed's messages and hands them to its own clients.
        sim::MessageQueue to_glimpse("totalview -> glimpse");
        sim::replay::glimpse::Server<std::function<void(const char*, std::size_t)>, sim::clock::Nanos> glimpse("NSMGL00001");
        glimpse.allow("MAKER1", "maker10000");
        glimpse.allow("TAKER1", "taker10000");
        glimpse.allow("REPLAY", "replay0000");
        glimpse.allow("ASKER1", "asker10000");
        sim::MessageQueue to_totalviewtcp("totalview -> totalviewtcp");
        sim::replay::totalviewtcp::Server<std::function<void(const char*, std::size_t)>, sim::clock::Nanos> totalviewtcp("NSMTV00001");
        totalviewtcp.allow("MAKER1", "maker10000");
        totalviewtcp.allow("TAKER1", "taker10000");
        totalviewtcp.allow("REPLAY", "replay0000");
        totalviewtcp.allow("ASKER1", "asker10000");

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::IpcQueue to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer");
        sim::IpcQueue to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer");
        sim::IpcQueue to_sequencer_gatewayreplay("gatewayreplay -> sequencer");
        sim::IpcQueue to_sequencer_gatewayrequests("gatewayrequests -> sequencer");
        sim::IpcQueue from_store("store -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_gatewaymakerbasic("engine -> gatewaymakerbasic");
        sim::IpcQueue to_clients_gatewaytakerbasic("engine -> gatewaytakerbasic");
        sim::IpcQueue to_clients_gatewayreplay("engine -> gatewayreplay");
        sim::IpcQueue to_clients_gatewayrequests("engine -> gatewayrequests");
        sim::IpcQueue to_totalview("engine -> totalview");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (NsmEquities.Ipc.Transforms.xml).
        sim::IpcRouteEventServer totalview_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (t.replaced_order_id.get().value() != 0) {
                    auto totalview_replaced_traded = sim::to_totalview_replaced_traded(t);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_replaced_traded), sizeof totalview_replaced_traded);
                }
                if (static_cast<char>(t.resting_display.get().value()) != 'N') {
                    auto totalview_order_executed = sim::to_totalview_order_executed(t);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_executed), sizeof totalview_order_executed);
                }
                if (static_cast<char>(t.aggressor_display.get().value()) != 'N') {
                    auto totalview_discretion_taken = sim::to_totalview_discretion_taken(t);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_discretion_taken), sizeof totalview_discretion_taken);
                }
                if (static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto totalview_hidden_executed = sim::to_totalview_hidden_executed(t);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_hidden_executed), sizeof totalview_hidden_executed);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // order_rested_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(o.display.get().value()) == 'Y' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                    auto totalview_add_order = sim::to_totalview_add_order(o);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order), sizeof totalview_add_order);
                }
                if (static_cast<char>(o.display.get().value()) == 'A' && static_cast<char>(o.repriced.get().value()) != 'Y') {
                    auto totalview_add_order_attributed = sim::to_totalview_add_order_attributed(o);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_add_order_attributed), sizeof totalview_add_order_attributed);
                }
                if (static_cast<char>(o.repriced.get().value()) == 'Y' && static_cast<char>(o.display.get().value()) != 'N') {
                    auto totalview_order_repriced = sim::to_totalview_order_repriced(o);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_repriced), sizeof totalview_order_repriced);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // order_canceled_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(c.display.get().value()) == 'Y') {
                    auto totalview_order_delete = sim::to_totalview_order_delete(c);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_delete), sizeof totalview_order_delete);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // order_eliminated_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(e.display.get().value()) == 'Y') {
                    auto totalview_order_expired = sim::to_totalview_order_expired(e);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_expired), sizeof totalview_order_expired);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // order_replaced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.showing.get().value()) == 'C' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replace = sim::to_totalview_order_replace(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replace), sizeof totalview_order_replace);
                }
                if (static_cast<char>(w.showing.get().value()) == 'W' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_away = sim::to_totalview_order_replaced_away(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_away), sizeof totalview_order_replaced_away);
                }
                if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_moved = sim::to_totalview_order_replaced_moved(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved), sizeof totalview_order_replaced_moved);
                }
                if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_moved_add = sim::to_totalview_order_replaced_moved_add(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add), sizeof totalview_order_replaced_moved_add);
                }
                if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'A' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_added = sim::to_totalview_order_replaced_added(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added), sizeof totalview_order_replaced_added);
                }
                if (static_cast<char>(w.showing.get().value()) == 'M' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_moved_add_attributed = sim::to_totalview_order_replaced_moved_add_attributed(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_moved_add_attributed), sizeof totalview_order_replaced_moved_add_attributed);
                }
                if (static_cast<char>(w.showing.get().value()) == 'A' && static_cast<char>(w.display.get().value()) != 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto totalview_order_replaced_added_attributed = sim::to_totalview_order_replaced_added_attributed(w);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_replaced_added_attributed), sizeof totalview_order_replaced_added_attributed);
                }
                totalview.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // order_reduced_message -> the feeds its transforms declare (NsmEquities.Ipc.Transforms.xml).
                if (static_cast<char>(y.display.get().value()) == 'Y') {
                    auto totalview_order_cancel = sim::to_totalview_order_cancel(y);
                    totalview.publish_message(reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                    sim::write_blocking(to_glimpse, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                    sim::write_blocking(to_totalviewtcp, reinterpret_cast<const char*>(&totalview_order_cancel), sizeof totalview_order_cancel);
                }
                totalview.flush();
            });

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::open_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaymakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 4);
        gatewaymakerbasic.allow("MAKER1", "maker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaymakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaymakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymakerbasic.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaymakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaymakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaymakerbasic.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaymakerbasic.on_event(z); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaymakerbasic.on_event(l); });

        // TakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewaytakerbasic_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::open_ouch_gateway_inbound_sequencer>(to_sequencer_gatewaytakerbasic, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewaytakerbasic_emit)> gatewaytakerbasic(gatewaytakerbasic_emit, 2, 4);
        gatewaytakerbasic.allow("TAKER1", "taker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaytakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytakerbasic.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaytakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaytakerbasic.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaytakerbasic.on_event(z); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaytakerbasic.on_event(l); });

        // Replay's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewayreplay_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::open_ouch_gateway_inbound_sequencer>(to_sequencer_gatewayreplay, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewayreplay_emit)> gatewayreplay(gatewayreplay_emit, 3, 4);
        gatewayreplay.allow("REPLAY", "replay0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayreplay_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayreplay.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayreplay.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayreplay.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayreplay.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayreplay.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayreplay.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayreplay.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayreplay.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayreplay.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayreplay.on_event(z); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayreplay.on_event(l); });

        // Requests's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewayrequests_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::open_ouch_gateway_inbound_sequencer>(to_sequencer_gatewayrequests, b, n);
        };
        sim::orderentry::Gateway<decltype(gatewayrequests_emit)> gatewayrequests(gatewayrequests_emit, 4, 4);
        gatewayrequests.allow("ASKER1", "asker10000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayrequests_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayrequests.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayrequests.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayrequests.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayrequests.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayrequests.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayrequests.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayrequests.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayrequests.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayrequests.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayrequests.on_event(z); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayrequests.on_event(l); });

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewaymakerbasic, b, n);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewaytakerbasic, b, n);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewayreplay, b, n);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewayrequests, b, n);
            sim::routes::carry<sim::routes::open_matching_engine_total_view_feed>(to_totalview, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit)> engine_component(event_emit, trades);
        engine_component.dump(cfg.book_dump);
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::open_inbound_sequencer_matching_engine>(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);
        // The instrument store: each instrument the settings select of the venue's instruments file, said once as
        // it starts, in the order selected, to the sequencer of the engine that trades it, which puts every one in its
        // engine's order before anything else. A file not there, or a symbol it does not list, stops the venue here.
        auto store_emit = [&](std::size_t, const char* b, std::size_t n) { sim::routes::carry<sim::routes::open_instruments_store_inbound_sequencer>(from_store, b, n); };
        sim::components::Store<decltype(store_emit)> store_component(store_emit, sim::components::listed_or_stop(cfg.instruments_file, cfg.instruments_select));

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gatewaymakerbasic -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gatewaymakerbasic");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "MAKER1", "maker10000", makerbasic_send);
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/10000, /*spread*/10, /*size*/100, /*levels*/3, /*tick*/1);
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
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/10000, /*cross*/20, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        takerbasic.login();
        sim::MessageQueue to_replay("gatewayreplay -> replay");
        sim::MessageQueue from_replay("replay -> gatewayreplay");
        auto replay_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_replay, b, n); };
        sim::traders::Trader<decltype(replay_send)> replay("Replay", "REPLAY", "replay0000", replay_send);
        auto replay_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_replay, b, n); };
        std::size_t replay_client = gatewayreplay.connect(replay_reply);
        // Replay takes its orders from a capture of Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026: what that market showed,
        // posted here as this trader's own orders. A capture it cannot read leaves it quiet.
        sim::traders::Capture replay_capture("captures/TotalView.pcap");
        if (!replay_capture.ok())
            std::printf("nasdaq-simulator: trader Replay has no orders — captures/TotalView.pcap %s\n", replay_capture.error().c_str());
        sim::traders::CaptureQuotes replay_read(replay_capture);
        sim::traders::CaptureMaker<std::remove_reference_t<decltype(replay.orders())>> replay_strategy(replay_read.quotes(), /*quotes*/4);
        int replay_ticks = 0;
        std::chrono::steady_clock::time_point replay_paced{};   // when a served trader next orders
        sim::Turn replay_turn;
        replay.login();
        sim::MessageQueue to_requests("gatewayrequests -> requests");
        sim::MessageQueue from_requests("requests -> gatewayrequests");
        auto requests_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_requests, b, n); };
        sim::traders::Trader<decltype(requests_send)> requests("Requests", "ASKER1", "asker10000", requests_send);
        auto requests_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_requests, b, n); };
        std::size_t requests_client = gatewayrequests.connect(requests_reply);
        // Requests takes its orders from a capture of this venue's own order entry: the requests a
        // client sent, replayed here as this trader's own. A capture it cannot read leaves it quiet.
        sim::traders::Capture requests_capture("captures/Ouch.pcap", sim::traders::Capture::every_side{});
        if (!requests_capture.ok())
            std::printf("nasdaq-simulator: trader Requests has no orders — captures/Ouch.pcap %s\n", requests_capture.error().c_str());
        sim::traders::CaptureRequests requests_read(requests_capture);
        sim::traders::CaptureReplay<std::remove_reference_t<decltype(requests.orders())>> requests_strategy(requests_read.requests(), /*quotes*/3);
        int requests_ticks = 0;
        std::chrono::steady_clock::time_point requests_paced{};   // when a served trader next orders
        sim::Turn requests_turn;
        requests.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gatewaymakerbasic_order_entry;
        std::map<int, std::size_t> gatewaymakerbasic_sessions;
        std::unique_ptr<net::TcpServer> gatewaytakerbasic_order_entry;
        std::map<int, std::size_t> gatewaytakerbasic_sessions;
        std::unique_ptr<net::TcpServer> gatewayreplay_order_entry;
        std::map<int, std::size_t> gatewayreplay_sessions;
        std::unique_ptr<net::TcpServer> gatewayrequests_order_entry;
        std::map<int, std::size_t> gatewayrequests_sessions;
        std::unique_ptr<net::TcpServer> glimpse_server;
        std::map<int, std::size_t> glimpse_sessions;
        std::unique_ptr<net::TcpServer> totalviewtcp_server;
        std::map<int, std::size_t> totalviewtcp_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gatewaymakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaymakerbasic_port);
            gatewaytakerbasic_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewaytakerbasic_port);
            gatewayreplay_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayreplay_port);
            gatewayrequests_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gatewayrequests_port);
            glimpse_server = std::make_unique<net::TcpServer>(cfg.glimpse_replay_host, cfg.glimpse_replay_port);
            totalviewtcp_server = std::make_unique<net::TcpServer>(cfg.totalviewtcp_replay_host, cfg.totalviewtcp_replay_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(from_store, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, to_sequencer_gatewayreplay, to_sequencer_gatewayrequests); });
        sim::Component store_thread("store", [&] { return store_component.step(); });
        sim::Component totalview_thread("totalview", [&] {
            const bool worked = to_totalview.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) totalview_rec.mark(*asked); totalview_events.on_message(message); });
            // A feed that has published nothing for a second says its session is alive, or over.
            totalview.idle();
            return worked;
        });
        sim::Component glimpse_thread("glimpse", [&] {
            bool worked = to_glimpse.read([&](std::string_view message) { glimpse.on_message(message.data(), message.size()); });
            if (glimpse_server) worked = glimpse_server->poll([&](int fd, std::string_view bytes) {
                glimpse.on_bytes(glimpse_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = glimpse_sessions.find(fd); gone != glimpse_sessions.end()) {
                    glimpse.disconnect(gone->second);
                    glimpse_sessions.erase(gone);
                }
            }, [&](int fd) { glimpse_sessions.emplace(fd, glimpse.connect([server = glimpse_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            glimpse.tick();
            for (auto session = glimpse_sessions.begin(); session != glimpse_sessions.end(); ) {
                if (!glimpse.ended(session->second)) { ++session; continue; }
                if (glimpse_server) glimpse_server->close(session->first);
                glimpse.disconnect(session->second);
                session = glimpse_sessions.erase(session);
                worked = true;
            }
            return glimpse.pump() || worked;
        });
        sim::Component totalviewtcp_thread("totalviewtcp", [&] {
            bool worked = to_totalviewtcp.read([&](std::string_view message) { totalviewtcp.on_message(message.data(), message.size()); });
            if (totalviewtcp_server) worked = totalviewtcp_server->poll([&](int fd, std::string_view bytes) {
                totalviewtcp.on_bytes(totalviewtcp_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = totalviewtcp_sessions.find(fd); gone != totalviewtcp_sessions.end()) {
                    totalviewtcp.disconnect(gone->second);
                    totalviewtcp_sessions.erase(gone);
                }
            }, [&](int fd) { totalviewtcp_sessions.emplace(fd, totalviewtcp.connect([server = totalviewtcp_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            totalviewtcp.tick();
            for (auto session = totalviewtcp_sessions.begin(); session != totalviewtcp_sessions.end(); ) {
                if (!totalviewtcp.ended(session->second)) { ++session; continue; }
                if (totalviewtcp_server) totalviewtcp_server->close(session->first);
                totalviewtcp.disconnect(session->second);
                session = totalviewtcp_sessions.erase(session);
                worked = true;
            }
            return totalviewtcp.pump() || worked;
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
        sim::Component gatewayreplay_thread("gatewayreplay", [&] {
            bool worked = to_clients_gatewayreplay.read([&](std::string_view message) { gatewayreplay_events.on_message(message); });
            worked = from_replay.read([&](std::string_view bytes) { gatewayreplay.on_bytes(replay_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewayreplay_order_entry) worked = gatewayreplay_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayreplay.on_bytes(gatewayreplay_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayreplay_sessions.find(fd); gone != gatewayreplay_sessions.end()) {
                    gatewayreplay.disconnect(gone->second);
                    gatewayreplay_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayreplay_sessions.emplace(fd, gatewayreplay.connect([server = gatewayreplay_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayreplay.tick();
            if (gatewayreplay.ended(replay_client)) {
                gatewayreplay.disconnect(replay_client);
                replay_client = gatewayreplay.connect(replay_reply);
                worked = true;
            }
            for (auto session = gatewayreplay_sessions.begin(); session != gatewayreplay_sessions.end(); ) {
                if (!gatewayreplay.ended(session->second)) { ++session; continue; }
                if (gatewayreplay_order_entry) gatewayreplay_order_entry->close(session->first);
                gatewayreplay.disconnect(session->second);
                session = gatewayreplay_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gatewayrequests_thread("gatewayrequests", [&] {
            bool worked = to_clients_gatewayrequests.read([&](std::string_view message) { gatewayrequests_events.on_message(message); });
            worked = from_requests.read([&](std::string_view bytes) { gatewayrequests.on_bytes(requests_client, bytes.data(), bytes.size()); }) || worked;
            if (gatewayrequests_order_entry) worked = gatewayrequests_order_entry->poll([&](int fd, std::string_view bytes) {
                gatewayrequests.on_bytes(gatewayrequests_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gatewayrequests_sessions.find(fd); gone != gatewayrequests_sessions.end()) {
                    gatewayrequests.disconnect(gone->second);
                    gatewayrequests_sessions.erase(gone);
                }
            }, [&](int fd) { gatewayrequests_sessions.emplace(fd, gatewayrequests.connect([server = gatewayrequests_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gatewayrequests.tick();
            if (gatewayrequests.ended(requests_client)) {
                gatewayrequests.disconnect(requests_client);
                requests_client = gatewayrequests.connect(requests_reply);
                worked = true;
            }
            for (auto session = gatewayrequests_sessions.begin(); session != gatewayrequests_sessions.end(); ) {
                if (!gatewayrequests.ended(session->second)) { ++session; continue; }
                if (gatewayrequests_order_entry) gatewayrequests_order_entry->close(session->first);
                gatewayrequests.disconnect(session->second);
                session = gatewayrequests_sessions.erase(session);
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
        sim::Component replay_thread("replay", [&] {
            bool worked = to_replay.read([&](std::string_view bytes) { replay.on_bytes(bytes.data(), bytes.size()); });
            replay.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (replay.logged_in() && sim::clock::paced() >= replay_paced) {
                    replay_strategy.step(replay.orders());
                    ++replay_ticks;
                    replay_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!replay_turn.asked()) return worked;
            if (replay.logged_in()) { replay_strategy.step(replay.orders()); ++replay_ticks; }
            replay_turn.taken();
            return true;
        });
        sim::Component requests_thread("requests", [&] {
            bool worked = to_requests.read([&](std::string_view bytes) { requests.on_bytes(bytes.data(), bytes.size()); });
            requests.tick();   // its session's heartbeats, and the venue gone silent
            // A served venue runs free; the startup run takes turns, so it is the same every time.
            // Served, the trader takes in what has arrived on every pass and orders at its own pace,
            // twenty times a second of the venue's time: sleeping in the step would leave the venue's
            // answers waiting.
            if (serve) {
                if (requests.logged_in() && sim::clock::paced() >= requests_paced) {
                    requests_strategy.step(requests.orders());
                    ++requests_ticks;
                    requests_paced = sim::clock::paced() + std::chrono::milliseconds(50);
                    worked = true;
                }
                return worked;
            }
            if (!requests_turn.asked()) return worked;
            if (requests.logged_in()) { requests_strategy.step(requests.orders()); ++requests_ticks; }
            requests_turn.taken();
            return true;
        });

        engine_thread.start();
        sequencer_thread.start();
        store_thread.start();   // before the day and the gateways, though its sequencer puts every instrument first whatever starts first
        totalview_thread.start();
        gatewaymakerbasic_thread.start();
        gatewaytakerbasic_thread.start();
        gatewayreplay_thread.start();
        gatewayrequests_thread.start();
        glimpse_thread.start();
        totalviewtcp_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();
        replay_thread.start();
        requests_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &from_store, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_glimpse, &to_totalviewtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &store_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &glimpse_thread, &totalviewtcp_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &from_store, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_glimpse, &to_totalviewtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &store_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &glimpse_thread, &totalviewtcp_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &from_store, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_glimpse, &to_totalviewtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &store_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &glimpse_thread, &totalviewtcp_thread }, std::chrono::milliseconds(5000)) && settled;
                replay_turn.ask();
                settled = replay_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &from_store, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_glimpse, &to_totalviewtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &store_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &glimpse_thread, &totalviewtcp_thread }, std::chrono::milliseconds(5000)) && settled;
                requests_turn.ask();
                settled = requests_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_gatewaymakerbasic, &to_sequencer_gatewaytakerbasic, &to_sequencer_gatewayreplay, &to_sequencer_gatewayrequests, &sequenced, &to_clients_gatewaymakerbasic, &to_clients_gatewaytakerbasic, &to_clients_gatewayreplay, &to_clients_gatewayrequests, &from_store, &to_totalview, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_replay, &from_replay, &to_requests, &from_requests, &to_glimpse, &to_totalviewtcp }, { &engine_thread, &sequencer_thread, &gatewaymakerbasic_thread, &gatewaytakerbasic_thread, &gatewayreplay_thread, &gatewayrequests_thread, &store_thread, &totalview_thread, &makerbasic_thread, &takerbasic_thread, &replay_thread, &requests_thread, &glimpse_thread, &totalviewtcp_thread }, std::chrono::milliseconds(5000)) && settled;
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
        replay_thread.stop();
        to_replay.close();
        requests_thread.stop();
        to_requests.close();
        gatewaymakerbasic_thread.stop();
        to_clients_gatewaymakerbasic.close();
        from_makerbasic.close();
        gatewaytakerbasic_thread.stop();
        to_clients_gatewaytakerbasic.close();
        from_takerbasic.close();
        gatewayreplay_thread.stop();
        to_clients_gatewayreplay.close();
        from_replay.close();
        gatewayrequests_thread.stop();
        to_clients_gatewayrequests.close();
        from_requests.close();
        store_thread.stop();
        sequencer_thread.stop();
        from_store.close();
        to_sequencer_gatewaymakerbasic.close();
        to_sequencer_gatewaytakerbasic.close();
        to_sequencer_gatewayreplay.close();
        to_sequencer_gatewayrequests.close();
        engine_thread.stop();
        sequenced.close();
        totalview_thread.stop();
        to_totalview.close();
        glimpse_thread.stop();
        to_glimpse.close();
        totalviewtcp_thread.stop();
        to_totalviewtcp.close();

        // Glimpse self-check: a client logs in and is served the book as it stands.
        {
            struct watcher {
                std::uint64_t messages = 0;
                std::uint64_t resume = 0;
                bool over = false;
                char refused = 0;
                void accepted(std::string_view, std::uint64_t sequence) { resume = sequence; }
                void rejected(sim::replay::glimpse::soupbin::status reason) { refused = static_cast<char>(reason); }
                void message(std::string_view) { ++messages; }
                void ended() { over = true; }
                void silent() { over = true; }
            } watched;
            std::size_t session = 0;
            auto to_service = [&](const char* b, std::size_t n) { glimpse.on_bytes(session, b, n); };
            sim::replay::glimpse::soupbin::Client<decltype(to_service), watcher> reader(to_service, watched);
            session = glimpse.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
            reader.login("MAKER1", "maker10000");
            glimpse.pump();
            std::printf("nasdaq-simulator: Glimpse served %llu messages%s, resume from %llu\n",
                        (unsigned long long)watched.messages, watched.over ? " then ended the session" : "", (unsigned long long)watched.resume);
        }
        // TotalViewTcp self-check: a client logs in and is served the stream.
        {
            struct watcher {
                std::uint64_t messages = 0;
                std::uint64_t resume = 0;
                bool over = false;
                char refused = 0;
                void accepted(std::string_view, std::uint64_t sequence) { resume = sequence; }
                void rejected(sim::replay::totalviewtcp::soupbin::status reason) { refused = static_cast<char>(reason); }
                void message(std::string_view) { ++messages; }
                void ended() { over = true; }
                void silent() { over = true; }
            } watched;
            std::size_t session = 0;
            auto to_service = [&](const char* b, std::size_t n) { totalviewtcp.on_bytes(session, b, n); };
            sim::replay::totalviewtcp::soupbin::Client<decltype(to_service), watcher> reader(to_service, watched);
            session = totalviewtcp.connect([&](const char* b, std::size_t n) { reader.on_bytes(b, n); });
            reader.login("MAKER1", "maker10000", {}, 1);   // from the first message of the session
            totalviewtcp.pump();
            std::printf("nasdaq-simulator: TotalViewTcp served %llu messages%s, resume from %llu\n",
                        (unsigned long long)watched.messages, watched.over ? " then ended the session" : "", (unsigned long long)watched.resume);
        }

        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? makerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().mass_cancel_response_message,
            (unsigned long long)makerbasic.answers().disable_order_entry_response_message,
            (unsigned long long)makerbasic.answers().enable_order_entry_response_message,
            (unsigned long long)makerbasic.answers().rejected_order_message,
            (unsigned long long)makerbasic.answers().account_query_response_message,
            (unsigned long long)makerbasic.answers().order_accepted_message,
            (unsigned long long)makerbasic.answers().replaced_message,
            (unsigned long long)makerbasic.answers().order_modified_message,
            (unsigned long long)makerbasic.answers().order_executed_message,
            (unsigned long long)makerbasic.answers().broken_trade_message,
            (unsigned long long)makerbasic.answers().order_restated_message,
            (unsigned long long)makerbasic.answers().order_priority_update_message,
            (unsigned long long)makerbasic.answers().cancel_pending_message,
            (unsigned long long)makerbasic.answers().cancel_reject_message,
            (unsigned long long)makerbasic.answers().aiq_canceled_message,
            (unsigned long long)makerbasic.answers().canceled_message);
        if (makerbasic.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", makerbasic.name().c_str(),
                        (unsigned long long)makerbasic.silences(), makerbasic.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? takerbasic.session_name().c_str() : "not logged in",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().mass_cancel_response_message,
            (unsigned long long)takerbasic.answers().disable_order_entry_response_message,
            (unsigned long long)takerbasic.answers().enable_order_entry_response_message,
            (unsigned long long)takerbasic.answers().rejected_order_message,
            (unsigned long long)takerbasic.answers().account_query_response_message,
            (unsigned long long)takerbasic.answers().order_accepted_message,
            (unsigned long long)takerbasic.answers().replaced_message,
            (unsigned long long)takerbasic.answers().order_modified_message,
            (unsigned long long)takerbasic.answers().order_executed_message,
            (unsigned long long)takerbasic.answers().broken_trade_message,
            (unsigned long long)takerbasic.answers().order_restated_message,
            (unsigned long long)takerbasic.answers().order_priority_update_message,
            (unsigned long long)takerbasic.answers().cancel_pending_message,
            (unsigned long long)takerbasic.answers().cancel_reject_message,
            (unsigned long long)takerbasic.answers().aiq_canceled_message,
            (unsigned long long)takerbasic.answers().canceled_message);
        if (takerbasic.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", takerbasic.name().c_str(),
                        (unsigned long long)takerbasic.silences(), takerbasic.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s replayed %zu quotes from captures/TotalView.pcap\n", replay.name().c_str(), replay_strategy.available());
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    replay.name().c_str(), replay.logged_in() ? replay.session_name().c_str() : "not logged in",
                    (unsigned long long)replay.entered(), (unsigned long long)replay.canceled(),
            (unsigned long long)replay.answers().mass_cancel_response_message,
            (unsigned long long)replay.answers().disable_order_entry_response_message,
            (unsigned long long)replay.answers().enable_order_entry_response_message,
            (unsigned long long)replay.answers().rejected_order_message,
            (unsigned long long)replay.answers().account_query_response_message,
            (unsigned long long)replay.answers().order_accepted_message,
            (unsigned long long)replay.answers().replaced_message,
            (unsigned long long)replay.answers().order_modified_message,
            (unsigned long long)replay.answers().order_executed_message,
            (unsigned long long)replay.answers().broken_trade_message,
            (unsigned long long)replay.answers().order_restated_message,
            (unsigned long long)replay.answers().order_priority_update_message,
            (unsigned long long)replay.answers().cancel_pending_message,
            (unsigned long long)replay.answers().cancel_reject_message,
            (unsigned long long)replay.answers().aiq_canceled_message,
            (unsigned long long)replay.answers().canceled_message);
        if (replay.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", replay.name().c_str(),
                        (unsigned long long)replay.silences(), replay.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: trader %s replayed %zu quotes from captures/Ouch.pcap\n", requests.name().c_str(), requests_strategy.available());
        std::printf("nasdaq-simulator: trader %s (%s) entered %llu, canceled %llu, mass_cancel_response=%llu, disable_order_entry_response=%llu, enable_order_entry_response=%llu, rejected_order=%llu, account_query_response=%llu, order_accepted=%llu, replaced=%llu, order_modified=%llu, order_executed=%llu, broken_trade=%llu, order_restated=%llu, order_priority_update=%llu, cancel_pending=%llu, cancel_reject=%llu, aiq_canceled=%llu, canceled=%llu\n",
                    requests.name().c_str(), requests.logged_in() ? requests.session_name().c_str() : "not logged in",
                    (unsigned long long)requests.entered(), (unsigned long long)requests.canceled(),
            (unsigned long long)requests.answers().mass_cancel_response_message,
            (unsigned long long)requests.answers().disable_order_entry_response_message,
            (unsigned long long)requests.answers().enable_order_entry_response_message,
            (unsigned long long)requests.answers().rejected_order_message,
            (unsigned long long)requests.answers().account_query_response_message,
            (unsigned long long)requests.answers().order_accepted_message,
            (unsigned long long)requests.answers().replaced_message,
            (unsigned long long)requests.answers().order_modified_message,
            (unsigned long long)requests.answers().order_executed_message,
            (unsigned long long)requests.answers().broken_trade_message,
            (unsigned long long)requests.answers().order_restated_message,
            (unsigned long long)requests.answers().order_priority_update_message,
            (unsigned long long)requests.answers().cancel_pending_message,
            (unsigned long long)requests.answers().cancel_reject_message,
            (unsigned long long)requests.answers().aiq_canceled_message,
            (unsigned long long)requests.answers().canceled_message);
        if (requests.silences() > 0)
            std::printf("nasdaq-simulator: trader %s: the venue went silent on it %llu time(s); %s\n", requests.name().c_str(),
                        (unsigned long long)requests.silences(), requests.logged_in() ? "logged in again" : "not logged in again");
        std::printf("nasdaq-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
