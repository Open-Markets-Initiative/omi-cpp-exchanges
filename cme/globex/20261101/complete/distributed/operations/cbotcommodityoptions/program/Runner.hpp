#pragma once

// Generated Cme Globex Complete CbotCommodityOptions feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/cbotcommodityoptions/PacketPublisher.hpp"
#include "protocols/marketdata/cbotcommodityoptions/Mdp3Feed.hpp"
#include "protocols/marketdata/cbotcommodityoptions/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_cbotcommodityoptions("board60 -> cbotcommodityoptions", sim::IpcSocket::End::Reads, cfg.to_cbotcommodityoptions_link.host, cfg.to_cbotcommodityoptions_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog cbotcommodityoptions_rec("recordings/marketdata/CbotCommodityOptions.dat");
        net::UdpMulticastPublisher cbotcommodityoptions_mc(cfg.cbotcommodityoptions_feed.host, cfg.cbotcommodityoptions_feed.port);
        sim::cbotcommodityoptions::PacketPublisher cbotcommodityoptions("", [&](const char* s, std::size_t n) { cbotcommodityoptions_rec(s, n); cbotcommodityoptions_mc(s, n); });
        sim::cbotcommodityoptions::Mdp3Feed<decltype(cbotcommodityoptions)> cbotcommodityoptions_book(cbotcommodityoptions);
        const auto cbotcommodityoptions_publishes = [](std::int64_t security) { return security == 42196214; };
        const auto cbotcommodityoptions_announces = [](std::string_view group) { return group == "0O"; };
        sim::MarketDataLog cbotcommodityoptions_looped_rec("recordings/marketdata/CbotCommodityOptionsDefinitions.dat");
        net::UdpMulticastPublisher cbotcommodityoptions_looped_mc(cfg.cbotcommodityoptions_definitions.host, cfg.cbotcommodityoptions_definitions.port);
        sim::cbotcommodityoptions::PacketPublisher cbotcommodityoptions_looped("", [&](const char* s, std::size_t n) { cbotcommodityoptions_looped_rec(s, n); cbotcommodityoptions_looped_mc(s, n); });
        sim::cbotcommodityoptions::Mdp3Definitions<decltype(cbotcommodityoptions_looped)> cbotcommodityoptions_definitions(cbotcommodityoptions_looped);
        cbotcommodityoptions_definitions.replay();   // the loop a client joining late learns every instrument from
        auto cbotcommodityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityoptions_looped.last_packet() / 400);
        sim::cbotcommodityoptions::Mdp3Definitions<decltype(cbotcommodityoptions)> cbotcommodityoptions_startup(cbotcommodityoptions);
        cbotcommodityoptions_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog cbotcommodityoptions_recovery_rec("recordings/marketdata/CbotCommodityOptionsRecovery.dat");
        net::UdpMulticastPublisher cbotcommodityoptions_recovery_mc(cfg.cbotcommodityoptions_recovery.host, cfg.cbotcommodityoptions_recovery.port);
        sim::cbotcommodityoptions::PacketPublisher cbotcommodityoptions_recovery("", [&](const char* s, std::size_t n) { cbotcommodityoptions_recovery_rec(s, n); cbotcommodityoptions_recovery_mc(s, n); });
        auto cbotcommodityoptions_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer cbotcommodityoptions_events(
            [&](const sim::ipc_ns::trade_message& t) {
                cbotcommodityoptions_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (cbotcommodityoptions_publishes(o.security_id.get().value()))
                    cbotcommodityoptions_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { cbotcommodityoptions_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { cbotcommodityoptions_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                cbotcommodityoptions_book.announced(s, s.timestamp.get().value(), cbotcommodityoptions_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-cbotcommodityoptions: publishing to %s:%u\n", cfg.cbotcommodityoptions_feed.host.c_str(), (unsigned)cfg.cbotcommodityoptions_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-cbotcommodityoptions");
        auto finished = [&] {
            return to_cbotcommodityoptions.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_cbotcommodityoptions.read([&](std::string_view message) { cbotcommodityoptions_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= cbotcommodityoptions_definitions_due) {
                cbotcommodityoptions_definitions.replay();
                cbotcommodityoptions_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityoptions_looped.last_packet() / 400);
            }
            if (std::chrono::steady_clock::now() >= cbotcommodityoptions_recovery_due) {
                cbotcommodityoptions_book.recover(cbotcommodityoptions_recovery);
                cbotcommodityoptions_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * cbotcommodityoptions_recovery.last_packet() / 50);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_cbotcommodityoptions.gaps() > 0) std::printf("cme-cbotcommodityoptions: %llu gap(s) on board60 -> cbotcommodityoptions — messages were lost\n", (unsigned long long)to_cbotcommodityoptions.gaps());
        std::printf("cme-cbotcommodityoptions: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(cbotcommodityoptions.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
