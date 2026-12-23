#pragma once

// Generated Cme Globex Complete FxFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/fxfutures/PacketPublisher.hpp"
#include "protocols/marketdata/fxfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/fxfutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_fxfutures("board88 -> fxfutures", sim::IpcSocket::End::Reads, cfg.to_fxfutures_link.host, cfg.to_fxfutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog fxfutures_rec("recordings/marketdata/FxFutures.dat");
        net::UdpMulticastPublisher fxfutures_mc(cfg.fxfutures_feed.host, cfg.fxfutures_feed.port);
        sim::fxfutures::PacketPublisher fxfutures("", [&](const char* s, std::size_t n) { fxfutures_rec(s, n); fxfutures_mc(s, n); });
        sim::fxfutures::Mdp3Feed<decltype(fxfutures)> fxfutures_book(fxfutures);
        const auto fxfutures_publishes = [](std::int64_t security) { return security == 37056 || security == 255498 || security == 42009092; };
        const auto fxfutures_announces = [](std::string_view group) { return group == "6S" || group == "6L" || group == "01"; };
        sim::MarketDataLog fxfutures_looped_rec("recordings/marketdata/FxFuturesDefinitions.dat");
        net::UdpMulticastPublisher fxfutures_looped_mc(cfg.fxfutures_definitions.host, cfg.fxfutures_definitions.port);
        sim::fxfutures::PacketPublisher fxfutures_looped("", [&](const char* s, std::size_t n) { fxfutures_looped_rec(s, n); fxfutures_looped_mc(s, n); });
        sim::fxfutures::Mdp3Definitions<decltype(fxfutures_looped)> fxfutures_definitions(fxfutures_looped);
        fxfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto fxfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxfutures_looped.last_packet() / 100);
        sim::fxfutures::Mdp3Definitions<decltype(fxfutures)> fxfutures_startup(fxfutures);
        fxfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog fxfutures_recovery_rec("recordings/marketdata/FxFuturesRecovery.dat");
        net::UdpMulticastPublisher fxfutures_recovery_mc(cfg.fxfutures_recovery.host, cfg.fxfutures_recovery.port);
        sim::fxfutures::PacketPublisher fxfutures_recovery("", [&](const char* s, std::size_t n) { fxfutures_recovery_rec(s, n); fxfutures_recovery_mc(s, n); });
        auto fxfutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer fxfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                fxfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (fxfutures_publishes(o.security_id.get().value()))
                    fxfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { fxfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { fxfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                fxfutures_book.announced(s, s.timestamp.get().value(), fxfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-fxfutures: publishing to %s:%u\n", cfg.fxfutures_feed.host.c_str(), (unsigned)cfg.fxfutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-fxfutures");
        auto finished = [&] {
            return to_fxfutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_fxfutures.read([&](std::string_view message) { fxfutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= fxfutures_definitions_due) {
                fxfutures_definitions.replay();
                fxfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxfutures_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= fxfutures_recovery_due) {
                fxfutures_book.recover(fxfutures_recovery);
                fxfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxfutures_recovery.last_packet() / 90);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_fxfutures.gaps() > 0) std::printf("cme-fxfutures: %llu gap(s) on board88 -> fxfutures — messages were lost\n", (unsigned long long)to_fxfutures.gaps());
        std::printf("cme-fxfutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(fxfutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
