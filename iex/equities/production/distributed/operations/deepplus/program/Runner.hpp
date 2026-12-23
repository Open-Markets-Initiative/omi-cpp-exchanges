#pragma once

// Generated Investors Exchange Equities Production DeepPlus feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/deepplus/PacketPublisher.hpp"
#include <memory>
#include "protocols/marketdata/deepplus/book/Book.hpp"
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
        sim::IpcSocket to_deepplus("engine -> deepplus", sim::IpcSocket::End::Reads, cfg.to_deepplus_link.host, cfg.to_deepplus_link.port);
        sim::MessageSocket to_deepplussnap("deepplus -> deepplussnap", sim::MessageSocket::End::Writes, cfg.to_deepplussnap_link.host, cfg.to_deepplussnap_link.port);
        sim::MessageSocket to_deepplusgapfill("deepplus -> deepplusgapfill", sim::MessageSocket::End::Writes, cfg.to_deepplusgapfill_link.host, cfg.to_deepplusgapfill_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog deepplus_rec("recordings/marketdata/DeepPlus.dat");
        net::UdpMulticastPublisher deepplus_mc_a(cfg.deepplus_feed_a.host, cfg.deepplus_feed_a.port);
        net::UdpMulticastPublisher deepplus_mc_b(cfg.deepplus_feed_b.host, cfg.deepplus_feed_b.port);
        sim::deepplus::PacketPublisher deepplus("", [&](const char* s, std::size_t n) { deepplus_rec(s, n); deepplus_mc_a(s, n); deepplus_mc_b(s, n); });
        sim::Listed deepplus_listed;   // what the instrument store said of each instrument, as the engine said it on
        sim::Numbering deepplus_numbers{48};   // its own numbers of orders and fills, each instrument's prefix above its count
        const auto deepplus_book_held = std::make_unique<sim::deepplus::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
        auto& deepplus_book = *deepplus_book_held;

        // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
        sim::IpcEventServer deepplus_events(
            [&](const sim::ipc_ns::trade_message& t) {
                deepplus_numbers.draw(t.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(t.symbol.get_trimmed().value()), static_cast<std::uint64_t>(t.execution_id.get().value()));   // and the message draws its own, kept by its match
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(t.quantity.get().value()));
                deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(t.quantity.get().value()));
                deepplus_book.top(sim::deepplus::book::Key::of(t.symbol.get().value()));
                // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'N') {
                    auto deepplus_order_executed = sim::to_deepplus_order_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                }
                if (static_cast<char>(t.resting_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                    auto deepplus_cross_executed = sim::to_deepplus_cross_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_executed), sizeof deepplus_cross_executed);
                }
                if (static_cast<char>(t.aggressor_display.get().value()) == 'Y' && static_cast<char>(t.auction.get().value()) != 'N') {
                    auto deepplus_cross_aggressor_executed = sim::to_deepplus_cross_aggressor_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_aggressor_executed), sizeof deepplus_cross_aggressor_executed);
                }
                if (static_cast<char>(t.auction.get().value()) == 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto deepplus_trade = sim::to_deepplus_trade(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                }
                if (static_cast<char>(t.aggressor_display.get().value()) == 'N' && static_cast<char>(t.auction.get().value()) != 'N' && static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto deepplus_cross_trade = sim::to_deepplus_cross_trade(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_trade), sizeof deepplus_cross_trade);
                }
                if (t.replaced_order_id.get().value() != 0) {
                    auto deepplus_replaced_traded = sim::to_deepplus_replaced_traded(t, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                if (static_cast<char>(o.display.get().value()) == 'Y') { deepplus_book.order_add(static_cast<sim::deepplus::book::OrderId>(o.order_id.get().value()), sim::deepplus::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::deepplus::book::Side::Bid : sim::deepplus::book::Side::Ask, static_cast<sim::deepplus::book::Price>(o.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(o.quantity.get().value())); }
                // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(o.display.get().value()) == 'Y') {
                    auto deepplus_add_order = sim::to_deepplus_add_order(o, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_add_order), sizeof deepplus_add_order);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(c.display.get().value()) == 'Y') {
                    auto deepplus_order_delete = sim::to_deepplus_order_delete(c, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_delete), sizeof deepplus_order_delete);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_accepted_message& a) {
                deepplus_numbers.order(a.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(a.symbol.get_trimmed().value()), static_cast<std::uint64_t>(a.order_id.get().value()));   // the order draws its number
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deepplus_booked = deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (deepplus_booked.reported) {
                    auto deepplus_order_eliminated = sim::to_deepplus_order_eliminated(e, deepplus_numbers, deepplus_booked);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_eliminated), sizeof deepplus_order_eliminated);
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                    auto deepplus_system_event = sim::to_deepplus_system_event(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_system_event), sizeof deepplus_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deepplus_start_of_system_hours = sim::to_deepplus_start_of_system_hours(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_start_of_system_hours), sizeof deepplus_start_of_system_hours);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto deepplus_end_of_messages = sim::to_deepplus_end_of_messages(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_end_of_messages), sizeof deepplus_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                    auto deepplus_security_directory = sim::to_deepplus_security_directory(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_security_directory), sizeof deepplus_security_directory);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_short_sale_price_test_spin = sim::to_deepplus_short_sale_price_test_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_spin), sizeof deepplus_short_sale_price_test_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_operational_halt_spin = sim::to_deepplus_operational_halt_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt_spin), sizeof deepplus_operational_halt_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_trading_status_spin = sim::to_deepplus_trading_status_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status_spin), sizeof deepplus_trading_status_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto deepplus_retail_liquidity_spin = sim::to_deepplus_retail_liquidity_spin(s, deepplus_listed);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_retail_liquidity_spin), sizeof deepplus_retail_liquidity_spin);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                    auto deepplus_trading_status = sim::to_deepplus_trading_status(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status), sizeof deepplus_trading_status);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto deepplus_trading_status_accepting = sim::to_deepplus_trading_status_accepting(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trading_status_accepting), sizeof deepplus_trading_status_accepting);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                    auto deepplus_operational_halt = sim::to_deepplus_operational_halt(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt), sizeof deepplus_operational_halt);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'N') {
                    auto deepplus_operational_halt_lifted = sim::to_deepplus_operational_halt_lifted(s);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_operational_halt_lifted), sizeof deepplus_operational_halt_lifted);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(q.cross.get().value()) == 'O') {
                    auto deepplus_opening_process_complete = sim::to_deepplus_opening_process_complete(q);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_opening_process_complete), sizeof deepplus_opening_process_complete);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C') {
                    auto deepplus_closing_process_complete = sim::to_deepplus_closing_process_complete(q);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_closing_process_complete), sizeof deepplus_closing_process_complete);
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::imbalance_indicated_message&) {},
            [&](const sim::ipc_ns::order_replaced_message& w) {
                deepplus_numbers.order(w.symbol.get_trimmed().value(), deepplus_listed.listing_numberprefix_number(w.symbol.get_trimmed().value()), static_cast<std::uint64_t>(w.replacement_id.get().value()));   // the order draws its number
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                if (static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y') { deepplus_book.order_replace(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value()), static_cast<sim::deepplus::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::deepplus::book::Price>(w.price.get().value()) * sim::deepplus::book::price_scale(4), static_cast<sim::deepplus::book::Quantity>(w.quantity.get().value())); }
                if (static_cast<char>(w.arrival.get().value()) == 'Y') { deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value())); }
                if (static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N') { deepplus_book.order_delete(static_cast<sim::deepplus::book::OrderId>(w.order_id.get().value())); }
                // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deepplus_replaced_delete = sim::to_deepplus_replaced_delete(w, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_delete), sizeof deepplus_replaced_delete);
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deepplus_replaced_add = sim::to_deepplus_replaced_add(w, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // DeepPlus keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto deepplus_booked_1 = deepplus_book.order_execute(static_cast<sim::deepplus::book::OrderId>(y.order_id.get().value()), static_cast<sim::deepplus::book::Quantity>(y.quantity.get().value()));
                deepplus_book.top(sim::deepplus::book::Key::of(y.symbol.get().value()));
                // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(y.display.get().value()) == 'Y' && deepplus_booked_1.reported) {
                    auto deepplus_order_reduced = sim::to_deepplus_order_reduced(y, deepplus_numbers, deepplus_booked_1);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_order_reduced), sizeof deepplus_order_reduced);
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::trade_broken_message& x) {
                // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(x.auction.get().value()) == 'N') {
                    auto deepplus_trade_break = sim::to_deepplus_trade_break(x, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_trade_break), sizeof deepplus_trade_break);
                }
                if (static_cast<char>(x.auction.get().value()) != 'N') {
                    auto deepplus_cross_trade_break = sim::to_deepplus_cross_trade_break(x, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_cross_trade_break), sizeof deepplus_cross_trade_break);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto deepplus_short_sale_price_test_triggered = sim::to_deepplus_short_sale_price_test_triggered(r);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_triggered), sizeof deepplus_short_sale_price_test_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto deepplus_short_sale_price_test_continued = sim::to_deepplus_short_sale_price_test_continued(r);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                    sim::write_blocking(to_deepplusgapfill, reinterpret_cast<const char*>(&deepplus_short_sale_price_test_continued), sizeof deepplus_short_sale_price_test_continued);
                }
                deepplus.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { deepplus_listed.on_instrument(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});

        std::printf("iex-deepplus: publishing line A to %s:%u\n", cfg.deepplus_feed_a.host.c_str(), (unsigned)cfg.deepplus_feed_a.port);
        std::printf("iex-deepplus: publishing line B to %s:%u\n", cfg.deepplus_feed_b.host.c_str(), (unsigned)cfg.deepplus_feed_b.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deepplus");
        auto finished = [&] {
            return to_deepplus.finished(true)
                && to_deepplussnap.flushed()
                && to_deepplusgapfill.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deepplus.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) deepplus_rec.mark(*asked); deepplus_events.on_message(message); ++handled; }) || worked;
            to_deepplussnap.deliver();
            to_deepplusgapfill.deliver();
            deepplus.idle();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_deepplus.gaps() > 0) std::printf("iex-deepplus: %llu gap(s) on engine -> deepplus — messages were lost\n", (unsigned long long)to_deepplus.gaps());
        std::printf("iex-deepplus: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(deepplus.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
