#pragma once

// Generated Cme Globex Complete NymexCrudeAndCrudeRefinedFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/nymexcrudeandcruderefinedfutures/PacketPublisher.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/nymexcrudeandcruderefinedfutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_nymexcrudeandcruderefinedfutures("board80 -> nymexcrudeandcruderefinedfutures", sim::IpcSocket::End::Reads, cfg.to_nymexcrudeandcruderefinedfutures_link.host, cfg.to_nymexcrudeandcruderefinedfutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog nymexcrudeandcruderefinedfutures_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedFutures.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedfutures_mc(cfg.nymexcrudeandcruderefinedfutures_feed.host, cfg.nymexcrudeandcruderefinedfutures_feed.port);
        sim::nymexcrudeandcruderefinedfutures::PacketPublisher nymexcrudeandcruderefinedfutures("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedfutures_rec(s, n); nymexcrudeandcruderefinedfutures_mc(s, n); });
        sim::nymexcrudeandcruderefinedfutures::Mdp3Feed<decltype(nymexcrudeandcruderefinedfutures)> nymexcrudeandcruderefinedfutures_book(nymexcrudeandcruderefinedfutures);
        const auto nymexcrudeandcruderefinedfutures_publishes = [](std::int64_t security) { return security == 447685 || security == 641009; };
        const auto nymexcrudeandcruderefinedfutures_announces = [](std::string_view group) { return group == "CL" || group == "PT"; };
        sim::MarketDataLog nymexcrudeandcruderefinedfutures_looped_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedFuturesDefinitions.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedfutures_looped_mc(cfg.nymexcrudeandcruderefinedfutures_definitions.host, cfg.nymexcrudeandcruderefinedfutures_definitions.port);
        sim::nymexcrudeandcruderefinedfutures::PacketPublisher nymexcrudeandcruderefinedfutures_looped("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedfutures_looped_rec(s, n); nymexcrudeandcruderefinedfutures_looped_mc(s, n); });
        sim::nymexcrudeandcruderefinedfutures::Mdp3Definitions<decltype(nymexcrudeandcruderefinedfutures_looped)> nymexcrudeandcruderefinedfutures_definitions(nymexcrudeandcruderefinedfutures_looped);
        nymexcrudeandcruderefinedfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto nymexcrudeandcruderefinedfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedfutures_looped.last_packet() / 800);
        sim::nymexcrudeandcruderefinedfutures::Mdp3Definitions<decltype(nymexcrudeandcruderefinedfutures)> nymexcrudeandcruderefinedfutures_startup(nymexcrudeandcruderefinedfutures);
        nymexcrudeandcruderefinedfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog nymexcrudeandcruderefinedfutures_recovery_rec("recordings/marketdata/NymexCrudeAndCrudeRefinedFuturesRecovery.dat");
        net::UdpMulticastPublisher nymexcrudeandcruderefinedfutures_recovery_mc(cfg.nymexcrudeandcruderefinedfutures_recovery.host, cfg.nymexcrudeandcruderefinedfutures_recovery.port);
        sim::nymexcrudeandcruderefinedfutures::PacketPublisher nymexcrudeandcruderefinedfutures_recovery("", [&](const char* s, std::size_t n) { nymexcrudeandcruderefinedfutures_recovery_rec(s, n); nymexcrudeandcruderefinedfutures_recovery_mc(s, n); });
        auto nymexcrudeandcruderefinedfutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer nymexcrudeandcruderefinedfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                nymexcrudeandcruderefinedfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (nymexcrudeandcruderefinedfutures_publishes(o.security_id.get().value()))
                    nymexcrudeandcruderefinedfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { nymexcrudeandcruderefinedfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { nymexcrudeandcruderefinedfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                nymexcrudeandcruderefinedfutures_book.announced(s, s.timestamp.get().value(), nymexcrudeandcruderefinedfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-nymexcrudeandcruderefinedfutures: publishing to %s:%u\n", cfg.nymexcrudeandcruderefinedfutures_feed.host.c_str(), (unsigned)cfg.nymexcrudeandcruderefinedfutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-nymexcrudeandcruderefinedfutures");
        auto finished = [&] {
            return to_nymexcrudeandcruderefinedfutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_nymexcrudeandcruderefinedfutures.read([&](std::string_view message) { nymexcrudeandcruderefinedfutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedfutures_definitions_due) {
                nymexcrudeandcruderefinedfutures_definitions.replay();
                nymexcrudeandcruderefinedfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedfutures_looped.last_packet() / 800);
            }
            if (std::chrono::steady_clock::now() >= nymexcrudeandcruderefinedfutures_recovery_due) {
                nymexcrudeandcruderefinedfutures_book.recover(nymexcrudeandcruderefinedfutures_recovery);
                nymexcrudeandcruderefinedfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexcrudeandcruderefinedfutures_recovery.last_packet() / 520);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_nymexcrudeandcruderefinedfutures.gaps() > 0) std::printf("cme-nymexcrudeandcruderefinedfutures: %llu gap(s) on board80 -> nymexcrudeandcruderefinedfutures — messages were lost\n", (unsigned long long)to_nymexcrudeandcruderefinedfutures.gaps());
        std::printf("cme-nymexcrudeandcruderefinedfutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(nymexcrudeandcruderefinedfutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
