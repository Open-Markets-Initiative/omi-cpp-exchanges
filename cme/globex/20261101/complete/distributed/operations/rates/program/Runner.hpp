#pragma once

// Generated Cme Globex Complete Rates feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/rates/PacketPublisher.hpp"
#include "protocols/marketdata/rates/Mdp3Feed.hpp"
#include "protocols/marketdata/rates/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_rates("board82 -> rates", sim::IpcSocket::End::Reads, cfg.to_rates_link.host, cfg.to_rates_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog rates_rec("recordings/marketdata/Rates.dat");
        net::UdpMulticastPublisher rates_mc(cfg.rates_feed.host, cfg.rates_feed.port);
        sim::rates::PacketPublisher rates("", [&](const char* s, std::size_t n) { rates_rec(s, n); rates_mc(s, n); });
        sim::rates::Mdp3Feed<decltype(rates)> rates_book(rates);
        const auto rates_publishes = [](std::int64_t security) { return security == 254052 || security == 29807; };
        const auto rates_announces = [](std::string_view group) { return group == "SS"; };
        sim::MarketDataLog rates_looped_rec("recordings/marketdata/RatesDefinitions.dat");
        net::UdpMulticastPublisher rates_looped_mc(cfg.rates_definitions.host, cfg.rates_definitions.port);
        sim::rates::PacketPublisher rates_looped("", [&](const char* s, std::size_t n) { rates_looped_rec(s, n); rates_looped_mc(s, n); });
        sim::rates::Mdp3Definitions<decltype(rates_looped)> rates_definitions(rates_looped);
        rates_definitions.replay();   // the loop a client joining late learns every instrument from
        auto rates_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rates_looped.last_packet() / 100);
        sim::rates::Mdp3Definitions<decltype(rates)> rates_startup(rates);
        rates_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog rates_recovery_rec("recordings/marketdata/RatesRecovery.dat");
        net::UdpMulticastPublisher rates_recovery_mc(cfg.rates_recovery.host, cfg.rates_recovery.port);
        sim::rates::PacketPublisher rates_recovery("", [&](const char* s, std::size_t n) { rates_recovery_rec(s, n); rates_recovery_mc(s, n); });
        auto rates_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer rates_events(
            [&](const sim::ipc_ns::trade_message& t) {
                rates_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (rates_publishes(o.security_id.get().value()))
                    rates_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { rates_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { rates_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                rates_book.announced(s, s.timestamp.get().value(), rates_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-rates: publishing to %s:%u\n", cfg.rates_feed.host.c_str(), (unsigned)cfg.rates_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-rates");
        auto finished = [&] {
            return to_rates.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_rates.read([&](std::string_view message) { rates_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= rates_definitions_due) {
                rates_definitions.replay();
                rates_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rates_looped.last_packet() / 100);
            }
            if (std::chrono::steady_clock::now() >= rates_recovery_due) {
                rates_book.recover(rates_recovery);
                rates_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * rates_recovery.last_packet() / 190);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_rates.gaps() > 0) std::printf("cme-rates: %llu gap(s) on board82 -> rates — messages were lost\n", (unsigned long long)to_rates.gaps());
        std::printf("cme-rates: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(rates.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
