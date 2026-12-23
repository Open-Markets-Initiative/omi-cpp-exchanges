#pragma once

// Generated Nse Futures and Options Production Mtbt feed — one component, one process.
// 
// The transforms it publishes through are the ones declared for it, the same as in the
// single binary; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/marketdata/mtbt/PacketPublisher.hpp"
#include "protocols/ipc/IpcBus.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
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
        sim::IpcSocket to_mtbt("engine -> mtbt", sim::IpcSocket::End::Reads, cfg.to_mtbt_link.host, cfg.to_mtbt_link.port);
        sim::MessageSocket to_recovery("mtbt -> recovery", sim::MessageSocket::End::Writes, cfg.to_recovery_link.host, cfg.to_recovery_link.port);
        sim::MessageSocket to_snapshot("mtbt -> snapshot", sim::MessageSocket::End::Writes, cfg.to_snapshot_link.host, cfg.to_snapshot_link.port);

        // The publisher: what it writes goes to the recording and out as multicast, as it
        // does in the single binary.
        sim::MarketDataLog mtbt_rec("recordings/marketdata/Mtbt.dat");
        net::UdpMulticastPublisher mtbt_mc_source1(cfg.mtbt_feed_source1.host, cfg.mtbt_feed_source1.port);
        net::UdpMulticastPublisher mtbt_mc_source2(cfg.mtbt_feed_source2.host, cfg.mtbt_feed_source2.port);
        sim::mtbt::PacketPublisher mtbt("1", [&](const char* s, std::size_t n) { mtbt_rec(s, n); mtbt_mc_source1(s, n); mtbt_mc_source2(s, n); });

        // Market data: each feed's events, translated by the transforms declared for it (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
        sim::IpcRouteEventServer mtbt_events(
            [&](const sim::ipc_ns::trade_message& t) {
                // trade_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(t.aggressor_side.get().value()) == 'B' && static_cast<char>(t.auction.get().value()) != 'O') {
                    auto mtbt_trade_buy_aggressor = sim::to_mtbt_trade_buy_aggressor(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_buy_aggressor), sizeof mtbt_trade_buy_aggressor);
                }
                if (static_cast<char>(t.aggressor_side.get().value()) == 'S' && static_cast<char>(t.auction.get().value()) != 'O') {
                    auto mtbt_trade_sell_aggressor = sim::to_mtbt_trade_sell_aggressor(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_sell_aggressor), sizeof mtbt_trade_sell_aggressor);
                }
                if (static_cast<char>(t.auction.get().value()) == 'O') {
                    auto mtbt_trade_pre_open = sim::to_mtbt_trade_pre_open(t);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_pre_open), sizeof mtbt_trade_pre_open);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_canceled_message& c) {
                // order_canceled_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(c.display.get().value()) == 'Y' && c.price.get().has_value()) {
                    auto mtbt_order_cancellation = sim::to_mtbt_order_cancellation(c);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_cancellation), sizeof mtbt_order_cancellation);
                }
                if (!c.price.get().has_value() && static_cast<char>(c.display.get().value()) != 'N') {
                    auto mtbt_order_cancellation_market = sim::to_mtbt_order_cancellation_market(c);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_cancellation_market), sizeof mtbt_order_cancellation_market);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_eliminated_message& e) {
                // order_eliminated_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(e.display.get().value()) == 'Y' && e.price.get().has_value()) {
                    auto mtbt_order_elimination = sim::to_mtbt_order_elimination(e);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_elimination), sizeof mtbt_order_elimination);
                }
                if (!e.price.get().has_value() && static_cast<char>(e.display.get().value()) != 'N') {
                    auto mtbt_order_elimination_market = sim::to_mtbt_order_elimination_market(e);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_elimination_market), sizeof mtbt_order_elimination_market);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_replaced_message& w) {
                // order_replaced_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(w.display.get().value()) == 'Y' && w.price.get().has_value()) {
                    auto mtbt_order_modification = sim::to_mtbt_order_modification(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_modification), sizeof mtbt_order_modification);
                }
                if (!w.price.get().has_value() && static_cast<char>(w.display.get().value()) != 'N') {
                    auto mtbt_order_modification_market = sim::to_mtbt_order_modification_market(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_modification_market), sizeof mtbt_order_modification_market);
                }
                if (w.trigger_price.get().value() != 0) {
                    auto mtbt_order_withheld = sim::to_mtbt_order_withheld(w);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_order_withheld), sizeof mtbt_order_withheld);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::trade_broken_message& x) {
                // trade_broken_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                if (static_cast<char>(x.aggressor_side.get().value()) == 'B' && static_cast<char>(x.auction.get().value()) != 'O') {
                    auto mtbt_trade_cancel_buy_aggressor = sim::to_mtbt_trade_cancel_buy_aggressor(x);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_buy_aggressor), sizeof mtbt_trade_cancel_buy_aggressor);
                }
                if (static_cast<char>(x.aggressor_side.get().value()) == 'S' && static_cast<char>(x.auction.get().value()) != 'O') {
                    auto mtbt_trade_cancel_sell_aggressor = sim::to_mtbt_trade_cancel_sell_aggressor(x);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_sell_aggressor), sizeof mtbt_trade_cancel_sell_aggressor);
                }
                if (static_cast<char>(x.auction.get().value()) == 'O') {
                    auto mtbt_trade_cancel_pre_open = sim::to_mtbt_trade_cancel_pre_open(x);
                    mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                    sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                    sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_trade_cancel_pre_open), sizeof mtbt_trade_cancel_pre_open);
                }
                mtbt.flush();
            },
            [&](const sim::ipc_ns::order_published_message& o) {
                // order_published_message -> the feeds its transforms declare (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
                auto mtbt_new_order = sim::to_mtbt_new_order(o);
                mtbt.publish_message(reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                sim::write_blocking(to_recovery, reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                sim::write_blocking(to_snapshot, reinterpret_cast<const char*>(&mtbt_new_order), sizeof mtbt_new_order);
                mtbt.flush();
            });

        std::printf("nse-mtbt: publishing line Source1 to %s:%u\n", cfg.mtbt_feed_source1.host.c_str(), (unsigned)cfg.mtbt_feed_source1.port);
        std::printf("nse-mtbt: publishing line Source2 to %s:%u\n", cfg.mtbt_feed_source2.host.c_str(), (unsigned)cfg.mtbt_feed_source2.port);

        std::uint64_t handled = 0;
        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nse-mtbt");
        auto finished = [&] {
            return to_mtbt.finished(true)
                && to_recovery.flushed()
                && to_snapshot.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_mtbt.read([&](std::string_view message) { mtbt_events.on_message(message); ++handled; }) || worked;
            to_recovery.deliver();
            to_snapshot.deliver();
            mtbt.idle();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_mtbt.gaps() > 0) std::printf("nse-mtbt: %llu gap(s) on engine -> mtbt — messages were lost\n", (unsigned long long)to_mtbt.gaps());
        std::printf("nse-mtbt: stopped — %llu events read, %llu messages published\n",
                    (unsigned long long)handled, (unsigned long long)(mtbt.next_seq() - 1));

        return 0;
    }
};

}  // namespace program
