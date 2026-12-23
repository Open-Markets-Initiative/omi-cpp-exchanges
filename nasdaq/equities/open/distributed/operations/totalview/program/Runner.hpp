#pragma once

// Generated Nasdaq Stock Market Open TotalView feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/totalview/PacketPublisher.hpp"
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
        sim::IpcSocket to_totalview("engine -> totalview", sim::IpcSocket::End::Reads, cfg.to_totalview_link.host, cfg.to_totalview_link.port);
        sim::MessageSocket to_glimpse("totalview -> glimpse", sim::MessageSocket::End::Writes, cfg.to_glimpse_link.host, cfg.to_glimpse_link.port);
        sim::MessageSocket to_totalviewtcp("totalview -> totalviewtcp", sim::MessageSocket::End::Writes, cfg.to_totalviewtcp_link.host, cfg.to_totalviewtcp_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog totalview_rec("recordings/marketdata/TotalView.dat");
        net::UdpMulticastPublisher totalview_mc(cfg.totalview_feed.host, cfg.totalview_feed.port);
        sim::totalview::PacketPublisher totalview("NSMTV00001", [&](const char* s, std::size_t n) { totalview_rec(s, n); totalview_mc(s, n); });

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

        std::printf("nasdaq-totalview: publishing to %s:%u\n", cfg.totalview_feed.host.c_str(), (unsigned)cfg.totalview_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-totalview");
        auto finished = [&] {
            return to_totalview.finished(true)
                && to_glimpse.flushed()
                && to_totalviewtcp.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_totalview.read([&](std::string_view message) { if (const auto asked = sim::book_end_of(message)) totalview_rec.mark(*asked); totalview_events.on_message(message); ++handled; }) || worked;
            to_glimpse.deliver();
            to_totalviewtcp.deliver();
            totalview.idle();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_totalview.gaps() > 0) std::printf("nasdaq-totalview: %llu gap(s) on engine -> totalview — messages were lost\n", (unsigned long long)to_totalview.gaps());
        std::printf("nasdaq-totalview: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(totalview.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
