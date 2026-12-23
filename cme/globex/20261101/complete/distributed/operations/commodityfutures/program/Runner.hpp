#pragma once

// Generated Cme Globex Complete CommodityFutures feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/commodityfutures/PacketPublisher.hpp"
#include "protocols/marketdata/commodityfutures/Mdp3Feed.hpp"
#include "protocols/marketdata/commodityfutures/Mdp3Definitions.hpp"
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
        sim::IpcSocket to_commodityfutures("board70 -> commodityfutures", sim::IpcSocket::End::Reads, cfg.to_commodityfutures_link.host, cfg.to_commodityfutures_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog commodityfutures_rec("recordings/marketdata/CommodityFutures.dat");
        net::UdpMulticastPublisher commodityfutures_mc(cfg.commodityfutures_feed.host, cfg.commodityfutures_feed.port);
        sim::commodityfutures::PacketPublisher commodityfutures("", [&](const char* s, std::size_t n) { commodityfutures_rec(s, n); commodityfutures_mc(s, n); });
        sim::commodityfutures::Mdp3Feed<decltype(commodityfutures)> commodityfutures_book(commodityfutures);
        const auto commodityfutures_publishes = [](std::int64_t security) { return security == 705041 || security == 42211895 || security == 42006429; };
        const auto commodityfutures_announces = [](std::string_view group) { return group == "UC" || group == "CB" || group == "HW"; };
        sim::MarketDataLog commodityfutures_looped_rec("recordings/marketdata/CommodityFuturesDefinitions.dat");
        net::UdpMulticastPublisher commodityfutures_looped_mc(cfg.commodityfutures_definitions.host, cfg.commodityfutures_definitions.port);
        sim::commodityfutures::PacketPublisher commodityfutures_looped("", [&](const char* s, std::size_t n) { commodityfutures_looped_rec(s, n); commodityfutures_looped_mc(s, n); });
        sim::commodityfutures::Mdp3Definitions<decltype(commodityfutures_looped)> commodityfutures_definitions(commodityfutures_looped);
        commodityfutures_definitions.replay();   // the loop a client joining late learns every instrument from
        auto commodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * commodityfutures_looped.last_packet() / 250);
        sim::commodityfutures::Mdp3Definitions<decltype(commodityfutures)> commodityfutures_startup(commodityfutures);
        commodityfutures_startup.startup();   // Cme's startup: every definition on the incremental feed, before any book of it
        sim::MarketDataLog commodityfutures_recovery_rec("recordings/marketdata/CommodityFuturesRecovery.dat");
        net::UdpMulticastPublisher commodityfutures_recovery_mc(cfg.commodityfutures_recovery.host, cfg.commodityfutures_recovery.port);
        sim::commodityfutures::PacketPublisher commodityfutures_recovery("", [&](const char* s, std::size_t n) { commodityfutures_recovery_rec(s, n); commodityfutures_recovery_mc(s, n); });
        auto commodityfutures_recovery_due = std::chrono::steady_clock::now();

        // Market data: each feed's events, translated by the transforms declared for it (CmeGlobex.Ipc.Transforms.xml).
        sim::IpcEventServer commodityfutures_events(
            [&](const sim::ipc_ns::trade_message& t) {
                commodityfutures_book.traded(t.aggressor_order_id.get().value(), t.resting_order_id.get().value(), t.match_event.get().value(), t.price.get().value(), t.quantity.get().value(), static_cast<char>(t.auction.get().value()) != 'N', t.timestamp.get().value(), t.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_rested_message& o) {
                if (commodityfutures_publishes(o.security_id.get().value()))
                    commodityfutures_book.rested(o.security_id.get().value(), o.order_id.get().value(), static_cast<char>(o.side.get().value()) == 1, o.price.get().value(), o.quantity.get().value(), o.timestamp.get().value(), o.ends_event.get().value() != 0);
            },
            [&](const sim::ipc_ns::order_canceled_message& c) { commodityfutures_book.canceled(c.order_id.get().value(), c.timestamp.get().value(), c.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_accepted_message&) {},
            [&](const sim::ipc_ns::order_eliminated_message& e) { commodityfutures_book.eliminated(e.timestamp.get().value(), e.ends_event.get().value() != 0); },
            [](const sim::ipc_ns::order_refused_message&) {},
            [&](const sim::ipc_ns::phase_announced_message& s) {
                commodityfutures_book.announced(s, s.timestamp.get().value(), commodityfutures_announces(s.security_group.get_trimmed().value()));
            },
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        std::printf("cme-commodityfutures: publishing to %s:%u\n", cfg.commodityfutures_feed.host.c_str(), (unsigned)cfg.commodityfutures_feed.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-commodityfutures");
        auto finished = [&] {
            return to_commodityfutures.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_commodityfutures.read([&](std::string_view message) { commodityfutures_events.on_message(message); ++handled; }) || worked;
            if (std::chrono::steady_clock::now() >= commodityfutures_definitions_due) {
                commodityfutures_definitions.replay();
                commodityfutures_definitions_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * commodityfutures_looped.last_packet() / 250);
            }
            if (std::chrono::steady_clock::now() >= commodityfutures_recovery_due) {
                commodityfutures_book.recover(commodityfutures_recovery);
                commodityfutures_recovery_due = std::chrono::steady_clock::now() + std::chrono::microseconds(1000000 * commodityfutures_recovery.last_packet() / 20);
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_commodityfutures.gaps() > 0) std::printf("cme-commodityfutures: %llu gap(s) on board70 -> commodityfutures — messages were lost\n", (unsigned long long)to_commodityfutures.gaps());
        std::printf("cme-commodityfutures: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(commodityfutures.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
