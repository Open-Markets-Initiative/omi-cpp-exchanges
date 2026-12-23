#pragma once

// Generated Cme Globex Complete NymexCrudeAndCrudeRefinedOptions feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/nymexcrudeandcruderefinedoptions/PacketPublisher.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedoptions/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_nymexcrudeandcruderefinedoptions("board56 -> nymexcrudeandcruderefinedoptions", sim::IpcSocket::End::Reads, cfg.to_nymexcrudeandcruderefinedoptions_link.host, cfg.to_nymexcrudeandcruderefinedoptions_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog nymexcrudeandcruderefinedoptions_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedOptions.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedoptions_mc(cfg.nymexcrudeandcruderefinedoptions_feed.host, cfg.nymexcrudeandcruderefinedoptions_feed.port);
        sim::nymexcrudeandcruderefinedoptions::PacketPublisher nymexcrudeandcruderefinedoptions("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedoptions_rec(s, n); nymexcrudeandcruderefinedoptions_mc(s, n); });
        sim::nymexcrudeandcruderefinedoptions::Mdp3Feed<decltype(nymexcrudeandcruderefinedoptions)> nymexcrudeandcruderefinedoptions_book(nymexcrudeandcruderefinedoptions);
        const auto nymexcrudeandcruderefinedoptions_publishes = [](std::int64_t security) { return security == 67529; };
        const auto nymexcrudeandcruderefinedoptions_announces = [](std::string_view group) { return group == "LO"; };
        sim::MarketDataLog nymexcrudeandcruderefinedoptions_looped_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedOptionsDefinitions.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedoptions_looped_mc(cfg.nymexcrudeandcruderefinedoptions_definitions.host, cfg.nymexcrudeandcruderefinedoptions_definitions.port);
        sim::nymexcrudeandcruderefinedoptions::PacketPublisher nymexcrudeandcruderefinedoptions_looped("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedoptions_looped_rec(s, n); nymexcrudeandcruderefinedoptions_looped_mc(s, n); });
        sim::nymexcrudeandcruderefinedoptions::Mdp3Definitions<decltype(nymexcrudeandcruderefinedoptions_looped)> nymexcrudeandcruderefinedoptions_definitions(nymexcrudeandcruderefinedoptions_looped);
        nymexcrudeandcruderefinedoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto nymexcrudeandcruderefinedoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedoptions_looped.last_packet() / 100);
        sim::nymexcrudeandcruderefinedoptions::Mdp3Definitions<decltype(nymexcrudeandcruderefinedoptions)> nymexcrudeandcruderefinedoptions_startup(nymexcrudeandcruderefinedoptions);
        nymexcrudeandcruderefinedoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog nymexcrudeandcruderefinedoptions_recovery_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedOptionsRecovery.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedoptions_recovery_mc(cfg.nymexcrudeandcruderefinedoptions_recovery.host, cfg.nymexcrudeandcruderefinedoptions_recovery.port);
        sim::nymexcrudeandcruderefinedoptions::PacketPublisher nymexcrudeandcruderefinedoptions_recovery("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedoptions_recovery_rec(s, n); nymexcrudeandcruderefinedoptions_recovery_mc(s, n); });
        auto nymexcrudeandcruderefinedoptions_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer nymexcrudeandcruderefinedoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                nymexcrudeandcruderefinedoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (nymexcrudeandcruderefinedoptions_publishes(o.security_id.get().value()))
                    nymexcrudeandcruderefinedoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { nymexcrudeandcruderefinedoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { nymexcrudeandcruderefinedoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                nymexcrudeandcruderefinedoptions_book.announced(s, s.timestamp.get().value(), nymexcrudeandcruderefinedoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-nymexcrudeandcruderefinedoptions: publishing to %s:%u\n", cfg.nymexcrudeandcruderefinedoptions_feed.host.c_str(), (unsigned)cfg.nymexcrudeandcruderefinedoptions_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-nymexcrudeandcruderefinedoptions");
        auto finished = [&] {
            return to_nymexcrudeandcruderefinedoptions.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_nymexcrudeandcruderefinedoptions.read([&](std::string_view message) { nymexcrudeandcruderefinedoptions_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedoptions_definitions_due) {
                nymexcrudeandcruderefinedoptions_definitions.replay();
                nymexcrudeandcruderefinedoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedoptions_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedoptions_recovery_due) {
                nymexcrudeandcruderefinedoptions_book.recover(nymexcrudeandcruderefinedoptions_recovery);
                nymexcrudeandcruderefinedoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedoptions_recovery.last_packet() / 235);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_nymexcrudeandcruderefinedoptions.gaps() > 0) std::printf("cme-nymexcrudeandcruderefinedoptions: %llu gap(s) on board56 -> nymexcrudeandcruderefinedoptions — messages were lost\n", (unsigned long long)to_nymexcrudeandcruderefinedoptions.gaps());
        std::printf("cme-nymexcrudeandcruderefinedoptions: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(nymexcrudeandcruderefinedoptions.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
