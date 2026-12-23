#pragma once

// Generated Investors Exchange Equities Production Tops feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/tops/PacketPublisher.hpp"
#include <algorithm>
#include <cstddef>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>
#include <memory>
#include "protocols/marketdata/tops/book/Book.hpp"
#include <cstring>
#include <map>
#include <string>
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
        sim::IpcSocket to_tops("engine -> tops", sim::IpcSocket::End::Reads, cfg.to_tops_link.host, cfg.to_tops_link.port);
        sim::MessageSocket to_topssnap("tops -> topssnap", sim::MessageSocket::End::Writes, cfg.to_topssnap_link.host, cfg.to_topssnap_link.port);
        sim::MessageSocket to_topsgapfill("tops -> topsgapfill", sim::MessageSocket::End::Writes, cfg.to_topsgapfill_link.host, cfg.to_topsgapfill_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog tops_rec("recordings/marketdata/Tops.dat");
        net::UdpMulticastPublisher tops_mc_a(cfg.tops_feed_a.host, cfg.tops_feed_a.port);
        net::UdpMulticastPublisher tops_mc_b(cfg.tops_feed_b.host, cfg.tops_feed_b.port);
        sim::tops::PacketPublisher tops("", [&](const char* s, std::size_t n) { tops_rec(s, n); tops_mc_a(s, n); tops_mc_b(s, n); });
        sim::Listed tops_listed;   // what the instrument store said of each instrument, as the engine said it on
        const auto tops_book_held = std::make_unique<sim::tops::book::MarketByPrice>();   // Iex.IexEquities.Equities.Ipc.MarketByPrice: what the feed says of an order, it reads here
        auto& tops_book = *tops_book_held;
        std::map<std::string, iex::iexequities::tops::iextp::v1_66::quote_update_message> tops_quote_update_message_last;   // the last quote_update_message Tops published for each instrument: one from its book goes where it differs

        // Market data: each feed's events, translated by the transforms declared for it (IexEquities.Ipc.Transforms.xml).
        // Tops publishes each event of the engine as one (<Events>): what it holds of one goes out as the event ends, in the order first made.
        std::vector<std::tuple<std::string, std::string, std::variant<iex::iexequities::tops::iextp::v1_66::quote_update_message>>> tops_event;   // each message held: its key, its instrument, the message
        const auto tops_hold = [&](std::string key, std::string instrument, const auto& made) {
            const auto held = std::find_if(tops_event.begin(), tops_event.end(), [&](const auto& each) { return std::get<0>(each) == key; });
            if (held == tops_event.end()) { tops_event.emplace_back(std::move(key), std::move(instrument), made); }
            else { std::get<2>(*held) = made; }   // the last made of its key, where the first stood
        };
        const auto tops_event_ended = [&]() {
            if (tops_event.empty()) { return; }
            for (std::size_t at = 0; at < tops_event.size(); ++at) {
                if (const auto* made = std::get_if<0>(&std::get<2>(tops_event[at]))) {
                    auto message = *made;
                    const auto message_last = tops_quote_update_message_last.find(std::string(reinterpret_cast<const char*>(&message.fields.symbol), sizeof message.fields.symbol));
                    if (message_last != tops_quote_update_message_last.end() && !(std::memcmp(&message_last->second.fields.ask_price, &message.fields.ask_price, sizeof message.fields.ask_price) != 0 || std::memcmp(&message_last->second.fields.ask_size, &message.fields.ask_size, sizeof message.fields.ask_size) != 0 || std::memcmp(&message_last->second.fields.bid_price, &message.fields.bid_price, sizeof message.fields.bid_price) != 0 || std::memcmp(&message_last->second.fields.bid_size, &message.fields.bid_size, sizeof message.fields.bid_size) != 0)) { continue; }   // the event left it as last published
                    tops_quote_update_message_last.insert_or_assign(std::string(reinterpret_cast<const char*>(&message.fields.symbol), sizeof message.fields.symbol), message);
                    tops.publish_message(reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&message), sizeof message);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&message), sizeof message);
                }
            }
            tops_event.clear();
            tops.flush();
        };
        sim::IpcEventServer tops_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                tops_book.order_execute(static_cast<sim::tops::book::OrderId>(t.resting_order_id.get().value()), static_cast<sim::tops::book::Quantity>(t.quantity.get().value()));
                tops_book.order_execute(static_cast<sim::tops::book::OrderId>(t.aggressor_order_id.get().value()), static_cast<sim::tops::book::Quantity>(t.quantity.get().value()));
                const auto tops_booked_3 = tops_book.top(sim::tops::book::Key::of(t.symbol.get().value()));
                // trade_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(t.auction.get().value()) == 'N') {
                    auto tops_trade = sim::to_tops_trade(t, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trade), sizeof tops_trade);
                }
                if (static_cast<char>(t.auction.get().value()) != 'N') {
                    auto tops_cross_trade = sim::to_tops_cross_trade(t, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_cross_trade), sizeof tops_cross_trade);
                }
                if (tops_booked_3.reported) {
                    auto tops_quote_traded = sim::to_tops_quote_traded(t, tops_booked_3);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_traded.fields.symbol), sizeof tops_quote_traded.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_traded.fields.symbol), sizeof tops_quote_traded.fields.symbol), tops_quote_traded);
                }
                if (t.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked = static_cast<char>(o.display.get().value()) == 'Y' ? tops_book.order_add(static_cast<sim::tops::book::OrderId>(o.order_id.get().value()), sim::tops::book::Key::of(o.symbol.get().value()), static_cast<char>(o.side.get().value()) == 'B' ? sim::tops::book::Side::Bid : sim::tops::book::Side::Ask, static_cast<sim::tops::book::Price>(o.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(o.quantity.get().value())) : sim::tops::book::OrderAddReport{};
                // order_rested_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked.reported) {
                    auto tops_quote_rested = sim::to_tops_quote_rested(o, tops_booked);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_rested.fields.symbol), sizeof tops_quote_rested.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_rested.fields.symbol), sizeof tops_quote_rested.fields.symbol), tops_quote_rested);
                }
                if (o.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked = tops_book.order_delete(static_cast<sim::tops::book::OrderId>(c.order_id.get().value()));
                // order_canceled_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked.reported) {
                    auto tops_quote_canceled = sim::to_tops_quote_canceled(c, tops_booked);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_canceled.fields.symbol), sizeof tops_quote_canceled.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_canceled.fields.symbol), sizeof tops_quote_canceled.fields.symbol), tops_quote_canceled);
                }
                if (c.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked = tops_book.order_delete(static_cast<sim::tops::book::OrderId>(e.order_id.get().value()));
                // order_eliminated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked.reported) {
                    auto tops_quote_eliminated = sim::to_tops_quote_eliminated(e, tops_booked);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_eliminated.fields.symbol), sizeof tops_quote_eliminated.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_eliminated.fields.symbol), sizeof tops_quote_eliminated.fields.symbol), tops_quote_eliminated);
                }
                if (e.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // phase_announced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(s.announcement.get().value()) != 'C' && static_cast<char>(s.announcement.get().value()) != 'S' && (static_cast<char>(s.announcement.get().value()) == 'O' || static_cast<char>(s.announcement.get().value()) == 'S' || static_cast<char>(s.announcement.get().value()) == 'Q' || static_cast<char>(s.announcement.get().value()) == 'M' || static_cast<char>(s.announcement.get().value()) == 'E' || static_cast<char>(s.announcement.get().value()) == 'C') && s.symbol.get_trimmed().value() == "ZEXIT") {
                    auto tops_system_event = sim::to_tops_system_event(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_system_event), sizeof tops_system_event);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'S' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto tops_start_of_system_hours = sim::to_tops_start_of_system_hours(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_start_of_system_hours), sizeof tops_start_of_system_hours);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'C' && s.symbol.get_trimmed().value() == "ZXIET") {
                    auto tops_end_of_messages = sim::to_tops_end_of_messages(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_end_of_messages), sizeof tops_end_of_messages);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O' && (s.symbol.get_trimmed().value() == "ZEXIT" || s.symbol.get_trimmed().value() == "ZIEXT" || s.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_security_directory = sim::to_tops_security_directory(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_security_directory), sizeof tops_security_directory);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_short_sale_price_test_spin = sim::to_tops_short_sale_price_test_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_spin), sizeof tops_short_sale_price_test_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_operational_halt_spin = sim::to_tops_operational_halt_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt_spin), sizeof tops_operational_halt_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_trading_status_spin = sim::to_tops_trading_status_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status_spin), sizeof tops_trading_status_spin);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_zero_quote = sim::to_tops_zero_quote(s);
                    tops_quote_update_message_last.insert_or_assign(std::string(reinterpret_cast<const char*>(&tops_zero_quote.fields.symbol), sizeof tops_zero_quote.fields.symbol), tops_zero_quote);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_zero_quote), sizeof tops_zero_quote);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'O') {
                    auto tops_retail_liquidity_spin = sim::to_tops_retail_liquidity_spin(s, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_retail_liquidity_spin), sizeof tops_retail_liquidity_spin);
                }
                if ((static_cast<char>(s.announcement.get().value()) == 'H' || static_cast<char>(s.announcement.get().value()) == 'T' || static_cast<char>(s.announcement.get().value()) == 'P')) {
                    auto tops_trading_status = sim::to_tops_trading_status(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status), sizeof tops_trading_status);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'A') {
                    auto tops_trading_status_accepting = sim::to_tops_trading_status_accepting(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trading_status_accepting), sizeof tops_trading_status_accepting);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'Y') {
                    auto tops_operational_halt = sim::to_tops_operational_halt(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt), sizeof tops_operational_halt);
                }
                if (static_cast<char>(s.announcement.get().value()) == 'N') {
                    auto tops_operational_halt_lifted = sim::to_tops_operational_halt_lifted(s);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_operational_halt_lifted), sizeof tops_operational_halt_lifted);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::cross_completed_message& q) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // cross_completed_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(q.cross.get().value()) == 'O' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_official_opening_price = sim::to_tops_official_opening_price(q);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_official_opening_price), sizeof tops_official_opening_price);
                }
                if (static_cast<char>(q.cross.get().value()) == 'C' && (q.symbol.get_trimmed().value() == "ZEXIT" || q.symbol.get_trimmed().value() == "ZIEXT" || q.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_official_closing_price = sim::to_tops_official_closing_price(q);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_official_closing_price), sizeof tops_official_closing_price);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::imbalance_indicated_message& i) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // imbalance_indicated_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (i.collar_reference.get().value() == 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_auction_information = sim::to_tops_auction_information(i);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_auction_information), sizeof tops_auction_information);
                }
                if (i.collar_reference.get().value() != 0 && (i.symbol.get_trimmed().value() == "ZEXIT" || i.symbol.get_trimmed().value() == "ZIEXT" || i.symbol.get_trimmed().value() == "ZXIET")) {
                    auto tops_volatility_auction_information = sim::to_tops_volatility_auction_information(i);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_volatility_auction_information), sizeof tops_volatility_auction_information);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                const auto tops_booked_1 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'Y' ? tops_book.order_replace(static_cast<sim::tops::book::OrderId>(w.order_id.get().value()), static_cast<sim::tops::book::OrderId>(w.replacement_id.get().value()), static_cast<sim::tops::book::Price>(w.price.get().value()) * sim::tops::book::price_scale(4), static_cast<sim::tops::book::Quantity>(w.quantity.get().value())) : sim::tops::book::OrderReplaceReport{};
                const auto tops_booked_2 = static_cast<char>(w.arrival.get().value()) == 'Y' ? tops_book.order_delete(static_cast<sim::tops::book::OrderId>(w.order_id.get().value())) : sim::tops::book::OrderDeleteReport{};
                const auto tops_booked_3 = static_cast<char>(w.arrival.get().value()) == 'N' && static_cast<char>(w.display.get().value()) == 'N' ? tops_book.order_delete(static_cast<sim::tops::book::OrderId>(w.order_id.get().value())) : sim::tops::book::OrderDeleteReport{};
                // order_replaced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && static_cast<char>(w.arrival.get().value()) != 'Y' && tops_booked_1.reported) {
                    auto tops_quote_replaced = sim::to_tops_quote_replaced(w, tops_booked_1);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced.fields.symbol), sizeof tops_quote_replaced.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced.fields.symbol), sizeof tops_quote_replaced.fields.symbol), tops_quote_replaced);
                }
                if (static_cast<char>(w.display.get().value()) == 'N' && static_cast<char>(w.arrival.get().value()) != 'Y' && tops_booked_3.reported) {
                    auto tops_quote_replaced_hidden = sim::to_tops_quote_replaced_hidden(w, tops_booked_3);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced_hidden.fields.symbol), sizeof tops_quote_replaced_hidden.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced_hidden.fields.symbol), sizeof tops_quote_replaced_hidden.fields.symbol), tops_quote_replaced_hidden);
                }
                if (static_cast<char>(w.arrival.get().value()) == 'Y' && tops_booked_2.reported) {
                    auto tops_quote_replaced_traded = sim::to_tops_quote_replaced_traded(w, tops_booked_2);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_replaced_traded.fields.symbol), sizeof tops_quote_replaced_traded.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_replaced_traded.fields.symbol), sizeof tops_quote_replaced_traded.fields.symbol), tops_quote_replaced_traded);
                }
                if (w.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [&](const sim::ipc_ns::order_reduced_message& y) {
                // Tops keeps a book of the venue's own messages (Iex.IexEquities.Equities.Ipc.MarketByPrice): it takes the message first.
                tops_book.order_execute(static_cast<sim::tops::book::OrderId>(y.order_id.get().value()), static_cast<sim::tops::book::Quantity>(y.quantity.get().value()));
                const auto tops_booked_2 = tops_book.top(sim::tops::book::Key::of(y.symbol.get().value()));
                // order_reduced_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (tops_booked_2.reported) {
                    auto tops_quote_reduced = sim::to_tops_quote_reduced(y, tops_booked_2);
                    tops_hold(std::string("0") + std::string(reinterpret_cast<const char*>(&tops_quote_reduced.fields.symbol), sizeof tops_quote_reduced.fields.symbol), std::string(reinterpret_cast<const char*>(&tops_quote_reduced.fields.symbol), sizeof tops_quote_reduced.fields.symbol), tops_quote_reduced);
                }
                if (y.ends_event.get().value() != 0) { tops_event_ended(); }   // the engine's event ends: what Tops holds of it goes out
                tops.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::trade_broken_message& x) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // trade_broken_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(x.auction.get().value()) == 'N') {
                    auto tops_trade_break = sim::to_tops_trade_break(x, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_trade_break), sizeof tops_trade_break);
                }
                if (static_cast<char>(x.auction.get().value()) != 'N') {
                    auto tops_cross_trade_break = sim::to_tops_cross_trade_break(x, tops_listed);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_cross_trade_break), sizeof tops_cross_trade_break);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::price_test_message& r) {
                tops_event_ended();   // a message outside any event of the engine: what Tops holds goes out first
                // price_test_message -> the feeds its transforms declare (IexEquities.Ipc.Transforms.xml).
                if (static_cast<char>(r.price_test_reason.get().value()) == 'T') {
                    auto tops_short_sale_price_test_triggered = sim::to_tops_short_sale_price_test_triggered(r);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_triggered), sizeof tops_short_sale_price_test_triggered);
                }
                if (static_cast<char>(r.price_test_reason.get().value()) == 'C') {
                    auto tops_short_sale_price_test_continued = sim::to_tops_short_sale_price_test_continued(r);
                    tops.publish_message(reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                    sim::write_blocking(to_topssnap, reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                    sim::write_blocking(to_topsgapfill, reinterpret_cast<const char*>(&tops_short_sale_price_test_continued), sizeof tops_short_sale_price_test_continued);
                }
                tops.flush();
            },
            [&](const sim::ipc_ns::instrument_message& l) { tops_listed.on_instrument(l); },
            [](const sim::ipc_ns::exchange_state_start_message&) {},
            [](const sim::ipc_ns::exchange_state_restriction_message&) {},
            [](const sim::ipc_ns::exchange_state_end_message&) {});

        std::printf("iex-tops: publishing line A to %s:%u\n", cfg.tops_feed_a.host.c_str(), (unsigned)cfg.tops_feed_a.port);
        std::printf("iex-tops: publishing line B to %s:%u\n", cfg.tops_feed_b.host.c_str(), (unsigned)cfg.tops_feed_b.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-tops");
        auto finished = [&] {
            return to_tops.finished(true)
                && to_topssnap.flushed()
                && to_topsgapfill.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_tops.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) tops_rec.mark(*asked); tops_events.on_message(message); ++handled; }) || worked;
            to_topssnap.deliver();
            to_topsgapfill.deliver();
            tops.idle();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_tops.gaps() > 0) std::printf("iex-tops: %llu gap(s) on engine -> tops — messages were lost\n", (unsigned long long)to_tops.gaps());
        std::printf("iex-tops: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(tops.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
