#pragma once

// Generated Cme Globex Complete Channel352 feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/channel352/PacketPublisher.hpp"
#include "protocols/marketdata/channel352/Mdp3Feed.hpp"
#include "protocols/marketdata/channel352/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_channel352("board71 -> channel352", sim::IpcSocket::End::Reads, cfg.to_channel352_link.host, cfg.to_channel352_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog channel352_rec("recordings/marketdata/Channel352.dat");
        net::UdpMulticastPublisher channel352_mc(cfg.channel352_feed.host, cfg.channel352_feed.port);
        sim::channel352::PacketPublisher channel352("", [&](const char* s, std::size_t n) { channel352_rec(s, n); channel352_mc(s, n); });
        sim::channel352::Mdp3Feed<decltype(channel352)> channel352_book(channel352);
        const auto channel352_publishes = [](std::int64_t security) { return security == 42033481 || security == 42031480; };
        const auto channel352_announces = [](std::string_view group) { return group == "PF" || group == "HE"; };
        sim::MarketDataLog channel352_looped_rec("recordings/marketdata/Channel352Definitions.dat");
        net::UdpMulticastPublisher channel352_looped_mc(cfg.channel352_definitions.host, cfg.channel352_definitions.port);
        sim::channel352::PacketPublisher channel352_looped("", [&](const char* s, std::size_t n) { channel352_looped_rec(s, n); channel352_looped_mc(s, n); });
        sim::channel352::Mdp3Definitions<decltype(channel352_looped)> channel352_definitions(channel352_looped);
        channel352_definitions.replay();   // the loop a client joining late learns every instrument from
        auto channel352_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel352_looped.last_packet() / 100);
        sim::channel352::Mdp3Definitions<decltype(channel352)> channel352_startup(channel352);
        channel352_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog channel352_recovery_rec("recordings/marketdata/Channel352Recovery.dat");
        net::UdpMulticastPublisher channel352_recovery_mc(cfg.channel352_recovery.host, cfg.channel352_recovery.port);
        sim::channel352::PacketPublisher channel352_recovery("", [&](const char* s, std::size_t n) { channel352_recovery_rec(s, n); channel352_recovery_mc(s, n); });
        auto channel352_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer channel352_events(
            [&](const sim::ipc_ns::trade_message& t) {
                channel352_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (channel352_publishes(o.security_id.get().value()))
                    channel352_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { channel352_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { channel352_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                channel352_book.announced(s, s.timestamp.get().value(), channel352_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-channel352: publishing to %s:%u\n", cfg.channel352_feed.host.c_str(), (unsigned)cfg.channel352_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-channel352");
        auto finished = [&] {
            return to_channel352.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_channel352.read([&](std::string_view message) { channel352_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= channel352_definitions_due) {
                channel352_definitions.replay();
                channel352_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel352_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= channel352_recovery_due) {
                channel352_book.recover(channel352_recovery);
                channel352_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * channel352_recovery.last_packet() / 50);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_channel352.gaps() > 0) std::printf("cme-channel352: %llu gap(s) on board71 -> channel352 — messages were lost\n", (unsigned long long)to_channel352.gaps());
        std::printf("cme-channel352: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(channel352.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
