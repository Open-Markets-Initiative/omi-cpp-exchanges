#pragma once

// Generated Nasdaq Stock Market Production order-entry gateway — one component, one process.
// 
// The sessions it serves and the orders it admits are the same ones the single binary
// serves; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/orderentry/fix/Gateway.hpp"
#include "protocols/ipc/IpcBus.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SocketLink.hpp"
#include "net/Network.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <map>
#include <memory>
#include <string_view>
#include <thread>

#include "Settings.hpp"

namespace program {

// Interrupted by the launcher stopping the venue; the handler only asks.
inline std::atomic<bool> running{true};
inline void on_interrupt(int) { running.store(false, std::memory_order_release); }

// Called by main.cpp before anything else: a signal only asks the run to stop.
inline void stop_on_signals() {
    // A client hanging up must not kill the venue.
    std::signal(SIGPIPE, SIG_IGN);
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The gateway's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket to_clients_gatewayfixtaker("outbound -> gatewayfixtaker", sim::IpcSocket::End::Reads, cfg.to_clients_gatewayfixtaker_link.host, cfg.to_clients_gatewayfixtaker_link.port);
        sim::MessageSocket from_fixtaker("fixtaker -> gatewayfixtaker", sim::MessageSocket::End::Reads, cfg.from_fixtaker_link.host, cfg.from_fixtaker_link.port);
        sim::IpcSocket to_sequencera_gatewayfixtaker("gatewayfixtaker -> sequencera", sim::IpcSocket::End::Writes, cfg.to_sequencera_gatewayfixtaker_link.host, cfg.to_sequencera_gatewayfixtaker_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixtaker("gatewayfixtaker -> sequencerb", sim::IpcSocket::End::Writes, cfg.to_sequencerb_gatewayfixtaker_link.host, cfg.to_sequencerb_gatewayfixtaker_link.port);
        sim::MessageSocket to_fixtaker("gatewayfixtaker -> fixtaker", sim::MessageSocket::End::Writes, cfg.to_fixtaker_link.host, cfg.to_fixtaker_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // FixTaker's gateway: each client's session reaches the engine as framed Ipc messages.
        // Each order goes to the engine that trades its instrument, as the instrument store said it.
        sim::Routes gatewayfixtaker_routes;
        bool gatewayfixtaker_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayfixtaker_emit = [&](const char* b, std::size_t n) {
            if (gatewayfixtaker_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (gatewayfixtaker_routes.engine_of(std::string_view(b, n))) {
                case 1: sim::routes::carry<sim::routes::complete_fix_gateway_inbound_sequencer>(to_sequencera_gatewayfixtaker, b, n); break;
                case 2: sim::routes::carry<sim::routes::complete_fix_gateway_inbound_sequencer>(to_sequencerb_gatewayfixtaker, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no engine was heard to trade\n"); break;
            }
        };
        sim::orderentry::fix::Gateway<decltype(gatewayfixtaker_emit)> gatewayfixtaker(gatewayfixtaker_emit, 8, 8);
        const int gatewayfixtaker_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayfixtaker.backlog(static_cast<std::size_t>(gatewayfixtaker_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayfixtaker: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayfixtaker_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayfixtaker_backlog / 2);
        gatewayfixtaker.allow("FIXTKR", "fixtkr0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayfixtaker_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayfixtaker.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayfixtaker.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayfixtaker.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayfixtaker.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayfixtaker.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayfixtaker.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayfixtaker.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayfixtaker.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayfixtaker.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayfixtaker.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayfixtaker.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayfixtaker.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayfixtaker.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayfixtaker_take = [&](std::string_view message) { gatewayfixtaker_routes.heard(message); gatewayfixtaker_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        gatewayfixtaker.journal(cfg.restart_inputs + ".gatewayfixtaker", gatewayfixtaker_quiet, gatewayfixtaker_take);

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto fixtaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_fixtaker, b, n); };
        std::size_t fixtaker_client = gatewayfixtaker.connect(fixtaker_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayfixtaker_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewayfixtaker: order entry on %s:%u, 1 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixtaker_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-gatewayfixtaker");
        auto finished = [&] {
            return to_clients_gatewayfixtaker.finished(false)
                && from_fixtaker.finished(false)
                && to_sequencera_gatewayfixtaker.flushed()
                && to_sequencerb_gatewayfixtaker.flushed()
                && to_fixtaker.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewayfixtaker.read([&](std::string_view message) { gatewayfixtaker.take_event(message, gatewayfixtaker_take); }) || worked;
            worked = from_fixtaker.read([&](std::string_view bytes) { gatewayfixtaker.on_bytes(fixtaker_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayfixtaker.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayfixtaker.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayfixtaker.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayfixtaker.tick();
            if (gatewayfixtaker.ended(fixtaker_client)) {
                gatewayfixtaker.disconnect(fixtaker_client);
                fixtaker_client = gatewayfixtaker.connect(fixtaker_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayfixtaker.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayfixtaker.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencera_gatewayfixtaker.deliver();
            to_sequencerb_gatewayfixtaker.deliver();
            to_fixtaker.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewayfixtaker.gaps() > 0) std::printf("nasdaq-gatewayfixtaker: %llu gap(s) on outbound -> gatewayfixtaker — messages were lost\n", (unsigned long long)to_clients_gatewayfixtaker.gaps());
        if (from_fixtaker.gaps() > 0) std::printf("nasdaq-gatewayfixtaker: %llu gap(s) on fixtaker -> gatewayfixtaker — messages were lost\n", (unsigned long long)from_fixtaker.gaps());
        std::printf("nasdaq-gatewayfixtaker: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewayfixtaker.open_orders());

        return 0;
    }
};

}  // namespace program
