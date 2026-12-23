#pragma once

// Generated Cme Globex Complete FxOptions feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/fxoptions/PacketPublisher.hpp"
#include "protocols/marketdata/fxoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/fxoptions/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_fxoptions("board52 -> fxoptions", sim::IpcSocket::End::Reads, cfg.to_fxoptions_link.host, cfg.to_fxoptions_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog fxoptions_rec("recordings/marketdata/FxOptions.dat");
        net::UdpMulticastPublisher fxoptions_mc(cfg.fxoptions_feed.host, cfg.fxoptions_feed.port);
        sim::fxoptions::PacketPublisher fxoptions("", [&](const char* s, std::size_t n) { fxoptions_rec(s, n); fxoptions_mc(s, n); });
        sim::fxoptions::Mdp3Feed<decltype(fxoptions)> fxoptions_book(fxoptions);
        const auto fxoptions_publishes = [](std::int64_t security) { return security == 42131282; };
        const auto fxoptions_announces = [](std::string_view group) { return group == "YB"; };
        sim::MarketDataLog fxoptions_looped_rec("recordings/marketdata/FxOptionsDefinitions.dat");
        net::UdpMulticastPublisher fxoptions_looped_mc(cfg.fxoptions_definitions.host, cfg.fxoptions_definitions.port);
        sim::fxoptions::PacketPublisher fxoptions_looped("", [&](const char* s, std::size_t n) { fxoptions_looped_rec(s, n); fxoptions_looped_mc(s, n); });
        sim::fxoptions::Mdp3Definitions<decltype(fxoptions_looped)> fxoptions_definitions(fxoptions_looped);
        fxoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto fxoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxoptions_looped.last_packet() / 600);
        sim::fxoptions::Mdp3Definitions<decltype(fxoptions)> fxoptions_startup(fxoptions);
        fxoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog fxoptions_recovery_rec("recordings/marketdata/FxOptionsRecovery.dat");
        net::UdpMulticastPublisher fxoptions_recovery_mc(cfg.fxoptions_recovery.host, cfg.fxoptions_recovery.port);
        sim::fxoptions::PacketPublisher fxoptions_recovery("", [&](const char* s, std::size_t n) { fxoptions_recovery_rec(s, n); fxoptions_recovery_mc(s, n); });
        auto fxoptions_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer fxoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                fxoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (fxoptions_publishes(o.security_id.get().value()))
                    fxoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { fxoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { fxoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                fxoptions_book.announced(s, s.timestamp.get().value(), fxoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-fxoptions: publishing to %s:%u\n", cfg.fxoptions_feed.host.c_str(), (unsigned)cfg.fxoptions_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-fxoptions");
        auto finished = [&] {
            return to_fxoptions.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_fxoptions.read([&](std::string_view message) { fxoptions_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= fxoptions_definitions_due) {
                fxoptions_definitions.replay();
                fxoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxoptions_looped.last_packet() / 600);
            }
            if (std::chrono::steady_clock::now() >= fxoptions_recovery_due) {
                fxoptions_book.recover(fxoptions_recovery);
                fxoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * fxoptions_recovery.last_packet() / 75);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_fxoptions.gaps() > 0) std::printf("cme-fxoptions: %llu gap(s) on board52 -> fxoptions — messages were lost\n", (unsigned long long)to_fxoptions.gaps());
        std::printf("cme-fxoptions: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(fxoptions.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
