#pragma once

// Generated Cme Globex Complete EventBasedContracts feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/eventbasedcontracts/PacketPublisher.hpp"
#include "protocols/marketdata/eventbasedcontracts/Mdp3Feed.hpp"
#include "protocols/marketdata/eventbasedcontracts/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_eventbasedcontracts("board74 -> eventbasedcontracts", sim::IpcSocket::End::Reads, cfg.to_eventbasedcontracts_link.host, cfg.to_eventbasedcontracts_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog eventbasedcontracts_rec("recordings/marketdata/EventBasedContracts.dat");
        net::UdpMulticastPublisher eventbasedcontracts_mc(cfg.eventbasedcontracts_feed.host, cfg.eventbasedcontracts_feed.port);
        sim::eventbasedcontracts::PacketPublisher eventbasedcontracts("", [&](const char* s, std::size_t n) { eventbasedcontracts_rec(s, n); eventbasedcontracts_mc(s, n); });
        sim::eventbasedcontracts::Mdp3Feed<decltype(eventbasedcontracts)> eventbasedcontracts_book(eventbasedcontracts);
        const auto eventbasedcontracts_publishes = [](std::int64_t security) { return security == 42010426; };
        const auto eventbasedcontracts_announces = [](std::string_view group) { return group == "G1"; };
        sim::MarketDataLog eventbasedcontracts_looped_rec("recordings/marketdata/EventBasedContractsDefinitions.dat");
        net::UdpMulticastPublisher eventbasedcontracts_looped_mc(cfg.eventbasedcontracts_definitions.host, cfg.eventbasedcontracts_definitions.port);
        sim::eventbasedcontracts::PacketPublisher eventbasedcontracts_looped("", [&](const char* s, std::size_t n) { eventbasedcontracts_looped_rec(s, n); eventbasedcontracts_looped_mc(s, n); });
        sim::eventbasedcontracts::Mdp3Definitions<decltype(eventbasedcontracts_looped)> eventbasedcontracts_definitions(eventbasedcontracts_looped);
        eventbasedcontracts_definitions.replay();   // the loop a client joining late learns every instrument from
        auto eventbasedcontracts_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventbasedcontracts_looped.last_packet() / 100);
        sim::eventbasedcontracts::Mdp3Definitions<decltype(eventbasedcontracts)> eventbasedcontracts_startup(eventbasedcontracts);
        eventbasedcontracts_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog eventbasedcontracts_recovery_rec("recordings/marketdata/EventBasedContractsRecovery.dat");
        net::UdpMulticastPublisher eventbasedcontracts_recovery_mc(cfg.eventbasedcontracts_recovery.host, cfg.eventbasedcontracts_recovery.port);
        sim::eventbasedcontracts::PacketPublisher eventbasedcontracts_recovery("", [&](const char* s, std::size_t n) { eventbasedcontracts_recovery_rec(s, n); eventbasedcontracts_recovery_mc(s, n); });
        auto eventbasedcontracts_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer eventbasedcontracts_events(
            [&](const sim::ipc_ns::trade_message& t) {
                eventbasedcontracts_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (eventbasedcontracts_publishes(o.security_id.get().value()))
                    eventbasedcontracts_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { eventbasedcontracts_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { eventbasedcontracts_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                eventbasedcontracts_book.announced(s, s.timestamp.get().value(), eventbasedcontracts_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-eventbasedcontracts: publishing to %s:%u\n", cfg.eventbasedcontracts_feed.host.c_str(), (unsigned)cfg.eventbasedcontracts_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-eventbasedcontracts");
        auto finished = [&] {
            return to_eventbasedcontracts.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_eventbasedcontracts.read([&](std::string_view message) { eventbasedcontracts_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= eventbasedcontracts_definitions_due) {
                eventbasedcontracts_definitions.replay();
                eventbasedcontracts_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventbasedcontracts_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= eventbasedcontracts_recovery_due) {
                eventbasedcontracts_book.recover(eventbasedcontracts_recovery);
                eventbasedcontracts_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * eventbasedcontracts_recovery.last_packet() / 90);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_eventbasedcontracts.gaps() > 0) std::printf("cme-eventbasedcontracts: %llu gap(s) on board74 -> eventbasedcontracts — messages were lost\n", (unsigned long long)to_eventbasedcontracts.gaps());
        std::printf("cme-eventbasedcontracts: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(eventbasedcontracts.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
