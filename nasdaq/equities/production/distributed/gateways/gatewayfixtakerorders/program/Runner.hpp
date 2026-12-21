#pragma once

// Generated Nasdaq Stock Market Production order-entry gateway — one component, one process.
// 
// The sessions it serves and the orders it admits are the same ones the single binary
// serves; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/orderentry/Gateway.hpp"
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
        sim::IpcSocket to_clients_gatewayfixtakerorders("outbound -> gatewayfixtakerorders", sim::IpcSocket::End::Reads, cfg.to_clients_gatewayfixtakerorders_link.host, cfg.to_clients_gatewayfixtakerorders_link.port);
        sim::IpcSocket to_sequencera_gatewayfixtakerorders("gatewayfixtakerorders -> sequencera", sim::IpcSocket::End::Writes, cfg.to_sequencera_gatewayfixtakerorders_link.host, cfg.to_sequencera_gatewayfixtakerorders_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixtakerorders("gatewayfixtakerorders -> sequencerb", sim::IpcSocket::End::Writes, cfg.to_sequencerb_gatewayfixtakerorders_link.host, cfg.to_sequencerb_gatewayfixtakerorders_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // FixTakerOrders's gateway: each client's session reaches the engine as framed Ipc messages.
        // Each order goes to the engine that trades its instrument, as the instrument store said it.
        sim::Routes gatewayfixtakerorders_routes;
        bool gatewayfixtakerorders_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayfixtakerorders_emit = [&](const char* b, std::size_t n) {
            if (gatewayfixtakerorders_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (gatewayfixtakerorders_routes.engine_of(std::string_view(b, n))) {
                case 1: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencera_gatewayfixtakerorders, b, n); break;
                case 2: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencerb_gatewayfixtakerorders, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no engine was heard to trade\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewayfixtakerorders_emit)> gatewayfixtakerorders(gatewayfixtakerorders_emit, 8, 8);
        const int gatewayfixtakerorders_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayfixtakerorders.backlog(static_cast<std::size_t>(gatewayfixtakerorders_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayfixtakerorders: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayfixtakerorders_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayfixtakerorders_backlog / 2);
        gatewayfixtakerorders.allow("FIXTKR", "fixtkr0000");
        gatewayfixtakerorders.routed();   // its clients' orders come over an order router

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayfixtakerorders_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayfixtakerorders.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayfixtakerorders.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayfixtakerorders.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayfixtakerorders.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayfixtakerorders.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayfixtakerorders.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayfixtakerorders.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayfixtakerorders.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayfixtakerorders.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayfixtakerorders.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayfixtakerorders.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayfixtakerorders.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayfixtakerorders.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayfixtakerorders_take = [&](std::string_view message) { gatewayfixtakerorders_routes.heard(message); gatewayfixtakerorders_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        gatewayfixtakerorders.journal(cfg.restart_inputs + ".gatewayfixtakerorders", gatewayfixtakerorders_quiet, gatewayfixtakerorders_take);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayfixtakerorders_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewayfixtakerorders: order entry on %s:%u, 0 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixtakerorders_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-gatewayfixtakerorders");
        auto finished = [&] {
            return to_clients_gatewayfixtakerorders.finished(false)
                && to_sequencera_gatewayfixtakerorders.flushed()
                && to_sequencerb_gatewayfixtakerorders.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewayfixtakerorders.read([&](std::string_view message) { gatewayfixtakerorders.take_event(message, gatewayfixtakerorders_take); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayfixtakerorders.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayfixtakerorders.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayfixtakerorders.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayfixtakerorders.tick();
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayfixtakerorders.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayfixtakerorders.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencera_gatewayfixtakerorders.deliver();
            to_sequencerb_gatewayfixtakerorders.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewayfixtakerorders.gaps() > 0) std::printf("nasdaq-gatewayfixtakerorders: %llu gap(s) on outbound -> gatewayfixtakerorders — messages were lost\n", (unsigned long long)to_clients_gatewayfixtakerorders.gaps());
        std::printf("nasdaq-gatewayfixtakerorders: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewayfixtakerorders.open_orders());

        return 0;
    }
};

}  // namespace program
