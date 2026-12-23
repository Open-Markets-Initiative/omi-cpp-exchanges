#pragma once

// Generated Investors Exchange Equities Open DeepPlus feed — one component, one process.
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

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog deepplus_rec("recordings/marketdata/DeepPlus.dat");
        net::UdpMulticastPublisher deepplus_mc(cfg.deepplus_feed.host, cfg.deepplus_feed.port);
        sim::deepplus::PacketPublisher deepplus("", [&](const char* s, std::size_t n) { deepplus_rec(s, n); deepplus_mc(s, n); });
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
                if (static_cast<char>(t.resting_display.get().value()) != 'N') {
                    auto deepplus_order_executed = sim::to_deepplus_order_executed(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_order_executed), sizeof deepplus_order_executed);
                }
                if (static_cast<char>(t.resting_display.get().value()) != 'Y') {
                    auto deepplus_trade = sim::to_deepplus_trade(t, deepplus_listed, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_trade), sizeof deepplus_trade);
                }
                if (t.replaced_order_id.get().value() != 0) {
                    auto deepplus_replaced_traded = sim::to_deepplus_replaced_traded(t, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_traded), sizeof deepplus_replaced_traded);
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
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::order_refused_message&) {},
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
                }
                if (static_cast<char>(w.display.get().value()) == 'Y' && w.quantity.get().value() != 0 && static_cast<char>(w.arrival.get().value()) != 'Y') {
                    auto deepplus_replaced_add = sim::to_deepplus_replaced_add(w, deepplus_numbers);
                    deepplus.publish_message(reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
                    sim::write_blocking(to_deepplussnap, reinterpret_cast<const char*>(&deepplus_replaced_add), sizeof deepplus_replaced_add);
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
                }
                deepplus.flush();
            },
            [](const sim::ipc_ns::cancel_refused_message&) {},
            [&](const sim::ipc_ns::instrument_message& l) { deepplus_listed.on_instrument(l); });

        std::printf("iex-deepplus: publishing to %s:%u\n", cfg.deepplus_feed.host.c_str(), (unsigned)cfg.deepplus_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deepplus");
        auto finished = [&] {
            return to_deepplus.finished(true)
                && to_deepplussnap.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deepplus.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) deepplus_rec.mark(*asked); deepplus_events.on_message(message); ++handled; }) || worked;
            to_deepplussnap.deliver();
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
