#pragma once

// Generated Cme Globex Complete EquityFutures318 feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/equityfutures318/PacketPublisher.hpp"
#include "protocols/marketdata/equityfutures318/Mdp3Feed.hpp"
#include "protocols/marketdata/equityfutures318/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_equityfutures318("board68 -> equityfutures318", sim::IpcSocket::End::Reads, cfg.to_equityfutures318_link.host, cfg.to_equityfutures318_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog equityfutures318_rec("recordings/marketdata/EquityFutures318.dat");
        net::UdpMulticastPublisher equityfutures318_mc(cfg.equityfutures318_feed.host, cfg.equityfutures318_feed.port);
        sim::equityfutures318::PacketPublisher equityfutures318("", [&](const char* s, std::size_t n) { equityfutures318_rec(s, n); equityfutures318_mc(s, n); });
        sim::equityfutures318::Mdp3Feed<decltype(equityfutures318)> equityfutures318_book(equityfutures318);
        const auto equityfutures318_publishes = [](std::int64_t security) { return security == 7525 || security == 261401; };
        const auto equityfutures318_announces = [](std::string_view group) { return group == "0B" || group == "NQ"; };
        sim::MarketDataLog equityfutures318_looped_rec("recordings/marketdata/EquityFutures318Definitions.dat");
        net::UdpMulticastPublisher equityfutures318_looped_mc(cfg.equityfutures318_definitions.host, cfg.equityfutures318_definitions.port);
        sim::equityfutures318::PacketPublisher equityfutures318_looped("", [&](const char* s, std::size_t n) { equityfutures318_looped_rec(s, n); equityfutures318_looped_mc(s, n); });
        sim::equityfutures318::Mdp3Definitions<decltype(equityfutures318_looped)> equityfutures318_definitions(equityfutures318_looped);
        equityfutures318_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityfutures318_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityfutures318_looped.last_packet() / 25);
        sim::equityfutures318::Mdp3Definitions<decltype(equityfutures318)> equityfutures318_startup(equityfutures318);
        equityfutures318_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityfutures318_recovery_rec("recordings/marketdata/EquityFutures318Recovery.dat");
        net::UdpMulticastPublisher equityfutures318_recovery_mc(cfg.equityfutures318_recovery.host, cfg.equityfutures318_recovery.port);
        sim::equityfutures318::PacketPublisher equityfutures318_recovery("", [&](const char* s, std::size_t n) { equityfutures318_recovery_rec(s, n); equityfutures318_recovery_mc(s, n); });
        auto equityfutures318_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer equityfutures318_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityfutures318_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityfutures318_publishes(o.security_id.get().value()))
                    equityfutures318_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityfutures318_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityfutures318_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityfutures318_book.announced(s, s.timestamp.get().value(), equityfutures318_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-equityfutures318: publishing to %s:%u\n", cfg.equityfutures318_feed.host.c_str(), (unsigned)cfg.equityfutures318_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-equityfutures318");
        auto finished = [&] {
            return to_equityfutures318.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_equityfutures318.read([&](std::string_view message) { equityfutures318_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= equityfutures318_definitions_due) {
                equityfutures318_definitions.replay();
                equityfutures318_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityfutures318_looped.last_packet() / 25);
            }
            if (std::chrono::steady_clock::now() >= equityfutures318_recovery_due) {
                equityfutures318_book.recover(equityfutures318_recovery);
                equityfutures318_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityfutures318_recovery.last_packet() / 85);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_equityfutures318.gaps() > 0) std::printf("cme-equityfutures318: %llu gap(s) on board68 -> equityfutures318 — messages were lost\n", (unsigned long long)to_equityfutures318.gaps());
        std::printf("cme-equityfutures318: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(equityfutures318.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
