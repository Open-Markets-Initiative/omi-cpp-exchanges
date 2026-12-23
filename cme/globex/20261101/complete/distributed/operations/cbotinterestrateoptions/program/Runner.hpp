#pragma once

// Generated Cme Globex Complete CbotInterestRateOptions feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/cbotinterestrateoptions/PacketPublisher.hpp"
#include "protocols/marketdata/cbotinterestrateoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotinterestrateoptions/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_cbotinterestrateoptions("board58 -> cbotinterestrateoptions", sim::IpcSocket::End::Reads, cfg.to_cbotinterestrateoptions_link.host, cfg.to_cbotinterestrateoptions_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog cbotinterestrateoptions_rec("recordings/marketdata/CbotInterestRateOptions.dat");
        net::UdpMulticastPublisher cbotinterestrateoptions_mc(cfg.cbotinterestrateoptions_feed.host, cfg.cbotinterestrateoptions_feed.port);
        sim::cbotinterestrateoptions::PacketPublisher cbotinterestrateoptions("", [&](const char* s, std::size_t n) { cbotinterestrateoptions_rec(s, n); cbotinterestrateoptions_mc(s, n); });
        sim::cbotinterestrateoptions::Mdp3Feed<decltype(cbotinterestrateoptions)> cbotinterestrateoptions_book(cbotinterestrateoptions);
        const auto cbotinterestrateoptions_publishes = [](std::int64_t security) { return security == 42654683; };
        const auto cbotinterestrateoptions_announces = [](std::string_view group) { return group == "T1"; };
        sim::MarketDataLog cbotinterestrateoptions_looped_rec("recordings/marketdata/CbotInterestRateOptionsDefinitions.dat");
        net::UdpMulticastPublisher cbotinterestrateoptions_looped_mc(cfg.cbotinterestrateoptions_definitions.host, cfg.cbotinterestrateoptions_definitions.port);
        sim::cbotinterestrateoptions::PacketPublisher cbotinterestrateoptions_looped("", [&](const char* s, std::size_t n) { cbotinterestrateoptions_looped_rec(s, n); cbotinterestrateoptions_looped_mc(s, n); });
        sim::cbotinterestrateoptions::Mdp3Definitions<decltype(cbotinterestrateoptions_looped)> cbotinterestrateoptions_definitions(cbotinterestrateoptions_looped);
        cbotinterestrateoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotinterestrateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestrateoptions_looped.last_packet() / 500);
        sim::cbotinterestrateoptions::Mdp3Definitions<decltype(cbotinterestrateoptions)> cbotinterestrateoptions_startup(cbotinterestrateoptions);
        cbotinterestrateoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotinterestrateoptions_recovery_rec("recordings/marketdata/CbotInterestRateOptionsRecovery.dat");
        net::UdpMulticastPublisher cbotinterestrateoptions_recovery_mc(cfg.cbotinterestrateoptions_recovery.host, cfg.cbotinterestrateoptions_recovery.port);
        sim::cbotinterestrateoptions::PacketPublisher cbotinterestrateoptions_recovery("", [&](const char* s, std::size_t n) { cbotinterestrateoptions_recovery_rec(s, n); cbotinterestrateoptions_recovery_mc(s, n); });
        auto cbotinterestrateoptions_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer cbotinterestrateoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotinterestrateoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotinterestrateoptions_publishes(o.security_id.get().value()))
                    cbotinterestrateoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotinterestrateoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotinterestrateoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotinterestrateoptions_book.announced(s, s.timestamp.get().value(), cbotinterestrateoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-cbotinterestrateoptions: publishing to %s:%u\n", cfg.cbotinterestrateoptions_feed.host.c_str(), (unsigned)cfg.cbotinterestrateoptions_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-cbotinterestrateoptions");
        auto finished = [&] {
            return to_cbotinterestrateoptions.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_cbotinterestrateoptions.read([&](std::string_view message) { cbotinterestrateoptions_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= cbotinterestrateoptions_definitions_due) {
                cbotinterestrateoptions_definitions.replay();
                cbotinterestrateoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestrateoptions_looped.last_packet() / 500);
            }
            if (std::chrono::steady_clock::now() >= cbotinterestrateoptions_recovery_due) {
                cbotinterestrateoptions_book.recover(cbotinterestrateoptions_recovery);
                cbotinterestrateoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotinterestrateoptions_recovery.last_packet() / 195);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_cbotinterestrateoptions.gaps() > 0) std::printf("cme-cbotinterestrateoptions: %llu gap(s) on board58 -> cbotinterestrateoptions — messages were lost\n", (unsigned long long)to_cbotinterestrateoptions.gaps());
        std::printf("cme-cbotinterestrateoptions: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(cbotinterestrateoptions.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
