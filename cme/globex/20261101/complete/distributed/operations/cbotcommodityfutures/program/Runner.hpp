#pragma once

// Generated Cme Globex Complete CbotCommodityFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/cbotcommodityfutures/PacketPublisher.hpp"
#include "protocols/marketdata/cbotcommodityfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotcommodityfutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_cbotcommodityfutures("board70 -> cbotcommodityfutures", sim::IpcSocket::End::Reads, cfg.to_cbotcommodityfutures_link.host, cfg.to_cbotcommodityfutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog cbotcommodityfutures_rec("recordings/marketdata/CbotCommodityFutures.dat");
        net::UdpMulticastPublisher cbotcommodityfutures_mc(cfg.cbotcommodityfutures_feed.host, cfg.cbotcommodityfutures_feed.port);
        sim::cbotcommodityfutures::PacketPublisher cbotcommodityfutures("", [&](const char* s, std::size_t n) { cbotcommodityfutures_rec(s, n); cbotcommodityfutures_mc(s, n); });
        sim::cbotcommodityfutures::Mdp3Feed<decltype(cbotcommodityfutures)> cbotcommodityfutures_book(cbotcommodityfutures);
        const auto cbotcommodityfutures_publishes = [](std::int64_t security) { return security == 42032528; };
        const auto cbotcommodityfutures_announces = [](std::string_view group) { return group == "AW"; };
        sim::MarketDataLog cbotcommodityfutures_looped_rec("recordings/marketdata/CbotCommodityFuturesDefinitions.dat");
        net::UdpMulticastPublisher cbotcommodityfutures_looped_mc(cfg.cbotcommodityfutures_definitions.host, cfg.cbotcommodityfutures_definitions.port);
        sim::cbotcommodityfutures::PacketPublisher cbotcommodityfutures_looped("", [&](const char* s, std::size_t n) { cbotcommodityfutures_looped_rec(s, n); cbotcommodityfutures_looped_mc(s, n); });
        sim::cbotcommodityfutures::Mdp3Definitions<decltype(cbotcommodityfutures_looped)> cbotcommodityfutures_definitions(cbotcommodityfutures_looped);
        cbotcommodityfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotcommodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityfutures_looped.last_packet() / 100);
        sim::cbotcommodityfutures::Mdp3Definitions<decltype(cbotcommodityfutures)> cbotcommodityfutures_startup(cbotcommodityfutures);
        cbotcommodityfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotcommodityfutures_recovery_rec("recordings/marketdata/CbotCommodityFuturesRecovery.dat");
        net::UdpMulticastPublisher cbotcommodityfutures_recovery_mc(cfg.cbotcommodityfutures_recovery.host, cfg.cbotcommodityfutures_recovery.port);
        sim::cbotcommodityfutures::PacketPublisher cbotcommodityfutures_recovery("", [&](const char* s, std::size_t n) { cbotcommodityfutures_recovery_rec(s, n); cbotcommodityfutures_recovery_mc(s, n); });
        auto cbotcommodityfutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer cbotcommodityfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotcommodityfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotcommodityfutures_publishes(o.security_id.get().value()))
                    cbotcommodityfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotcommodityfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotcommodityfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotcommodityfutures_book.announced(s, s.timestamp.get().value(), cbotcommodityfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-cbotcommodityfutures: publishing to %s:%u\n", cfg.cbotcommodityfutures_feed.host.c_str(), (unsigned)cfg.cbotcommodityfutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-cbotcommodityfutures");
        auto finished = [&] {
            return to_cbotcommodityfutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_cbotcommodityfutures.read([&](std::string_view message) { cbotcommodityfutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= cbotcommodityfutures_definitions_due) {
                cbotcommodityfutures_definitions.replay();
                cbotcommodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityfutures_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= cbotcommodityfutures_recovery_due) {
                cbotcommodityfutures_book.recover(cbotcommodityfutures_recovery);
                cbotcommodityfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityfutures_recovery.last_packet() / 50);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_cbotcommodityfutures.gaps() > 0) std::printf("cme-cbotcommodityfutures: %llu gap(s) on board70 -> cbotcommodityfutures — messages were lost\n", (unsigned long long)to_cbotcommodityfutures.gaps());
        std::printf("cme-cbotcommodityfutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(cbotcommodityfutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
