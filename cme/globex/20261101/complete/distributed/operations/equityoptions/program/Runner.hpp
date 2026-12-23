#pragma once

// Generated Cme Globex Complete EquityOptions feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/equityoptions/PacketPublisher.hpp"
#include "protocols/marketdata/equityoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/equityoptions/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_equityoptions("board54 -> equityoptions", sim::IpcSocket::End::Reads, cfg.to_equityoptions_link.host, cfg.to_equityoptions_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog equityoptions_rec("recordings/marketdata/EquityOptions.dat");
        net::UdpMulticastPublisher equityoptions_mc(cfg.equityoptions_feed.host, cfg.equityoptions_feed.port);
        sim::equityoptions::PacketPublisher equityoptions("", [&](const char* s, std::size_t n) { equityoptions_rec(s, n); equityoptions_mc(s, n); });
        sim::equityoptions::Mdp3Feed<decltype(equityoptions)> equityoptions_book(equityoptions);
        const auto equityoptions_publishes = [](std::int64_t security) { return security == 42301262; };
        const auto equityoptions_announces = [](std::string_view group) { return group == "EW"; };
        sim::MarketDataLog equityoptions_looped_rec("recordings/marketdata/EquityOptionsDefinitions.dat");
        net::UdpMulticastPublisher equityoptions_looped_mc(cfg.equityoptions_definitions.host, cfg.equityoptions_definitions.port);
        sim::equityoptions::PacketPublisher equityoptions_looped("", [&](const char* s, std::size_t n) { equityoptions_looped_rec(s, n); equityoptions_looped_mc(s, n); });
        sim::equityoptions::Mdp3Definitions<decltype(equityoptions_looped)> equityoptions_definitions(equityoptions_looped);
        equityoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto equityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions_looped.last_packet() / 500);
        sim::equityoptions::Mdp3Definitions<decltype(equityoptions)> equityoptions_startup(equityoptions);
        equityoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog equityoptions_recovery_rec("recordings/marketdata/EquityOptionsRecovery.dat");
        net::UdpMulticastPublisher equityoptions_recovery_mc(cfg.equityoptions_recovery.host, cfg.equityoptions_recovery.port);
        sim::equityoptions::PacketPublisher equityoptions_recovery("", [&](const char* s, std::size_t n) { equityoptions_recovery_rec(s, n); equityoptions_recovery_mc(s, n); });
        auto equityoptions_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer equityoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                equityoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (equityoptions_publishes(o.security_id.get().value()))
                    equityoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { equityoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { equityoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                equityoptions_book.announced(s, s.timestamp.get().value(), equityoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-equityoptions: publishing to %s:%u\n", cfg.equityoptions_feed.host.c_str(), (unsigned)cfg.equityoptions_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-equityoptions");
        auto finished = [&] {
            return to_equityoptions.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_equityoptions.read([&](std::string_view message) { equityoptions_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= equityoptions_definitions_due) {
                equityoptions_definitions.replay();
                equityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions_looped.last_packet() / 500);
            }
            if (std::chrono::steady_clock::now() >= equityoptions_recovery_due) {
                equityoptions_book.recover(equityoptions_recovery);
                equityoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * equityoptions_recovery.last_packet() / 260);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_equityoptions.gaps() > 0) std::printf("cme-equityoptions: %llu gap(s) on board54 -> equityoptions — messages were lost\n", (unsigned long long)to_equityoptions.gaps());
        std::printf("cme-equityoptions: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(equityoptions.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
