#pragma once

// Generated Cme Globex Complete EventContractsIi feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/eventcontractsii/PacketPublisher.hpp"
#include "protocols/marketdata/eventcontractsii/Mdp3Feed.hpp"
#include "protocols/marketdata/eventcontractsii/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_eventcontractsii("board90 -> eventcontractsii", sim::IpcSocket::End::Reads, cfg.to_eventcontractsii_link.host, cfg.to_eventcontractsii_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog eventcontractsii_rec("recordings/marketdata/EventContractsIi.dat");
        net::UdpMulticastPublisher eventcontractsii_mc(cfg.eventcontractsii_feed.host, cfg.eventcontractsii_feed.port);
        sim::eventcontractsii::PacketPublisher eventcontractsii("", [&](const char* s, std::size_t n) { eventcontractsii_rec(s, n); eventcontractsii_mc(s, n); });
        sim::eventcontractsii::Mdp3Feed<decltype(eventcontractsii)> eventcontractsii_book(eventcontractsii);
        const auto eventcontractsii_publishes = [](std::int64_t security) { return security == 42002633 || security == 42369840; };
        const auto eventcontractsii_announces = [](std::string_view group) { return group == "0E" || group == "VK"; };
        sim::MarketDataLog eventcontractsii_looped_rec("recordings/marketdata/EventContractsIiDefinitions.dat");
        net::UdpMulticastPublisher eventcontractsii_looped_mc(cfg.eventcontractsii_definitions.host, cfg.eventcontractsii_definitions.port);
        sim::eventcontractsii::PacketPublisher eventcontractsii_looped("", [&](const char* s, std::size_t n) { eventcontractsii_looped_rec(s, n); eventcontractsii_looped_mc(s, n); });
        sim::eventcontractsii::Mdp3Definitions<decltype(eventcontractsii_looped)> eventcontractsii_definitions(eventcontractsii_looped);
        eventcontractsii_definitions.replay();   // the loop a client joining late learns every instrument from
        auto eventcontractsii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventcontractsii_looped.last_packet() / 100);
        sim::eventcontractsii::Mdp3Definitions<decltype(eventcontractsii)> eventcontractsii_startup(eventcontractsii);
        eventcontractsii_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog eventcontractsii_recovery_rec("recordings/marketdata/EventContractsIiRecovery.dat");
        net::UdpMulticastPublisher eventcontractsii_recovery_mc(cfg.eventcontractsii_recovery.host, cfg.eventcontractsii_recovery.port);
        sim::eventcontractsii::PacketPublisher eventcontractsii_recovery("", [&](const char* s, std::size_t n) { eventcontractsii_recovery_rec(s, n); eventcontractsii_recovery_mc(s, n); });
        auto eventcontractsii_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer eventcontractsii_events(
            [&](const sim::ipc_ns::trade_message& t) {
                eventcontractsii_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (eventcontractsii_publishes(o.security_id.get().value()))
                    eventcontractsii_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { eventcontractsii_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { eventcontractsii_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                eventcontractsii_book.announced(s, s.timestamp.get().value(), eventcontractsii_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-eventcontractsii: publishing to %s:%u\n", cfg.eventcontractsii_feed.host.c_str(), (unsigned)cfg.eventcontractsii_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-eventcontractsii");
        auto finished = [&] {
            return to_eventcontractsii.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_eventcontractsii.read([&](std::string_view message) { eventcontractsii_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= eventcontractsii_definitions_due) {
                eventcontractsii_definitions.replay();
                eventcontractsii_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventcontractsii_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= eventcontractsii_recovery_due) {
                eventcontractsii_book.recover(eventcontractsii_recovery);
                eventcontractsii_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventcontractsii_recovery.last_packet() / 45);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_eventcontractsii.gaps() > 0) std::printf("cme-eventcontractsii: %llu gap(s) on board90 -> eventcontractsii — messages were lost\n", (unsigned long long)to_eventcontractsii.gaps());
        std::printf("cme-eventcontractsii: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(eventcontractsii.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
