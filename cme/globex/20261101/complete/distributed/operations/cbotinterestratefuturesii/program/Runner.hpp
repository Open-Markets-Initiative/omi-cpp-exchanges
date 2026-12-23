#pragma once

// Generated Cme Globex Complete CbotInterestRateFuturesIi feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/cbotinterestratefuturesii/PacketPublisher.hpp"
#include "protocols/marketdata/cbotinterestratefuturesii/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotinterestratefuturesii/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_cbotinterestratefuturesii("board82 -> cbotinterestratefuturesii", sim::IpcSocket::End::Reads, cfg.to_cbotinterestratefuturesii_link.host, cfg.to_cbotinterestratefuturesii_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog cbotinterestratefuturesii_rec("recordings/marketdata/CbotInterestRateFuturesIi.dat");
        net::UdpMulticastPublisher cbotinterestratefuturesii_mc(cfg.cbotinterestratefuturesii_feed.host, cfg.cbotinterestratefuturesii_feed.port);
        sim::cbotinterestratefuturesii::PacketPublisher cbotinterestratefuturesii("", [&](const char* s, std::size_t n) { cbotinterestratefuturesii_rec(s, n); cbotinterestratefuturesii_mc(s, n); });
        sim::cbotinterestratefuturesii::Mdp3Feed<decltype(cbotinterestratefuturesii)> cbotinterestratefuturesii_book(cbotinterestratefuturesii);
        const auto cbotinterestratefuturesii_publishes = [](std::int64_t security) { return security == 141642; };
        const auto cbotinterestratefuturesii_announces = [](std::string_view group) { return group == "ZQ"; };
        sim::MarketDataLog cbotinterestratefuturesii_looped_rec("recordings/marketdata/CbotInterestRateFuturesIiDefinitions.dat");
        net::UdpMulticastPublisher cbotinterestratefuturesii_looped_mc(cfg.cbotinterestratefuturesii_definitions.host, cfg.cbotinterestratefuturesii_definitions.port);
        sim::cbotinterestratefuturesii::PacketPublisher cbotinterestratefuturesii_looped("", [&](const char* s, std::size_t n) { cbotinterestratefuturesii_looped_rec(s, n); cbotinterestratefuturesii_looped_mc(s, n); });
        sim::cbotinterestratefuturesii::Mdp3Definitions<decltype(cbotinterestratefuturesii_looped)> cbotinterestratefuturesii_definitions(cbotinterestratefuturesii_looped);
        cbotinterestratefuturesii_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotinterestratefuturesii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefuturesii_looped.last_packet() / 50);
        sim::cbotinterestratefuturesii::Mdp3Definitions<decltype(cbotinterestratefuturesii)> cbotinterestratefuturesii_startup(cbotinterestratefuturesii);
        cbotinterestratefuturesii_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotinterestratefuturesii_recovery_rec("recordings/marketdata/CbotInterestRateFuturesIiRecovery.dat");
        net::UdpMulticastPublisher cbotinterestratefuturesii_recovery_mc(cfg.cbotinterestratefuturesii_recovery.host, cfg.cbotinterestratefuturesii_recovery.port);
        sim::cbotinterestratefuturesii::PacketPublisher cbotinterestratefuturesii_recovery("", [&](const char* s, std::size_t n) { cbotinterestratefuturesii_recovery_rec(s, n); cbotinterestratefuturesii_recovery_mc(s, n); });
        auto cbotinterestratefuturesii_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer cbotinterestratefuturesii_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotinterestratefuturesii_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotinterestratefuturesii_publishes(o.security_id.get().value()))
                    cbotinterestratefuturesii_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotinterestratefuturesii_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotinterestratefuturesii_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotinterestratefuturesii_book.announced(s, s.timestamp.get().value(), cbotinterestratefuturesii_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-cbotinterestratefuturesii: publishing to %s:%u\n", cfg.cbotinterestratefuturesii_feed.host.c_str(), (unsigned)cfg.cbotinterestratefuturesii_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-cbotinterestratefuturesii");
        auto finished = [&] {
            return to_cbotinterestratefuturesii.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_cbotinterestratefuturesii.read([&](std::string_view message) { cbotinterestratefuturesii_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= cbotinterestratefuturesii_definitions_due) {
                cbotinterestratefuturesii_definitions.replay();
                cbotinterestratefuturesii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefuturesii_looped.last_packet() / 50);
            }
            if (std::chrono::steady_clock::now() >= cbotinterestratefuturesii_recovery_due) {
                cbotinterestratefuturesii_book.recover(cbotinterestratefuturesii_recovery);
                cbotinterestratefuturesii_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestratefuturesii_recovery.last_packet() / 165);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_cbotinterestratefuturesii.gaps() > 0) std::printf("cme-cbotinterestratefuturesii: %llu gap(s) on board82 -> cbotinterestratefuturesii — messages were lost\n", (unsigned long long)to_cbotinterestratefuturesii.gaps());
        std::printf("cme-cbotinterestratefuturesii: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(cbotinterestratefuturesii.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
