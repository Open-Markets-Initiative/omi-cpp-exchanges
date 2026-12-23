#pragma once

// Generated Cme Globex Complete NymexNatGasAndOtherNonCrudeEnergyFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/nymexnatgasandothernoncrudeenergyfutures/PacketPublisher.hpp"
#include "protocols/marketdata/nymexnatgasandothernoncrudeenergyfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/nymexnatgasandothernoncrudeenergyfutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_nymexnatgasandothernoncrudeenergyfutures("board78 -> nymexnatgasandothernoncrudeenergyfutures", sim::IpcSocket::End::Reads, cfg.to_nymexnatgasandothernoncrudeenergyfutures_link.host, cfg.to_nymexnatgasandothernoncrudeenergyfutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog nymexnatgasandothernoncrudeenergyfutures_rec("recordings/marketdata/NymexNatGasAndOtherNonCrudeEnergyFutures.dat");
        net::UdpMulticastPublisher nymexnatgasandothernoncrudeenergyfutures_mc(cfg.nymexnatgasandothernoncrudeenergyfutures_feed.host, cfg.nymexnatgasandothernoncrudeenergyfutures_feed.port);
        sim::nymexnatgasandothernoncrudeenergyfutures::PacketPublisher nymexnatgasandothernoncrudeenergyfutures("", [&](const char* s, std::size_t n) { nymexnatgasandothernoncrudeenergyfutures_rec(s, n); nymexnatgasandothernoncrudeenergyfutures_mc(s, n); });
        sim::nymexnatgasandothernoncrudeenergyfutures::Mdp3Feed<decltype(nymexnatgasandothernoncrudeenergyfutures)> nymexnatgasandothernoncrudeenergyfutures_book(nymexnatgasandothernoncrudeenergyfutures);
        const auto nymexnatgasandothernoncrudeenergyfutures_publishes = [](std::int64_t security) { return security == 42141409 || security == 16141; };
        const auto nymexnatgasandothernoncrudeenergyfutures_announces = [](std::string_view group) { return group == "PW" || group == "NG"; };
        sim::MarketDataLog nymexnatgasandothernoncrudeenergyfutures_looped_rec("recordings/marketdata/NymexNatGasAndOtherNonCrudeEnergyFuturesDefinitions.dat");
        net::UdpMulticastPublisher nymexnatgasandothernoncrudeenergyfutures_looped_mc(cfg.nymexnatgasandothernoncrudeenergyfutures_definitions.host, cfg.nymexnatgasandothernoncrudeenergyfutures_definitions.port);
        sim::nymexnatgasandothernoncrudeenergyfutures::PacketPublisher nymexnatgasandothernoncrudeenergyfutures_looped("", [&](const char* s, std::size_t n) { nymexnatgasandothernoncrudeenergyfutures_looped_rec(s, n); nymexnatgasandothernoncrudeenergyfutures_looped_mc(s, n); });
        sim::nymexnatgasandothernoncrudeenergyfutures::Mdp3Definitions<decltype(nymexnatgasandothernoncrudeenergyfutures_looped)> nymexnatgasandothernoncrudeenergyfutures_definitions(nymexnatgasandothernoncrudeenergyfutures_looped);
        nymexnatgasandothernoncrudeenergyfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto nymexnatgasandothernoncrudeenergyfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexnatgasandothernoncrudeenergyfutures_looped.last_packet() / 100);
        sim::nymexnatgasandothernoncrudeenergyfutures::Mdp3Definitions<decltype(nymexnatgasandothernoncrudeenergyfutures)> nymexnatgasandothernoncrudeenergyfutures_startup(nymexnatgasandothernoncrudeenergyfutures);
        nymexnatgasandothernoncrudeenergyfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog nymexnatgasandothernoncrudeenergyfutures_recovery_rec("recordings/marketdata/NymexNatGasAndOtherNonCrudeEnergyFuturesRecovery.dat");
        net::UdpMulticastPublisher nymexnatgasandothernoncrudeenergyfutures_recovery_mc(cfg.nymexnatgasandothernoncrudeenergyfutures_recovery.host, cfg.nymexnatgasandothernoncrudeenergyfutures_recovery.port);
        sim::nymexnatgasandothernoncrudeenergyfutures::PacketPublisher nymexnatgasandothernoncrudeenergyfutures_recovery("", [&](const char* s, std::size_t n) { nymexnatgasandothernoncrudeenergyfutures_recovery_rec(s, n); nymexnatgasandothernoncrudeenergyfutures_recovery_mc(s, n); });
        auto nymexnatgasandothernoncrudeenergyfutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer nymexnatgasandothernoncrudeenergyfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                nymexnatgasandothernoncrudeenergyfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (nymexnatgasandothernoncrudeenergyfutures_publishes(o.security_id.get().value()))
                    nymexnatgasandothernoncrudeenergyfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { nymexnatgasandothernoncrudeenergyfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { nymexnatgasandothernoncrudeenergyfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                nymexnatgasandothernoncrudeenergyfutures_book.announced(s, s.timestamp.get().value(), nymexnatgasandothernoncrudeenergyfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-nymexnatgasandothernoncrudeenergyfutures: publishing to %s:%u\n", cfg.nymexnatgasandothernoncrudeenergyfutures_feed.host.c_str(), (unsigned)cfg.nymexnatgasandothernoncrudeenergyfutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-nymexnatgasandothernoncrudeenergyfutures");
        auto finished = [&] {
            return to_nymexnatgasandothernoncrudeenergyfutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_nymexnatgasandothernoncrudeenergyfutures.read([&](std::string_view message) { nymexnatgasandothernoncrudeenergyfutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= nymexnatgasandothernoncrudeenergyfutures_definitions_due) {
                nymexnatgasandothernoncrudeenergyfutures_definitions.replay();
                nymexnatgasandothernoncrudeenergyfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexnatgasandothernoncrudeenergyfutures_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= nymexnatgasandothernoncrudeenergyfutures_recovery_due) {
                nymexnatgasandothernoncrudeenergyfutures_book.recover(nymexnatgasandothernoncrudeenergyfutures_recovery);
                nymexnatgasandothernoncrudeenergyfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * nymexnatgasandothernoncrudeenergyfutures_recovery.last_packet() / 155);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_nymexnatgasandothernoncrudeenergyfutures.gaps() > 0) std::printf("cme-nymexnatgasandothernoncrudeenergyfutures: %llu gap(s) on board78 -> nymexnatgasandothernoncrudeenergyfutures — messages were lost\n", (unsigned long long)to_nymexnatgasandothernoncrudeenergyfutures.gaps());
        std::printf("cme-nymexnatgasandothernoncrudeenergyfutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(nymexnatgasandothernoncrudeenergyfutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
