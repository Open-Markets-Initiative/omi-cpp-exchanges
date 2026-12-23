#pragma once

// Generated Cme Globex Complete BmdFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/bmdfutures/PacketPublisher.hpp"
#include "protocols/marketdata/bmdfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/bmdfutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_bmdfutures("board60 -> bmdfutures", sim::IpcSocket::End::Reads, cfg.to_bmdfutures_link.host, cfg.to_bmdfutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog bmdfutures_rec("recordings/marketdata/BmdFutures.dat");
        net::UdpMulticastPublisher bmdfutures_mc(cfg.bmdfutures_feed.host, cfg.bmdfutures_feed.port);
        sim::bmdfutures::PacketPublisher bmdfutures("", [&](const char* s, std::size_t n) { bmdfutures_rec(s, n); bmdfutures_mc(s, n); });
        sim::bmdfutures::Mdp3Feed<decltype(bmdfutures)> bmdfutures_book(bmdfutures);
        const auto bmdfutures_publishes = [](std::int64_t security) { return security == 42162170; };
        const auto bmdfutures_announces = [](std::string_view group) { return group == "BR"; };
        sim::MarketDataLog bmdfutures_looped_rec("recordings/marketdata/BmdFuturesDefinitions.dat");
        net::UdpMulticastPublisher bmdfutures_looped_mc(cfg.bmdfutures_definitions.host, cfg.bmdfutures_definitions.port);
        sim::bmdfutures::PacketPublisher bmdfutures_looped("", [&](const char* s, std::size_t n) { bmdfutures_looped_rec(s, n); bmdfutures_looped_mc(s, n); });
        sim::bmdfutures::Mdp3Definitions<decltype(bmdfutures_looped)> bmdfutures_definitions(bmdfutures_looped);
        bmdfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto bmdfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * bmdfutures_looped.last_packet() / 50);
        sim::bmdfutures::Mdp3Definitions<decltype(bmdfutures)> bmdfutures_startup(bmdfutures);
        bmdfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog bmdfutures_recovery_rec("recordings/marketdata/BmdFuturesRecovery.dat");
        net::UdpMulticastPublisher bmdfutures_recovery_mc(cfg.bmdfutures_recovery.host, cfg.bmdfutures_recovery.port);
        sim::bmdfutures::PacketPublisher bmdfutures_recovery("", [&](const char* s, std::size_t n) { bmdfutures_recovery_rec(s, n); bmdfutures_recovery_mc(s, n); });
        auto bmdfutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer bmdfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                bmdfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (bmdfutures_publishes(o.security_id.get().value()))
                    bmdfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { bmdfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { bmdfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                bmdfutures_book.announced(s, s.timestamp.get().value(), bmdfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-bmdfutures: publishing to %s:%u\n", cfg.bmdfutures_feed.host.c_str(), (unsigned)cfg.bmdfutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-bmdfutures");
        auto finished = [&] {
            return to_bmdfutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_bmdfutures.read([&](std::string_view message) { bmdfutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= bmdfutures_definitions_due) {
                bmdfutures_definitions.replay();
                bmdfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * bmdfutures_looped.last_packet() / 50);
            }
            if (std::chrono::steady_clock::now() >= bmdfutures_recovery_due) {
                bmdfutures_book.recover(bmdfutures_recovery);
                bmdfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * bmdfutures_recovery.last_packet() / 20);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_bmdfutures.gaps() > 0) std::printf("cme-bmdfutures: %llu gap(s) on board60 -> bmdfutures — messages were lost\n", (unsigned long long)to_bmdfutures.gaps());
        std::printf("cme-bmdfutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(bmdfutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
