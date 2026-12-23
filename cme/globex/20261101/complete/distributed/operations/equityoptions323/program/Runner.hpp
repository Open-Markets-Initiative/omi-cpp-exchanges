#pragma once

// Generated Cme Globex Complete EquityOptions323 feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/equityoptions323/PacketPublisher.hpp"
#include "protocols/marketdata/equityoptions323/Mdp3Feed.hpp"
#include "protocols/marketdata/equityoptions323/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_equityoptions323("board54 -> equityoptions323", sim::IpcSocket::End::Reads, cfg.to_equityoptions323_link.host, cfg.to_equityoptions323_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog equityoptions323_rec("recordings/marketdata/EquityOptions323.dat");
        net::UdpMulticastPublisher equityoptions323_mc(cfg.equityoptions323_feed.host, cfg.equityoptions323_feed.port);
        sim::equityoptions323::PacketPublisher equityoptions323("", [&](const char* s, std::size_t n) { equityoptions323_rec(s, n); equityoptions323_mc(s, n); });
        sim::equityoptions323::Mdp3Feed<decltype(equityoptions323)> equityoptions323_book(equityoptions323);
        const auto equityoptions323_publishes = [](std::int64_t security) { return security == 42907120; };
        const auto equityoptions323_announces = [](std::string_view group) { return group == "EO"; };
        sim::MarketDataLog equityoptions323_looped_rec("recordings/marketdata/EquityOptions323Definitions.dat");
        net::UdpMulticastPublisher equityoptions323_looped_mc(cfg.equityoptions323_definitions.host, cfg.equityoptions323_definitions.port);
        sim::equityoptions323::PacketPublisher equityoptions323_looped("", [&](const char* s, std::size_t n) { equityoptions323_looped_rec(s, n); equityoptions323_looped_mc(s, n); });
        sim::equityoptions323::Mdp3Definitions<decltype(equityoptions323_looped)> equityoptions323_definitions(equityoptions323_looped);
        equityoptions323_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityoptions323_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions323_looped.last_packet() / 900);
        sim::equityoptions323::Mdp3Definitions<decltype(equityoptions323)> equityoptions323_startup(equityoptions323);
        equityoptions323_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityoptions323_recovery_rec("recordings/marketdata/EquityOptions323Recovery.dat");
        net::UdpMulticastPublisher equityoptions323_recovery_mc(cfg.equityoptions323_recovery.host, cfg.equityoptions323_recovery.port);
        sim::equityoptions323::PacketPublisher equityoptions323_recovery("", [&](const char* s, std::size_t n) { equityoptions323_recovery_rec(s, n); equityoptions323_recovery_mc(s, n); });
        auto equityoptions323_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer equityoptions323_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityoptions323_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityoptions323_publishes(o.security_id.get().value()))
                    equityoptions323_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityoptions323_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityoptions323_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityoptions323_book.announced(s, s.timestamp.get().value(), equityoptions323_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-equityoptions323: publishing to %s:%u\n", cfg.equityoptions323_feed.host.c_str(), (unsigned)cfg.equityoptions323_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-equityoptions323");
        auto finished = [&] {
            return to_equityoptions323.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_equityoptions323.read([&](std::string_view message) { equityoptions323_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= equityoptions323_definitions_due) {
                equityoptions323_definitions.replay();
                equityoptions323_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions323_looped.last_packet() / 900);
            }
            if (std::chrono::steady_clock::now() >= equityoptions323_recovery_due) {
                equityoptions323_book.recover(equityoptions323_recovery);
                equityoptions323_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions323_recovery.last_packet() / 300);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_equityoptions323.gaps() > 0) std::printf("cme-equityoptions323: %llu gap(s) on board54 -> equityoptions323 — messages were lost\n", (unsigned long long)to_equityoptions323.gaps());
        std::printf("cme-equityoptions323: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(equityoptions323.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
