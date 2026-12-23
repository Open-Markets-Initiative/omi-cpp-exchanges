#pragma once

// Generated London Stock Exchange Open order cache — one component, one process.
// 
// The orders it holds and the events it answers are the same ones the single binary's order cache
// holds and answers; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/orderentry/Gateway.hpp"
#include "protocols/ipc/IpcBus.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "protocols/replay/ntgirecovery/RecoveryServer.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SocketLink.hpp"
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
    // A peer hanging up must not kill the venue.
    std::signal(SIGPIPE, SIG_IGN);
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The order cache's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::MessageSocket to_ordercache_gateway1("gateway1 -> ordercache", sim::MessageSocket::End::Reads, cfg.to_ordercache_gateway1_link.host, cfg.to_ordercache_gateway1_link.port);
        sim::MessageSocket to_ordercache_gateway2("gateway2 -> ordercache", sim::MessageSocket::End::Reads, cfg.to_ordercache_gateway2_link.host, cfg.to_ordercache_gateway2_link.port);
        sim::IpcSocket to_clients_ordercache("engine -> ordercache", sim::IpcSocket::End::Reads, cfg.to_clients_ordercache_link.host, cfg.to_clients_ordercache_link.port);
        sim::IpcSocket to_sequencer_ordercache("ordercache -> sequencer", sim::IpcSocket::End::Writes, cfg.to_sequencer_ordercache_link.host, cfg.to_sequencer_ordercache_link.port);
        sim::MessageSocket from_ordercache_gateway1("ordercache -> gateway1", sim::MessageSocket::End::Writes, cfg.from_ordercache_gateway1_link.host, cfg.from_ordercache_gateway1_link.port);
        sim::MessageSocket from_ordercache_gateway2("ordercache -> gateway2", sim::MessageSocket::End::Writes, cfg.from_ordercache_gateway2_link.host, cfg.from_ordercache_gateway2_link.port);
        sim::MessageSocket to_ntgirecovery("ordercache -> ntgirecovery", sim::MessageSocket::End::Writes, cfg.to_ntgirecovery_link.host, cfg.to_ntgirecovery_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // The order cache the pool's 2 gateways share: it holds every order, maps each request a gateway hands it
        // to the engine as framed Ipc messages, hears each engine event once, and hands what it answers to every gateway.
        bool ordercache_quiet = false;   // set while it takes its journal in again: what it says then was said before
        auto ordercache_emit = [&](const char* b, std::size_t n) {
            if (ordercache_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::order_cache_inbound_sequencer>(to_sequencer_ordercache, b, n);
        };
        auto ordercache_tell = [&](std::string_view owner, const char* b, std::size_t n) {
            if (ordercache_quiet) return;   // the sessions it was told to ended with the venue's stop
            const auto framed = sim::orderentry::addressed('A', owner, std::string_view(b, n));
            sim::write_blocking(from_ordercache_gateway1, framed.data(), framed.size());
            sim::write_blocking(from_ordercache_gateway2, framed.data(), framed.size());
        };
        sim::orderentry::OrderCache<decltype(ordercache_emit)> ordercache(ordercache_emit, ordercache_tell);

        // The engine events the order cache answers, on its own thread.
        sim::IpcRouteEventServer ordercache_events(
            [&](const sim::ipc_ns::trade_message& t) { ordercache.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { ordercache.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { ordercache.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { ordercache.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { ordercache.on_event(j); },
            [&](const sim::ipc_ns::order_replaced_message& w) { ordercache.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { ordercache.on_event(k); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto ordercache_take = [&](std::string_view message) { ordercache_events.on_message(message); };

        // NtgiRecovery, the order entry's recovery channel: told each user's logon, each end of a logged-on session, each message it keeps.
        ordercache.recovered([&](char kind, std::string_view user, std::uint64_t partition, std::uint64_t sequence, const char* bytes, std::size_t length) {
            const auto framed = sim::replay::ntgirecovery::Server<std::function<void(const char*, std::size_t)>>::notice(kind, user, partition, sequence, bytes, length);
            sim::write_blocking(to_ntgirecovery, framed.data(), framed.size());
        });

        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds - each
        // request a gateway handed it and each engine event, at the time it took it - so it holds the day's orders as it
        // did. Nothing it says to the sequencer or the gateways is said again.
        ordercache.journal(cfg.restart_inputs, ordercache_quiet, ordercache_take);

        std::printf("lseg-ordercache: the order cache of the pool's 2 gateways, on sockets\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("lseg-ordercache");
        auto finished = [&] {
            return to_ordercache_gateway1.finished(false)
                && to_ordercache_gateway2.finished(false)
                && to_clients_ordercache.finished(false)
                && to_sequencer_ordercache.flushed()
                && from_ordercache_gateway1.flushed()
                && from_ordercache_gateway2.flushed()
                && to_ntgirecovery.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_ordercache.read([&](std::string_view message) { ordercache.take_event(message, ordercache_take); }) || worked;
            worked = to_ordercache_gateway1.read([&](std::string_view message) { ordercache.on_message(message); }) || worked;
            worked = to_ordercache_gateway2.read([&](std::string_view message) { ordercache.on_message(message); }) || worked;
            to_sequencer_ordercache.deliver();
            from_ordercache_gateway1.deliver();
            from_ordercache_gateway2.deliver();
            to_ntgirecovery.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_ordercache_gateway1.gaps() > 0) std::printf("lseg-ordercache: %llu gap(s) on gateway1 -> ordercache — messages were lost\n", (unsigned long long)to_ordercache_gateway1.gaps());
        if (to_ordercache_gateway2.gaps() > 0) std::printf("lseg-ordercache: %llu gap(s) on gateway2 -> ordercache — messages were lost\n", (unsigned long long)to_ordercache_gateway2.gaps());
        if (to_clients_ordercache.gaps() > 0) std::printf("lseg-ordercache: %llu gap(s) on engine -> ordercache — messages were lost\n", (unsigned long long)to_clients_ordercache.gaps());
        std::printf("lseg-ordercache: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), ordercache.open_orders());

        return 0;
    }
};

}  // namespace program
