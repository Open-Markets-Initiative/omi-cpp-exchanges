#pragma once

// Generated London Stock Exchange Open Gtp feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/gtp/PacketPublisher.hpp"
#include <memory>
#include "protocols/marketdata/gtp/book/Book.hpp"
#include "protocols/ipc/IpcBus.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/SocketLink.hpp"
#include "MarketDataLog.hpp"
#include "net/Network.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <thread>

#include "Settings.hpp"

namespace program {

// Interrupted by the launcher stopping the venue; the handler only asks.
inline std::atomic<bool> running{true};
inline void on_interrupt(int) { running.store(false, std::memory_order_release); }

// Called by main.cpp before anything else: a signal only asks the run to stop.
inline void stop_on_signals() {
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The feed's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket to_gtp("engine -> gtp", sim::IpcSocket::End::Reads, cfg.to_gtp_link.host, cfg.to_gtp_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog gtp_rec("recordings/marketdata/Gtp.dat");
        net::UdpMulticastPublisher gtp_mc(cfg.gtp_feed.host, cfg.gtp_feed.port);
        sim::gtp::PacketPublisher gtp("A", [&](const char* s, std::size_t n) { gtp_rec(s, n); gtp_mc(s, n); });
        const auto gtp_book_held = std::make_unique<sim::gtp::book::MarketByOrder>();   // Lseg.Lse.Sets.Ipc.MarketByOrder: what the feed says of an order, it reads here
        auto& gtp_book = *gtp_book_held;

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

        std::printf("lseg-gtp: publishing to %s:%u\n", cfg.gtp_feed.host.c_str(), (unsigned)cfg.gtp_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("lseg-gtp");
        auto finished = [&] {
            return to_gtp.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_gtp.read([&](std::string_view message) { gtp_events.on_message(message); ++handled; }) || worked;
            gtp.idle();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_gtp.gaps() > 0) std::printf("lseg-gtp: %llu gap(s) on engine -> gtp — messages were lost\n", (unsigned long long)to_gtp.gaps());
        std::printf("lseg-gtp: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(gtp.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
