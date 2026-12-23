#pragma once

// Generated Cme Globex Complete CbotInterestRateFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/cbotinterestratefutures/PacketPublisher.hpp"
#include "protocols/marketdata/cbotinterestratefutures/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotinterestratefutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_cbotinterestratefutures("board84 -> cbotinterestratefutures", sim::IpcSocket::End::Reads, cfg.to_cbotinterestratefutures_link.host, cfg.to_cbotinterestratefutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog cbotinterestratefutures_rec("recordings/marketdata/CbotInterestRateFutures.dat");
        net::UdpMulticastPublisher cbotinterestratefutures_mc(cfg.cbotinterestratefutures_feed.host, cfg.cbotinterestratefutures_feed.port);
        sim::cbotinterestratefutures::PacketPublisher cbotinterestratefutures("", [&](const char* s, std::size_t n) { cbotinterestratefutures_rec(s, n); cbotinterestratefutures_mc(s, n); });
        sim::cbotinterestratefutures::Mdp3Feed<decltype(cbotinterestratefutures)> cbotinterestratefutures_book(cbotinterestratefutures);
        const auto cbotinterestratefutures_publishes = [](std::int64_t security) { return security == 42003813 || security == 42413280; };
        const auto cbotinterestratefutures_announces = [](std::string_view group) { return group == "MR" || group == "ZT"; };
        sim::MarketDataLog cbotinterestratefutures_looped_rec("recordings/marketdata/CbotInterestRateFuturesDefinitions.dat");
        net::UdpMulticastPublisher cbotinterestratefutures_looped_mc(cfg.cbotinterestratefutures_definitions.host, cfg.cbotinterestratefutures_definitions.port);
        sim::cbotinterestratefutures::PacketPublisher cbotinterestratefutures_looped("", [&](const char* s, std::size_t n) { cbotinterestratefutures_looped_rec(s, n); cbotinterestratefutures_looped_mc(s, n); });
        sim::cbotinterestratefutures::Mdp3Definitions<decltype(cbotinterestratefutures_looped)> cbotinterestratefutures_definitions(cbotinterestratefutures_looped);
        cbotinterestratefutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotinterestratefutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefutures_looped.last_packet() / 50);
        sim::cbotinterestratefutures::Mdp3Definitions<decltype(cbotinterestratefutures)> cbotinterestratefutures_startup(cbotinterestratefutures);
        cbotinterestratefutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotinterestratefutures_recovery_rec("recordings/marketdata/CbotInterestRateFuturesRecovery.dat");
        net::UdpMulticastPublisher cbotinterestratefutures_recovery_mc(cfg.cbotinterestratefutures_recovery.host, cfg.cbotinterestratefutures_recovery.port);
        sim::cbotinterestratefutures::PacketPublisher cbotinterestratefutures_recovery("", [&](const char* s, std::size_t n) { cbotinterestratefutures_recovery_rec(s, n); cbotinterestratefutures_recovery_mc(s, n); });
        auto cbotinterestratefutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer cbotinterestratefutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotinterestratefutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotinterestratefutures_publishes(o.security_id.get().value()))
                    cbotinterestratefutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotinterestratefutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotinterestratefutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotinterestratefutures_book.announced(s, s.timestamp.get().value(), cbotinterestratefutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-cbotinterestratefutures: publishing to %s:%u\n", cfg.cbotinterestratefutures_feed.host.c_str(), (unsigned)cfg.cbotinterestratefutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-cbotinterestratefutures");
        auto finished = [&] {
            return to_cbotinterestratefutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_cbotinterestratefutures.read([&](std::string_view message) { cbotinterestratefutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= cbotinterestratefutures_definitions_due) {
                cbotinterestratefutures_definitions.replay();
                cbotinterestratefutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefutures_looped.last_packet() / 50);
            }
            if (std::chrono::steady_clock::now() >= cbotinterestratefutures_recovery_due) {
                cbotinterestratefutures_book.recover(cbotinterestratefutures_recovery);
                cbotinterestratefutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefutures_recovery.last_packet() / 165);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_cbotinterestratefutures.gaps() > 0) std::printf("cme-cbotinterestratefutures: %llu gap(s) on board84 -> cbotinterestratefutures — messages were lost\n", (unsigned long long)to_cbotinterestratefutures.gaps());
        std::printf("cme-cbotinterestratefutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(cbotinterestratefutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
