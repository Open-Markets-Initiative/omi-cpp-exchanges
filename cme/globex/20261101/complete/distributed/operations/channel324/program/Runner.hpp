#pragma once

// Generated Cme Globex Complete Channel324 feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/channel324/PacketPublisher.hpp"
#include "protocols/marketdata/channel324/Mdp3Feed.hpp"
#include "protocols/marketdata/channel324/Mdp3Definitions.hpp"
#include "protocols/ipc/IpcBus.hpp"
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
        sim::IpcSocket to_channel324("board62 -> channel324", sim::IpcSocket::End::Reads, cfg.to_channel324_link.host, cfg.to_channel324_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog channel324_rec("recordings/marketdata/Channel324.dat");
        net::UdpMulticastPublisher channel324_mc(cfg.channel324_feed.host, cfg.channel324_feed.port);
        sim::channel324::PacketPublisher channel324("", [&](const char* s, std::size_t n) { channel324_rec(s, n); channel324_mc(s, n); });
        sim::channel324::Mdp3Feed<decltype(channel324)> channel324_book(channel324);
        const auto channel324_publishes = [](std::int64_t security) { return security == 42000874; };
        const auto channel324_announces = [](std::string_view group) { return group == "SCVX0"; };
        sim::MarketDataLog channel324_looped_rec("recordings/marketdata/Channel324Definitions.dat");
        net::UdpMulticastPublisher channel324_looped_mc(cfg.channel324_definitions.host, cfg.channel324_definitions.port);
        sim::channel324::PacketPublisher channel324_looped("", [&](const char* s, std::size_t n) { channel324_looped_rec(s, n); channel324_looped_mc(s, n); });
        sim::channel324::Mdp3Definitions<decltype(channel324_looped)> channel324_definitions(channel324_looped);
        channel324_definitions.replay();   // the loop a client joining late learns every instrument from
        auto channel324_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel324_looped.last_packet() / 100);
        sim::channel324::Mdp3Definitions<decltype(channel324)> channel324_startup(channel324);
        channel324_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog channel324_recovery_rec("recordings/marketdata/Channel324Recovery.dat");
        net::UdpMulticastPublisher channel324_recovery_mc(cfg.channel324_recovery.host, cfg.channel324_recovery.port);
        sim::channel324::PacketPublisher channel324_recovery("", [&](const char* s, std::size_t n) { channel324_recovery_rec(s, n); channel324_recovery_mc(s, n); });
        auto channel324_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer channel324_events(
            [&](const sim::ipc_ns::trade_message& t) {
                channel324_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (channel324_publishes(o.security_id.get().value()))
                    channel324_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { channel324_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { channel324_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                channel324_book.announced(s, s.timestamp.get().value(), channel324_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-channel324: publishing to %s:%u\n", cfg.channel324_feed.host.c_str(), (unsigned)cfg.channel324_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-channel324");
        auto finished = [&] {
            return to_channel324.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_channel324.read([&](std::string_view message) { channel324_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= channel324_definitions_due) {
                channel324_definitions.replay();
                channel324_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel324_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= channel324_recovery_due) {
                channel324_book.recover(channel324_recovery);
                channel324_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel324_recovery.last_packet() / 50);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_channel324.gaps() > 0) std::printf("cme-channel324: %llu gap(s) on board62 -> channel324 — messages were lost\n", (unsigned long long)to_channel324.gaps());
        std::printf("cme-channel324: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(channel324.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
