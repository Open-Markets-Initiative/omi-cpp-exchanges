#pragma once

// Generated Investors Exchange Equities Production Deep feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/deep/PacketPublisher.hpp"
#include <algorithm>
#include <cstddef>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>
#include <memory>
#include "protocols/marketdata/deep/book/Book.hpp"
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
        sim::IpcSocket to_deep("engine -> deep", sim::IpcSocket::End::Reads, cfg.to_deep_link.host, cfg.to_deep_link.port);
        sim::MessageSocket to_deepsnap("deep -> deepsnap", sim::MessageSocket::End::Writes, cfg.to_deepsnap_link.host, cfg.to_deepsnap_link.port);
        sim::MessageSocket to_deepgapfill("deep -> deepgapfill", sim::MessageSocket::End::Writes, cfg.to_deepgapfill_link.host, cfg.to_deepgapfill_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog deep_rec("recordings/marketdata/Deep.dat");
        net::UdpMulticastPublisher deep_mc_a(cfg.deep_feed_a.host, cfg.deep_feed_a.port);
        net::UdpMulticastPublisher deep_mc_b(cfg.deep_feed_b.host, cfg.deep_feed_b.port);
        sim::deep::PacketPublisher deep("", [&](const char* s, std::size_t n) { deep_rec(s, n); deep_mc_a(s, n); deep_mc_b(s, n); });
        sim::Listed deep_listed;   // what the instrument store said of each instrument, as the engine said it on
        const auto deep_book_held = std::make_unique<sim::deep::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
        auto& deep_book = *deep_book_held;

        // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
        // Deep publishes each event of the engine as one (<Events>): what it holds of one goes out as the event ends, in the order first made.
        std::vector<std::tuple<std::string, std::string, std::variant<iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message, iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message>>> deep_event;   // each message held: its key, its instrument, the message
        const auto deep_hold = [&](std::string key, std::string instrument, const auto& made) {
            const auto held = std::find_if(deep_event.begin(), deep_event.end(), [&](const auto& each) { return std::get<0>(each) == key; });
            if (held == deep_event.end()) { deep_event.emplace_back(std::move(key), std::move(instrument), made); }
            else { std::get<2>(*held) = made; }   // the last made of its key, where the first stood
        };
        const auto deep_event_ended = [&]() {
            if (deep_event.empty()) { return; }
            for (std::size_t at = 0; at < deep_event.size(); ++at) {
                const bool last = std::none_of(deep_event.begin() + static_cast<std::ptrdiff_t>(at) + 1, deep_event.end(), [&](const auto& later) { return std::get<1>(later) == std::get<1>(deep_event[at]); });   // the last held of its instrument
                if (const auto* made = std::get_if<0>(&std::get<2>(deep_event[at]))) {
                    auto message = *made;
                    if (last) { message.fields.event_flags.set(static_cast<std::remove_cvref_t<decltype(message.fields.event_flags.get().value())>>(1)); }
                    deep.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&message), sizeof message);
                }
                if (const auto* made = std::get_if<1>(&std::get<2>(deep_event[at]))) {
                    auto message = *made;
                    if (last) { message.fields.event_flags.set(static_cast<std::remove_cvref_t<decltype(message.fields.event_flags.get().value())>>(1)); }
                    deep.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&message), sizeof message);
                }
            }
            deep_event.clear();
            deep.flush();
        };
        sim::IpcEventServer deep_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked_1 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
                const auto deep_booked_2 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::deep::book::Quantity>(t.quantity.get().value()));
                deep_book.top(sim::deep::book::Key::of(t.symbol.get().value()));
                // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N') {
                    auto deep_trade = sim::to_deep_trade(t, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trade), sizeof deep_trade);
                }
                if (static_cast<char>(t.auction.get().value()) != 'N') {
                    auto deep_cross_trade = sim::to_deep_cross_trade(t, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_cross_trade), sizeof deep_cross_trade);
                }
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_traded_resting_buy = sim::to_deep_level_traded_resting_buy(t, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.symbol), sizeof deep_level_traded_resting_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.price), sizeof deep_level_traded_resting_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_buy.fields.symbol), sizeof deep_level_traded_resting_buy.fields.symbol), deep_level_traded_resting_buy);
                }
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_traded_resting_sell = sim::to_deep_level_traded_resting_sell(t, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.symbol), sizeof deep_level_traded_resting_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.price), sizeof deep_level_traded_resting_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_resting_sell.fields.symbol), sizeof deep_level_traded_resting_sell.fields.symbol), deep_level_traded_resting_sell);
                }
                if (deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_traded_arriving_buy = sim::to_deep_level_traded_arriving_buy(t, deep_booked_2);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.symbol), sizeof deep_level_traded_arriving_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.price), sizeof deep_level_traded_arriving_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_buy.fields.symbol), sizeof deep_level_traded_arriving_buy.fields.symbol), deep_level_traded_arriving_buy);
                }
                if (deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_traded_arriving_sell = sim::to_deep_level_traded_arriving_sell(t, deep_booked_2);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.symbol), sizeof deep_level_traded_arriving_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.price), sizeof deep_level_traded_arriving_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_traded_arriving_sell.fields.symbol), sizeof deep_level_traded_arriving_sell.fields.symbol), deep_level_traded_arriving_sell);
                }
                if (t.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked = static_cast<char>(o.display.get().value()) == 'Y' ? deep_book.order_add(static_cast<sim::deep::book::OrderId>(o.order_id.get().value()), sim::deep::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deep::book::Side::Bid : sim::deep::book::Side::Ask, static_cast<sim::deep::book::Price>(o.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(o.quantity.get().value())) : sim::deep::book::OrderAddReport{};
                // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_rested_buy = sim::to_deep_level_rested_buy(o, deep_booked);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.symbol), sizeof deep_level_rested_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.price), sizeof deep_level_rested_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_rested_buy.fields.symbol), sizeof deep_level_rested_buy.fields.symbol), deep_level_rested_buy);
                }
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_rested_sell = sim::to_deep_level_rested_sell(o, deep_booked);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.symbol), sizeof deep_level_rested_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.price), sizeof deep_level_rested_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_rested_sell.fields.symbol), sizeof deep_level_rested_sell.fields.symbol), deep_level_rested_sell);
                }
                if (o.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked = deep_book.order_delete(static_cast<sim::deep::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_canceled_buy = sim::to_deep_level_canceled_buy(c, deep_booked);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.symbol), sizeof deep_level_canceled_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.price), sizeof deep_level_canceled_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_canceled_buy.fields.symbol), sizeof deep_level_canceled_buy.fields.symbol), deep_level_canceled_buy);
                }
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_canceled_sell = sim::to_deep_level_canceled_sell(c, deep_booked);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.symbol), sizeof deep_level_canceled_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.price), sizeof deep_level_canceled_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_canceled_sell.fields.symbol), sizeof deep_level_canceled_sell.fields.symbol), deep_level_canceled_sell);
                }
                if (c.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked = deep_book.order_delete(static_cast<sim::deep::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_eliminated_buy = sim::to_deep_level_eliminated_buy(e, deep_booked);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.symbol), sizeof deep_level_eliminated_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.price), sizeof deep_level_eliminated_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_eliminated_buy.fields.symbol), sizeof deep_level_eliminated_buy.fields.symbol), deep_level_eliminated_buy);
                }
                if (deep_booked.reported && deep_booked.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_eliminated_sell = sim::to_deep_level_eliminated_sell(e, deep_booked);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.symbol), sizeof deep_level_eliminated_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.price), sizeof deep_level_eliminated_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_eliminated_sell.fields.symbol), sizeof deep_level_eliminated_sell.fields.symbol), deep_level_eliminated_sell);
                }
                if (e.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                    auto deep_system_event = sim::to_deep_system_event(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_system_event), sizeof deep_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deep_start_of_system_hours = sim::to_deep_start_of_system_hours(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_start_of_system_hours), sizeof deep_start_of_system_hours);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deep_end_of_messages = sim::to_deep_end_of_messages(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_end_of_messages), sizeof deep_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_security_directory = sim::to_deep_security_directory(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_security_directory), sizeof deep_security_directory);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_short_sale_price_test_spin = sim::to_deep_short_sale_price_test_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_spin), sizeof deep_short_sale_price_test_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_operational_halt_spin = sim::to_deep_operational_halt_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt_spin), sizeof deep_operational_halt_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_trading_status_spin = sim::to_deep_trading_status_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status_spin), sizeof deep_trading_status_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deep_retail_liquidity_spin = sim::to_deep_retail_liquidity_spin(s, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_retail_liquidity_spin), sizeof deep_retail_liquidity_spin);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                    auto deep_trading_status = sim::to_deep_trading_status(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status), sizeof deep_trading_status);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto deep_trading_status_accepting = sim::to_deep_trading_status_accepting(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trading_status_accepting), sizeof deep_trading_status_accepting);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                    auto deep_operational_halt = sim::to_deep_operational_halt(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt), sizeof deep_operational_halt);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'N') {
                    auto deep_operational_halt_lifted = sim::to_deep_operational_halt_lifted(s);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_operational_halt_lifted), sizeof deep_operational_halt_lifted);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(q.cross.get().value()) == 'O' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_official_opening_price = sim::to_deep_official_opening_price(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_official_opening_price), sizeof deep_official_opening_price);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_official_closing_price = sim::to_deep_official_closing_price(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_official_closing_price), sizeof deep_official_closing_price);
                }
                if (static_cast<char>(q.cross.get().value()) == 'O') {
                    auto deep_opening_process_complete = sim::to_deep_opening_process_complete(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_opening_process_complete), sizeof deep_opening_process_complete);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C') {
                    auto deep_closing_process_complete = sim::to_deep_closing_process_complete(q);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_closing_process_complete), sizeof deep_closing_process_complete);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::imbalance_indicated_message& i) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // imbalance_indicated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (i.collar_reference.get().value() == 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_auction_information = sim::to_deep_auction_information(i);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_auction_information), sizeof deep_auction_information);
                }
                if (i.collar_reference.get().value() != 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deep_volatility_auction_information = sim::to_deep_volatility_auction_information(i);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_volatility_auction_information), sizeof deep_volatility_auction_information);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y' ? deep_book.order_replace(static_cast<sim::deep::book::OrderId>(w.order_id.get().value()), static_cast<sim::deep::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deep::book::Price>(w.price.get().value()) * sim::deep::book::price_scale(4), static_cast<sim::deep::book::Quantity>(w.quantity.get().value())) : sim::deep::book::OrderReplaceReport{};
                const auto deep_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value())) : sim::deep::book::OrderDeleteReport{};
                const auto deep_booked_3 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N' ? deep_book.order_delete(static_cast<sim::deep::book::OrderId>(w.order_id.get().value())) : sim::deep::book::OrderDeleteReport{};
                // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid && deep_booked_1.moved != static_cast<sim::deep::book::Price>(0)) {
                    auto deep_level_replaced_left_buy = sim::to_deep_level_replaced_left_buy(w, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.symbol), sizeof deep_level_replaced_left_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.price), sizeof deep_level_replaced_left_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_buy.fields.symbol), sizeof deep_level_replaced_left_buy.fields.symbol), deep_level_replaced_left_buy);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask && deep_booked_1.moved != static_cast<sim::deep::book::Price>(0)) {
                    auto deep_level_replaced_left_sell = sim::to_deep_level_replaced_left_sell(w, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.symbol), sizeof deep_level_replaced_left_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.price), sizeof deep_level_replaced_left_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_left_sell.fields.symbol), sizeof deep_level_replaced_left_sell.fields.symbol), deep_level_replaced_left_sell);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_rested_buy = sim::to_deep_level_replaced_rested_buy(w, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.symbol), sizeof deep_level_replaced_rested_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.price), sizeof deep_level_replaced_rested_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_buy.fields.symbol), sizeof deep_level_replaced_rested_buy.fields.symbol), deep_level_replaced_rested_buy);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && w.quantity.get().value() != 0 && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_rested_sell = sim::to_deep_level_replaced_rested_sell(w, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.symbol), sizeof deep_level_replaced_rested_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.price), sizeof deep_level_replaced_rested_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_rested_sell.fields.symbol), sizeof deep_level_replaced_rested_sell.fields.symbol), deep_level_replaced_rested_sell);
                }
                if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y' && static_cast<char>(w.display.get().value()) != 'N' && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_emptied_buy = sim::to_deep_level_replaced_emptied_buy(w, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.symbol), sizeof deep_level_replaced_emptied_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.price), sizeof deep_level_replaced_emptied_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_buy.fields.symbol), sizeof deep_level_replaced_emptied_buy.fields.symbol), deep_level_replaced_emptied_buy);
                }
                if (w.quantity.get().value() == 0 && static_cast<char>(w.arrival.get().value()) != 'Y' && static_cast<char>(w.display.get().value()) != 'N' && deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_emptied_sell = sim::to_deep_level_replaced_emptied_sell(w, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.symbol), sizeof deep_level_replaced_emptied_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.price), sizeof deep_level_replaced_emptied_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_emptied_sell.fields.symbol), sizeof deep_level_replaced_emptied_sell.fields.symbol), deep_level_replaced_emptied_sell);
                }
                if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && deep_booked_3.reported && deep_booked_3.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_hidden_buy = sim::to_deep_level_replaced_hidden_buy(w, deep_booked_3);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.symbol), sizeof deep_level_replaced_hidden_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.price), sizeof deep_level_replaced_hidden_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_buy.fields.symbol), sizeof deep_level_replaced_hidden_buy.fields.symbol), deep_level_replaced_hidden_buy);
                }
                if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && deep_booked_3.reported && deep_booked_3.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_hidden_sell = sim::to_deep_level_replaced_hidden_sell(w, deep_booked_3);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.symbol), sizeof deep_level_replaced_hidden_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.price), sizeof deep_level_replaced_hidden_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_hidden_sell.fields.symbol), sizeof deep_level_replaced_hidden_sell.fields.symbol), deep_level_replaced_hidden_sell);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_replaced_traded_buy = sim::to_deep_level_replaced_traded_buy(w, deep_booked_2);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.symbol), sizeof deep_level_replaced_traded_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.price), sizeof deep_level_replaced_traded_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_buy.fields.symbol), sizeof deep_level_replaced_traded_buy.fields.symbol), deep_level_replaced_traded_buy);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && deep_booked_2.reported && deep_booked_2.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_replaced_traded_sell = sim::to_deep_level_replaced_traded_sell(w, deep_booked_2);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.symbol), sizeof deep_level_replaced_traded_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.price), sizeof deep_level_replaced_traded_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_replaced_traded_sell.fields.symbol), sizeof deep_level_replaced_traded_sell.fields.symbol), deep_level_replaced_traded_sell);
                }
                if (w.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // Deep keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deep_booked_1 = deep_book.order_execute(static_cast<sim::deep::book::OrderId>(y.order_id.get().value()), static_cast<sim::deep::book::Quantity>(y.quantity.get().value()));
                deep_book.top(sim::deep::book::Key::of(y.symbol.get().value()));
                // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Bid) {
                    auto deep_level_reduced_buy = sim::to_deep_level_reduced_buy(y, deep_booked_1);
                    deep_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.symbol), sizeof deep_level_reduced_buy.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.price), sizeof deep_level_reduced_buy.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_reduced_buy.fields.symbol), sizeof deep_level_reduced_buy.fields.symbol), deep_level_reduced_buy);
                }
                if (deep_booked_1.reported && deep_booked_1.order_side == sim::deep::book::Side::Ask) {
                    auto deep_level_reduced_sell = sim::to_deep_level_reduced_sell(y, deep_booked_1);
                    deep_hold(std::string("1") + std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.symbol), sizeof deep_level_reduced_sell.fields.symbol) + std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.price), sizeof deep_level_reduced_sell.fields.price), std::string(reinterpret_cast<const char*>(&deep_level_reduced_sell.fields.symbol), sizeof deep_level_reduced_sell.fields.symbol), deep_level_reduced_sell);
                }
                if (y.ends_event.get().value() != 0) { deep_event_ended(); }   // the engine's event ends: what Deep holds of it goes out
                deep.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::trade_broken_message& x) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(x.auction.get().value()) == 'N') {
                    auto deep_trade_break = sim::to_deep_trade_break(x, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_trade_break), sizeof deep_trade_break);
                }
                if (static_cast<char>(x.auction.get().value()) != 'N') {
                    auto deep_cross_trade_break = sim::to_deep_cross_trade_break(x, deep_listed);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_cross_trade_break), sizeof deep_cross_trade_break);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                deep_event_ended();   // a message outside any event of the engine: what Deep holds goes out first
                // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto deep_short_sale_price_test_triggered = sim::to_deep_short_sale_price_test_triggered(r);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_triggered), sizeof deep_short_sale_price_test_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto deep_short_sale_price_test_continued = sim::to_deep_short_sale_price_test_continued(r);
                    deep.publish_message(reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                    sim::write_blocking(to_deepsnap, reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                    sim::write_blocking(to_deepgapfill, reinterpret_cast<const char*>(&deep_short_sale_price_test_continued), sizeof deep_short_sale_price_test_continued);
                }
                deep.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { deep_listed.on_instrument(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});

        std::printf("iex-deep: publishing line A to %s:%u\n", cfg.deep_feed_a.host.c_str(), (unsigned)cfg.deep_feed_a.port);
        std::printf("iex-deep: publishing line B to %s:%u\n", cfg.deep_feed_b.host.c_str(), (unsigned)cfg.deep_feed_b.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deep");
        auto finished = [&] {
            return to_deep.finished(true)
                && to_deepsnap.flushed()
                && to_deepgapfill.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deep.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) deep_rec.mark(*asked); deep_events.on_message(message); ++handled; }) || worked;
            to_deepsnap.deliver();
            to_deepgapfill.deliver();
            deep.idle();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_deep.gaps() > 0) std::printf("iex-deep: %llu gap(s) on engine -> deep — messages were lost\n", (unsigned long long)to_deep.gaps());
        std::printf("iex-deep: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(deep.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
