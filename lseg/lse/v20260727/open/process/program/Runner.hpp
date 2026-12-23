#pragma once

// Generated London Stock Exchange Open simulator — entry point.
// 
// One process, one thread per component; every link between them is a queue of framed
// Ipc messages, so a component hands bytes on instead of calling the next one:
// participants --(Lseg Native)--> [gateway] --(ipc)--> [engine]
// [engine] --(ipc)--> [gateway] client responses
// [engine] --(ipc)--> [gtp] Gtp market data

#include "protocols/orderentry/Gateway.hpp"
#include "traders/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "traders/TakerBasic.hpp"
#include "protocols/marketdata/gtp/PacketPublisher.hpp"
#include <memory>
#include "protocols/marketdata/gtp/book/Book.hpp"
#include "protocols/replay/ntgirecovery/RecoveryServer.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Components.hpp"
#include "protocols/ipc/Routes.hpp"
#include "engine/Engine.hpp"
#include "sequencer/Sequencer.hpp"
#include "day/Day.hpp"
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

        std::puts("lseg-simulator configuration (runtime simulator.ini):");
        std::printf("  order-entry  %s:%u  pool place 1's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway1_port);
        std::printf("  order-entry  %s:%u  pool place 2's gateway\n", cfg.order_entry.host.c_str(), (unsigned)cfg.gateway2_port);
        std::printf("  feed Gtp       %s:%u\n", cfg.gtp_feed.host.c_str(), (unsigned)cfg.gtp_feed.port);
        std::printf("  recording    dir=%s order-entry-log=%s market-data=%s\n", cfg.recording_directory.c_str(), "on", "on");

        // Market-data feed servers — segments tee to the recorder and real UDP multicast.
        sim::MarketDataLog gtp_rec("recordings/marketdata/Gtp.dat");
        net::UdpMulticastPublisher gtp_mc(cfg.gtp_feed.host, cfg.gtp_feed.port);
        sim::gtp::PacketPublisher gtp("A", [&](const char* s, std::size_t n) { gtp_rec(s, n); gtp_mc(s, n); });
        const auto gtp_book_held = std::make_unique<sim::gtp::book::MarketByOrder>();   // Lseg.Lse.Sets.Ipc.MarketByOrder: what the feed says of an order, it reads here
        auto& gtp_book = *gtp_book_held;

        // The links between the components. One writer and one reader each: the engine fans
        // an event out by writing one queue per consumer, and takes one queue per producer.
        sim::MessageQueue to_ordercache_gateway1("gateway1 -> ordercache");
        sim::MessageQueue to_ordercache_gateway2("gateway2 -> ordercache");
        sim::IpcQueue to_sequencer_ordercache("ordercache -> sequencer");
        sim::IpcQueue from_day("scheduler -> sequencer");
        sim::IpcQueue sequenced("sequencer -> engine");
        sim::IpcQueue to_clients_ordercache("engine -> ordercache");
        sim::MessageQueue from_ordercache_gateway1("ordercache -> gateway1");
        sim::MessageQueue from_ordercache_gateway2("ordercache -> gateway2");
        sim::IpcQueue to_gtp("engine -> gtp");

        // Counted from several threads: what crossed the links, and what the engine matched.
        std::atomic<std::uint64_t> ipc_msgs{0}, ipc_events{0}, trades{0};

        // Market data: each feed's events, translated by the transforms declared for it (Lse.Open.v20260727.Ipc.Transforms.xml).
        sim::IpcRouteEventServer gtp_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
                const auto gtp_booked_1 = gtp_book.order_execute(static_cast<sim::gtp::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::gtp::book::Quantity>(t.quantity.get().value()));
                const auto gtp_booked_2 = gtp_book.order_execute(static_cast<sim::gtp::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::gtp::book::Quantity>(t.quantity.get().value()));
                // trade_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N') {
                    auto gtp_trade = sim::to_gtp_trade(t);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_trade), sizeof gtp_trade);
                }
                if (static_cast<char>(t.auction.get().value()) == 'X') {
                    auto gtp_closing_price_trade = sim::to_gtp_closing_price_trade(t);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_price_trade), sizeof gtp_closing_price_trade);
                }
                if (gtp_booked_1.reported && gtp_booked_1.order_remaining == static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_executed_whole = sim::to_gtp_executed_whole(t, gtp_booked_1);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_executed_whole), sizeof gtp_executed_whole);
                }
                if (gtp_booked_1.reported && gtp_booked_1.order_remaining != static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_executed_part = sim::to_gtp_executed_part(t, gtp_booked_1);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_executed_part), sizeof gtp_executed_part);
                }
                if (gtp_booked_2.reported && gtp_booked_2.order_remaining == static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_crossed_whole = sim::to_gtp_crossed_whole(t, gtp_booked_2);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_crossed_whole), sizeof gtp_crossed_whole);
                }
                if (gtp_booked_2.reported && gtp_booked_2.order_remaining != static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_crossed_part = sim::to_gtp_crossed_part(t, gtp_booked_2);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_crossed_part), sizeof gtp_crossed_part);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
                gtp_book.order_add(static_cast<sim::gtp::book::OrderId>(o.order_id.get().value()), static_cast<sim::gtp::book::Key>(o.instrument_id.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::gtp::book::Side::Bid : sim::gtp::book::Side::Ask, static_cast<sim::gtp::book::Price>(o.price.get().value_or(0)) * sim::gtp::book::price_scale(8), static_cast<sim::gtp::book::Quantity>(o.quantity.get().value()));
                // order_rested_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (o.price.get().has_value()) {
                    auto gtp_add_order = sim::to_gtp_add_order(o);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_add_order), sizeof gtp_add_order);
                }
                if (!o.price.get().has_value()) {
                    auto gtp_add_market_order = sim::to_gtp_add_market_order(o);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_add_market_order), sizeof gtp_add_market_order);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
                const auto gtp_booked = gtp_book.order_delete(static_cast<sim::gtp::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (gtp_booked.reported) {
                    auto gtp_order_delete = sim::to_gtp_order_delete(c, gtp_booked);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_order_delete), sizeof gtp_order_delete);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
                const auto gtp_booked = gtp_book.order_delete(static_cast<sim::gtp::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (gtp_booked.reported) {
                    auto gtp_order_expired = sim::to_gtp_order_expired(e, gtp_booked);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_order_expired), sizeof gtp_order_expired);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::phase_announced_message& s) {
                // phase_announced_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto gtp_opening_call = sim::to_gtp_opening_call(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_call), sizeof gtp_opening_call);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Q') {
                    auto gtp_regular_trading = sim::to_gtp_regular_trading(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_regular_trading), sizeof gtp_regular_trading);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'D') {
                    auto gtp_closing_call = sim::to_gtp_closing_call(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_call), sizeof gtp_closing_call);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'P') {
                    auto gtp_aesp_call = sim::to_gtp_aesp_call(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_aesp_call), sizeof gtp_aesp_call);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'F') {
                    auto gtp_opening_extended = sim::to_gtp_opening_extended(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_extended), sizeof gtp_opening_extended);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'G') {
                    auto gtp_closing_extended = sim::to_gtp_closing_extended(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_extended), sizeof gtp_closing_extended);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'H') {
                    auto gtp_opening_extended_for_market_orders = sim::to_gtp_opening_extended_for_market_orders(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_extended_for_market_orders), sizeof gtp_opening_extended_for_market_orders);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'I') {
                    auto gtp_closing_extended_for_market_orders = sim::to_gtp_closing_extended_for_market_orders(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_extended_for_market_orders), sizeof gtp_closing_extended_for_market_orders);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'U') {
                    auto gtp_closing_crossing = sim::to_gtp_closing_crossing(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_crossing), sizeof gtp_closing_crossing);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'B') {
                    auto gtp_post_close = sim::to_gtp_post_close(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_post_close), sizeof gtp_post_close);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'X') {
                    auto gtp_post_close_ended = sim::to_gtp_post_close_ended(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_post_close_ended), sizeof gtp_post_close_ended);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.instrument_id.get().value() == 5) {
                    auto gtp_end_of_day = sim::to_gtp_end_of_day(s);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_end_of_day), sizeof gtp_end_of_day);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                // cross_completed_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (q.quantity.get().value() != 0) {
                    auto gtp_auction_trade = sim::to_gtp_auction_trade(q);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_auction_trade), sizeof gtp_auction_trade);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::imbalance_indicated_message& i) {
                // imbalance_indicated_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (i.price.get().has_value()) {
                    auto gtp_indicative = sim::to_gtp_indicative(i);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_indicative), sizeof gtp_indicative);
                }
                if (!i.price.get().has_value()) {
                    auto gtp_indicative_none = sim::to_gtp_indicative_none(i);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_indicative_none), sizeof gtp_indicative_none);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // Gtp keeps a book of the venue's own messages (Lseg.Lse.Sets.Ipc.MarketByOrder): it takes the message first.
                const auto gtp_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' ? gtp_book.order_modify(static_cast<sim::gtp::book::OrderId>(w.order_id.get().value()), static_cast<sim::gtp::book::Price>(w.price.get().value_or(0)) * sim::gtp::book::price_scale(8), static_cast<sim::gtp::book::Quantity>(w.quantity.get().value())) : sim::gtp::book::OrderModifyReport{};
                const auto gtp_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? gtp_book.order_delete(static_cast<sim::gtp::book::OrderId>(w.order_id.get().value())) : sim::gtp::book::OrderDeleteReport{};
                // order_replaced_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (static_cast<char>(w.arrival.get().value()) != 'Y' && w.price.get().has_value() && gtp_booked_1.reported && gtp_booked_1.order_requeued == static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_amended_kept = sim::to_gtp_amended_kept(w, gtp_booked_1);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_amended_kept), sizeof gtp_amended_kept);
                }
                if (!w.price.get().has_value() && static_cast<char>(w.arrival.get().value()) != 'Y' && gtp_booked_1.reported && gtp_booked_1.order_requeued == static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_market_order_amended_kept = sim::to_gtp_market_order_amended_kept(w, gtp_booked_1);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_market_order_amended_kept), sizeof gtp_market_order_amended_kept);
                }
                if (static_cast<char>(w.arrival.get().value()) != 'Y' && w.price.get().has_value() && gtp_booked_1.reported && gtp_booked_1.order_requeued != static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_amended_lost = sim::to_gtp_amended_lost(w, gtp_booked_1);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_amended_lost), sizeof gtp_amended_lost);
                }
                if (!w.price.get().has_value() && static_cast<char>(w.arrival.get().value()) != 'Y' && gtp_booked_1.reported && gtp_booked_1.order_requeued != static_cast<sim::gtp::book::Quantity>(0)) {
                    auto gtp_market_order_amended_lost = sim::to_gtp_market_order_amended_lost(w, gtp_booked_1);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_market_order_amended_lost), sizeof gtp_market_order_amended_lost);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && gtp_booked_2.reported) {
                    auto gtp_amended_traded = sim::to_gtp_amended_traded(w, gtp_booked_2);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_amended_traded), sizeof gtp_amended_traded);
                }
                gtp.flush();
            },
            [&](const sim::ipc_ns::orderbook_price_message& b) {
                // orderbook_price_message -> the feeds its transforms declare (Lse.Open.v20260727.Ipc.Transforms.xml).
                if (static_cast<char>(b.price_type.get().value()) == '2') {
                    auto gtp_opening_price = sim::to_gtp_opening_price(b);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_opening_price), sizeof gtp_opening_price);
                }
                if (static_cast<char>(b.price_type.get().value()) == '3') {
                    auto gtp_closing_price = sim::to_gtp_closing_price(b);
                    gtp.publish_message(reinterpret_cast<const char*>(&gtp_closing_price), sizeof gtp_closing_price);
                }
                gtp.flush();
            });

        // The order cache the pool's 2 gateways share: it holds every order, maps each request a gateway hands it
        // to the engine as framed Ipc messages, hears each engine event once, and hands what it answers to every gateway.
        bool ordercache_quiet = false;   // set while it takes its journal in again: what it says then was said before
        auto ordercache_emit = [&](const char* b, std::size_t n) {
            if (ordercache_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::order_cache_inbound_sequencer>(to_sequencer_ordercache, b, n);
        };
        auto ordercache_tell = [&](std::string_view owner, const char* b, std::size_t n) {
            if (ordercache_quiet) return;   // the sessions it was told to ended with the venue's stop
            const auto framed = sim::orderentry::addressed('A', owner, std::string_view(b, n));
            sim::write_blocking(from_ordercache_gateway1, framed.data(), framed.size());
            sim::write_blocking(from_ordercache_gateway2, framed.data(), framed.size());
        };
        sim::orderentry::OrderCache<decltype(ordercache_emit)> ordercache(ordercache_emit, ordercache_tell);

        // The engine events the order cache answers, on its own thread.
        sim::IpcRouteEventServer ordercache_events(
            [&](const sim::ipc_ns::trade_message& t) { ordercache.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { ordercache.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { ordercache.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { ordercache.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { ordercache.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { ordercache.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { ordercache.on_event(k); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto ordercache_take = [&](std::string_view message) { ordercache_events.on_message(message); };

        // pool place 1's gateway: each client's session's requests handed to the order cache, under the user it logged on as.
        auto gateway1_forward = [&](char kind, std::string_view user, std::string_view bytes) {
            const auto framed = sim::orderentry::addressed(kind, user, bytes);
            sim::write_blocking(to_ordercache_gateway1, framed.data(), framed.size());
        };
        sim::orderentry::Gateway<decltype(gateway1_forward)> gateway1(gateway1_forward);
        gateway1.allow("MAKER1", "maker001");
        gateway1.allow("TAKER1", "taker001");
        gateway1.allow("TESTER", "tester01");

        // pool place 2's gateway: each client's session's requests handed to the order cache, under the user it logged on as.
        auto gateway2_forward = [&](char kind, std::string_view user, std::string_view bytes) {
            const auto framed = sim::orderentry::addressed(kind, user, bytes);
            sim::write_blocking(to_ordercache_gateway2, framed.data(), framed.size());
        };
        sim::orderentry::Gateway<decltype(gateway2_forward)> gateway2(gateway2_forward);
        gateway2.allow("MAKER1", "maker001");
        gateway2.allow("TAKER1", "taker001");
        gateway2.allow("TESTER", "tester01");

        // The order entry's recovery channel: told by the order cache, over a link of its own, what it keeps of each user.
        sim::MessageQueue to_ntgirecovery("ordercache -> ntgirecovery");
        sim::replay::ntgirecovery::Server<std::function<void(const char*, std::size_t)>> ntgirecovery;
        ntgirecovery.allow("MAKER1", "maker001");
        ntgirecovery.allow("TAKER1", "taker001");
        ntgirecovery.allow("TESTER", "tester01");
        ordercache.recovered([&](char kind, std::string_view user, std::uint64_t partition, std::uint64_t sequence, const char* bytes, std::size_t length) {
            const auto framed = sim::replay::ntgirecovery::Server<std::function<void(const char*, std::size_t)>>::notice(kind, user, partition, sequence, bytes, length);
            sim::write_blocking(to_ntgirecovery, framed.data(), framed.size());
        });

        // The engine's events, framed onto every consumer's queue.
        auto event_emit = [&](const char* b, std::size_t n) {
            ipc_events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::matching_engine_order_cache>(to_clients_ordercache, b, n);
            sim::routes::carry<sim::routes::matching_engine_gtp_feed>(to_gtp, b, n);
        };
        // The engine component, built the same way the per-component binaries build it:
        // what it matches is its own, and where its events go is whatever emit it was handed.
        sim::components::Engine<decltype(event_emit), sim::instruments> engine_component(event_emit, trades);
        engine_component.rule(cfg);   // its trading rules, as the venue's settings give them
        // The trading day: it asks the engine for each change of phase over the Ipc, on a link of
        // its own. A served venue asks on the clock, at the seconds its simulator.ini gives; the
        // startup run asks between its turns.
        auto day_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::trading_day_inbound_sequencer>(from_day, b, n); };
        sim::components::Day<decltype(day_emit)> day_component(day_emit);
        day_component.within(cfg.day_within);   // the seconds each change may be asked for at random past its time
        day_component.every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        day_component.off(cfg.day_off);   // the changes the settings turn off for a served day
        // Served, from when its day started: kept the first time, so a venue started again carries
        // its day on rather than starting it over.
        if (serve) day_component.serve(cfg.day_at, sim::restart::day_started(cfg.restart_day));
        // Each engine's sequencer: what is bound for the engine, from every producer, put in one
        // order, each message stamped with its place in it and the time, and handed to the engine.
        auto sequencer_emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::inbound_sequencer_matching_engine>(sequenced, b, n); };
        sim::components::Sequencer<decltype(sequencer_emit)> sequencer_component(sequencer_emit);
        // Served, it keeps everything it hands the engine, and carries on the day a journal already
        // there holds: the startup run keeps nothing, so it is the same every time.
        if (serve) sequencer_component.keep(cfg.restart_journal);

        // Traders: each trades through the venue's own order entry, as a client session like any
        // other — its bytes reach the gateway over a queue instead of a socket.
        sim::MessageQueue to_makerbasic("gateway1 -> makerbasic");
        sim::MessageQueue from_makerbasic("makerbasic -> gateway1");
        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "MAKER1", "maker001", makerbasic_send);
        makerbasic.orders().trade(sim::instruments[0]);
        // MakerBasic logs in at the pool's gateway 1, gateway1.
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gateway1.connect(makerbasic_reply);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/100000000000, /*spread*/1000000000, /*size*/100, /*levels*/3, /*tick*/100000000);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        sim::Turn makerbasic_turn;
        // Served, it keeps the references it gives: started again with its venue, it gives none twice in the day.
        if (serve) makerbasic.keep(cfg.restart_traders + ".makerbasic");
        makerbasic.login();
        sim::MessageQueue to_takerbasic("gateway2 -> takerbasic");
        sim::MessageQueue from_takerbasic("takerbasic -> gateway2");
        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "TAKER1", "taker001", takerbasic_send);
        takerbasic.orders().trade(sim::instruments[0]);
        // TakerBasic logs in at the pool's gateway 2, gateway2.
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gateway2.connect(takerbasic_reply);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/100000000000, /*cross*/2000000000, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        sim::Turn takerbasic_turn;
        // Served, it keeps the references it gives: started again with its venue, it gives none twice in the day.
        if (serve) takerbasic.keep(cfg.restart_traders + ".takerbasic");
        takerbasic.login();

        // Each listening socket belongs to its gateway's thread; --serve is what opens them.
        std::unique_ptr<net::TcpServer> gateway1_order_entry;
        std::map<int, std::size_t> gateway1_sessions;
        std::unique_ptr<net::TcpServer> gateway2_order_entry;
        std::map<int, std::size_t> gateway2_sessions;
        std::unique_ptr<net::TcpServer> ntgirecovery_server;
        std::map<int, std::size_t> ntgirecovery_sessions;
        if (serve) {
            std::signal(SIGPIPE, SIG_IGN);   // a client hanging up must not kill the venue
            std::signal(SIGINT, on_interrupt);
            gateway1_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway1_port);
            gateway2_order_entry = std::make_unique<net::TcpServer>(cfg.order_entry.host, cfg.gateway2_port);
            ntgirecovery_server = std::make_unique<net::TcpServer>(cfg.ntgirecovery_recovery_host, cfg.ntgirecovery_recovery_port);
        }

        // One thread per component. Each owns its own state: the gateway its client sockets,
        // the engine its book, each feed its publisher — nothing is shared but the queues.
        sim::Component engine_thread("engine", [&] { return engine_component.step(sequenced); });
        sim::Component sequencer_thread("sequencer", [&] { return sequencer_component.step(to_sequencer_ordercache, from_day); });
        sim::Component day_thread("day", [&] { return day_component.step(); });
        sim::Component gtp_thread("gtp", [&] {
            const bool worked = to_gtp.read([&](std::string_view message) { gtp_events.on_message(message); });
            // A feed that has published nothing for 2 seconds says its session is alive, or over.
            gtp.idle();
            return worked;
        });
        sim::Component ntgirecovery_thread("ntgirecovery", [&] {
            bool worked = to_ntgirecovery.read([&](std::string_view message) { ntgirecovery.on_message(message.data(), message.size()); });
            if (ntgirecovery_server) worked = ntgirecovery_server->poll([&](int fd, std::string_view bytes) {
                ntgirecovery.on_bytes(ntgirecovery_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = ntgirecovery_sessions.find(fd); gone != ntgirecovery_sessions.end()) {
                    ntgirecovery.disconnect(gone->second);
                    ntgirecovery_sessions.erase(gone);
                }
            }, [&](int fd) { ntgirecovery_sessions.emplace(fd, ntgirecovery.connect([server = ntgirecovery_server.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            ntgirecovery.tick();
            for (auto session = ntgirecovery_sessions.begin(); session != ntgirecovery_sessions.end(); ) {
                if (!ntgirecovery.ended(session->second)) { ++session; continue; }
                if (ntgirecovery_server) ntgirecovery_server->close(session->first);
                ntgirecovery.disconnect(session->second);
                session = ntgirecovery_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        bool ordercache_carried = !serve;   // the startup run keeps nothing, so it is the same every time
        sim::Component ordercache_thread("ordercache", [&] {
            if (!ordercache_carried) {
                ordercache_carried = true;
                // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds - each
                // request a gateway handed it and each engine event, at the time it took it - so it holds the day's orders as it
                // did. Nothing it says to the sequencer or the gateways is said again.
                ordercache.journal(cfg.restart_inputs, ordercache_quiet, ordercache_take);
            }
            bool worked = to_clients_ordercache.read([&](std::string_view message) { ordercache.take_event(message, ordercache_take); });
            worked = to_ordercache_gateway1.read([&](std::string_view message) { ordercache.on_message(message); }) || worked;
            worked = to_ordercache_gateway2.read([&](std::string_view message) { ordercache.on_message(message); }) || worked;
            return worked;
        });
        sim::Component gateway1_thread("gateway1", [&] {
            bool worked = from_ordercache_gateway1.read([&](std::string_view message) { gateway1.on_message(message); });
            worked = from_makerbasic.read([&](std::string_view bytes) { gateway1.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway1_order_entry) worked = gateway1_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway1.on_bytes(gateway1_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway1_sessions.find(fd); gone != gateway1_sessions.end()) {
                    gateway1.disconnect(gone->second);
                    gateway1_sessions.erase(gone);
                }
            }, [&](int fd) { gateway1_sessions.emplace(fd, gateway1.connect([server = gateway1_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway1.tick();
            if (gateway1.ended(makerbasic_client)) {
                gateway1.disconnect(makerbasic_client);
                makerbasic_client = gateway1.connect(makerbasic_reply);
                worked = true;
            }
            for (auto session = gateway1_sessions.begin(); session != gateway1_sessions.end(); ) {
                if (!gateway1.ended(session->second)) { ++session; continue; }
                if (gateway1_order_entry) gateway1_order_entry->close(session->first);
                gateway1.disconnect(session->second);
                session = gateway1_sessions.erase(session);
                worked = true;
            }
            return worked;
        });
        sim::Component gateway2_thread("gateway2", [&] {
            bool worked = from_ordercache_gateway2.read([&](std::string_view message) { gateway2.on_message(message); });
            worked = from_takerbasic.read([&](std::string_view bytes) { gateway2.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            if (gateway2_order_entry) worked = gateway2_order_entry->poll([&](int fd, std::string_view bytes) {
                gateway2.on_bytes(gateway2_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = gateway2_sessions.find(fd); gone != gateway2_sessions.end()) {
                    gateway2.disconnect(gone->second);
                    gateway2_sessions.erase(gone);
                }
            }, [&](int fd) { gateway2_sessions.emplace(fd, gateway2.connect([server = gateway2_order_entry.get(), fd](const char* b, std::size_t n) { server->send(fd, b, n); })); }) || worked;
            gateway2.tick();
            if (gateway2.ended(takerbasic_client)) {
                gateway2.disconnect(takerbasic_client);
                takerbasic_client = gateway2.connect(takerbasic_reply);
                worked = true;
            }
            for (auto session = gateway2_sessions.begin(); session != gateway2_sessions.end(); ) {
                if (!gateway2.ended(session->second)) { ++session; continue; }
                if (gateway2_order_entry) gateway2_order_entry->close(session->first);
                gateway2.disconnect(session->second);
                session = gateway2_sessions.erase(session);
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

        // The start of the day, as the Gtp feed starts: before anything else it publishes.
        {
            sim::ipc_ns::phase_announced_message start{};
            start.timestamp.set(sim::send_time_nanos());
            auto gtp_start_of_day = sim::to_gtp_start_of_day(start);
            gtp.publish_message(reinterpret_cast<const char*>(&gtp_start_of_day), sizeof gtp_start_of_day);
            for (const auto instrument : sim::listed_instruments) {
                auto gtp_instrument_directory = sim::to_gtp_instrument_directory(start, instrument);
                gtp.publish_message(reinterpret_cast<const char*>(&gtp_instrument_directory), sizeof gtp_instrument_directory);
            }
            gtp.flush();
        }
        engine_thread.start();
        sequencer_thread.start();
        day_thread.start();
        gtp_thread.start();
        ordercache_thread.start();
        gateway1_thread.start();
        gateway2_thread.start();
        ntgirecovery_thread.start();
        makerbasic_thread.start();
        takerbasic_thread.start();

        // The startup run, taken in turns: one trader acts, the venue settles, the next acts. The
        // same orders meet in the same order every time, whatever the threads' timing.
        if (!serve) {
            // Everyone is logged in before the first turn.
            bool settled = sim::quiesce({ &to_sequencer_ordercache, &sequenced, &to_clients_ordercache, &to_ordercache_gateway1, &from_ordercache_gateway1, &to_ordercache_gateway2, &from_ordercache_gateway2, &from_day, &to_gtp, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_ntgirecovery }, { &engine_thread, &sequencer_thread, &gateway1_thread, &gateway2_thread, &ordercache_thread, &day_thread, &gtp_thread, &makerbasic_thread, &takerbasic_thread, &ntgirecovery_thread }, std::chrono::milliseconds(5000));
            for (int tick = 0; tick < 20; ++tick) {
                for (const auto& scheduled : decltype(day_component)::schedule) {
                    if (!(tick == scheduled.tick)) continue;
                    day_component.request(scheduled);
                    settled = sim::quiesce({ &to_sequencer_ordercache, &sequenced, &to_clients_ordercache, &to_ordercache_gateway1, &from_ordercache_gateway1, &to_ordercache_gateway2, &from_ordercache_gateway2, &from_day, &to_gtp, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_ntgirecovery }, { &engine_thread, &sequencer_thread, &gateway1_thread, &gateway2_thread, &ordercache_thread, &day_thread, &gtp_thread, &makerbasic_thread, &takerbasic_thread, &ntgirecovery_thread }, std::chrono::milliseconds(5000)) && settled;
                }
                makerbasic_turn.ask();
                settled = makerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_ordercache, &sequenced, &to_clients_ordercache, &to_ordercache_gateway1, &from_ordercache_gateway1, &to_ordercache_gateway2, &from_ordercache_gateway2, &from_day, &to_gtp, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_ntgirecovery }, { &engine_thread, &sequencer_thread, &gateway1_thread, &gateway2_thread, &ordercache_thread, &day_thread, &gtp_thread, &makerbasic_thread, &takerbasic_thread, &ntgirecovery_thread }, std::chrono::milliseconds(5000)) && settled;
                takerbasic_turn.ask();
                settled = takerbasic_turn.wait() && settled;
                settled = sim::quiesce({ &to_sequencer_ordercache, &sequenced, &to_clients_ordercache, &to_ordercache_gateway1, &from_ordercache_gateway1, &to_ordercache_gateway2, &from_ordercache_gateway2, &from_day, &to_gtp, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_ntgirecovery }, { &engine_thread, &sequencer_thread, &gateway1_thread, &gateway2_thread, &ordercache_thread, &day_thread, &gtp_thread, &makerbasic_thread, &takerbasic_thread, &ntgirecovery_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            for (const auto& scheduled : decltype(day_component)::schedule) {
                if (!(scheduled.tick >= 20)) continue;
                day_component.request(scheduled);
                settled = sim::quiesce({ &to_sequencer_ordercache, &sequenced, &to_clients_ordercache, &to_ordercache_gateway1, &from_ordercache_gateway1, &to_ordercache_gateway2, &from_ordercache_gateway2, &from_day, &to_gtp, &to_makerbasic, &from_makerbasic, &to_takerbasic, &from_takerbasic, &to_ntgirecovery }, { &engine_thread, &sequencer_thread, &gateway1_thread, &gateway2_thread, &ordercache_thread, &day_thread, &gtp_thread, &makerbasic_thread, &takerbasic_thread, &ntgirecovery_thread }, std::chrono::milliseconds(5000)) && settled;
            }
            if (!settled)
                std::puts("lseg-simulator: the run did not settle between turns — see the counts below");
        }

        // --serve: live venue. Tcp order entry on the gateway thread; Udp multicast market data.
        if (serve) {
            std::puts("lseg-simulator: serving — order entry on Tcp, market data on Udp multicast (Ctrl-C to stop)");
            while (serving.load(std::memory_order_acquire))
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::puts("lseg-simulator: stopping");
        }

        // Stop in producer order. Each link a component reads is closed once it has stopped: nothing
        // reads it again, so a component still writing to it - the gateway answering a trader that
        // has gone - stops waiting for room, and is free to stop in its turn.
        makerbasic_thread.stop();
        to_makerbasic.close();
        takerbasic_thread.stop();
        to_takerbasic.close();
        gateway1_thread.stop();
        from_ordercache_gateway1.close();
        from_makerbasic.close();
        gateway2_thread.stop();
        from_ordercache_gateway2.close();
        from_takerbasic.close();
        ordercache_thread.stop();
        to_clients_ordercache.close();
        to_ordercache_gateway1.close();
        to_ordercache_gateway2.close();
        day_thread.stop();
        sequencer_thread.stop();
        to_sequencer_ordercache.close();
        from_day.close();
        engine_thread.stop();
        sequenced.close();
        gtp_thread.stop();
        to_gtp.close();
        ntgirecovery_thread.stop();
        to_ntgirecovery.close();

        // NtgiRecovery self-check: a user logged on at the order entry is served again what it was told; one not is refused.
        {
            const auto absent = sim::replay::ntgirecovery::ask(ntgirecovery, "TESTER", "tester01", 1, 1);
            std::printf("lseg-simulator: NtgiRecovery refused TESTER's logon with %lld: no session at the order entry\n", absent.refused);
            const auto served = sim::replay::ntgirecovery::ask(ntgirecovery, "MAKER1", "maker001", 1, 1);   // from the first message the partition numbered
            std::printf("lseg-simulator: NtgiRecovery answered MAKER1 %lld, served %llu of the %zu messages kept, reported %lld\n", served.ack, (unsigned long long)served.served, ntgirecovery.kept(), served.report);
            const auto unknown = sim::replay::ntgirecovery::ask(ntgirecovery, "MAKER1", "maker001", 2, 1);
            std::printf("lseg-simulator: NtgiRecovery answered a request for partition 2 %lld, served %llu\n", unknown.ack, (unsigned long long)unknown.served);
        }
        std::printf("lseg-simulator: trader %s (%s) entered %llu, canceled %llu, reject=%llu, execution_report=%llu, order_cancel_reject=%llu\n",
                    makerbasic.name().c_str(), makerbasic.logged_in() ? "logged on" : "not logged on",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(),
            (unsigned long long)makerbasic.answers().reject_message,
            (unsigned long long)makerbasic.answers().execution_report_message,
            (unsigned long long)makerbasic.answers().order_cancel_reject_message);
        std::printf("lseg-simulator: trader %s (%s) entered %llu, canceled %llu, reject=%llu, execution_report=%llu, order_cancel_reject=%llu\n",
                    takerbasic.name().c_str(), takerbasic.logged_in() ? "logged on" : "not logged on",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(),
            (unsigned long long)takerbasic.answers().reject_message,
            (unsigned long long)takerbasic.answers().execution_report_message,
            (unsigned long long)takerbasic.answers().order_cancel_reject_message);
        std::printf("lseg-simulator: %llu trades matched, ipc carried %llu order + %llu event messages\n",
                    (unsigned long long)trades.load(), (unsigned long long)ipc_msgs.load(), (unsigned long long)ipc_events.load());
        return 0;
    }
};

}  // namespace program
