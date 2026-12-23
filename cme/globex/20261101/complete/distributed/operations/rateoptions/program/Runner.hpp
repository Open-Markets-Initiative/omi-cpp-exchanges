#pragma once

// Generated Cme Globex Complete RateOptions feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/rateoptions/PacketPublisher.hpp"
#include "protocols/marketdata/rateoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/rateoptions/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_rateoptions("board50 -> rateoptions", sim::IpcSocket::End::Reads, cfg.to_rateoptions_link.host, cfg.to_rateoptions_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog rateoptions_rec("recordings/marketdata/RateOptions.dat");
        net::UdpMulticastPublisher rateoptions_mc(cfg.rateoptions_feed.host, cfg.rateoptions_feed.port);
        sim::rateoptions::PacketPublisher rateoptions("", [&](const char* s, std::size_t n) { rateoptions_rec(s, n); rateoptions_mc(s, n); });
        sim::rateoptions::Mdp3Feed<decltype(rateoptions)> rateoptions_book(rateoptions);
        const auto rateoptions_publishes = [](std::int64_t security) { return security == 543860; };
        const auto rateoptions_announces = [](std::string_view group) { return group == "JE"; };
        sim::MarketDataLog rateoptions_looped_rec("recordings/marketdata/RateOptionsDefinitions.dat");
        net::UdpMulticastPublisher rateoptions_looped_mc(cfg.rateoptions_definitions.host, cfg.rateoptions_definitions.port);
        sim::rateoptions::PacketPublisher rateoptions_looped("", [&](const char* s, std::size_t n) { rateoptions_looped_rec(s, n); rateoptions_looped_mc(s, n); });
        sim::rateoptions::Mdp3Definitions<decltype(rateoptions_looped)> rateoptions_definitions(rateoptions_looped);
        rateoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto rateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rateoptions_looped.last_packet() / 500);
        sim::rateoptions::Mdp3Definitions<decltype(rateoptions)> rateoptions_startup(rateoptions);
        rateoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog rateoptions_recovery_rec("recordings/marketdata/RateOptionsRecovery.dat");
        net::UdpMulticastPublisher rateoptions_recovery_mc(cfg.rateoptions_recovery.host, cfg.rateoptions_recovery.port);
        sim::rateoptions::PacketPublisher rateoptions_recovery("", [&](const char* s, std::size_t n) { rateoptions_recovery_rec(s, n); rateoptions_recovery_mc(s, n); });
        auto rateoptions_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer rateoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                rateoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (rateoptions_publishes(o.security_id.get().value()))
                    rateoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { rateoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { rateoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                rateoptions_book.announced(s, s.timestamp.get().value(), rateoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-rateoptions: publishing to %s:%u\n", cfg.rateoptions_feed.host.c_str(), (unsigned)cfg.rateoptions_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-rateoptions");
        auto finished = [&] {
            return to_rateoptions.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_rateoptions.read([&](std::string_view message) { rateoptions_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= rateoptions_definitions_due) {
                rateoptions_definitions.replay();
                rateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rateoptions_looped.last_packet() / 500);
            }
            if (std::chrono::steady_clock::now() >= rateoptions_recovery_due) {
                rateoptions_book.recover(rateoptions_recovery);
                rateoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rateoptions_recovery.last_packet() / 55);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_rateoptions.gaps() > 0) std::printf("cme-rateoptions: %llu gap(s) on board50 -> rateoptions — messages were lost\n", (unsigned long long)to_rateoptions.gaps());
        std::printf("cme-rateoptions: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(rateoptions.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
