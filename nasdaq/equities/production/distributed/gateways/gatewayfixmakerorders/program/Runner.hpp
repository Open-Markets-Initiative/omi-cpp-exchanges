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
        sim::IpcSocket to_clients_gatewayfixmakerorders("outbound -> gatewayfixmakerorders", sim::IpcSocket::End::Reads, cfg.to_clients_gatewayfixmakerorders_link.host, cfg.to_clients_gatewayfixmakerorders_link.port);
        sim::IpcSocket to_sequencera_gatewayfixmakerorders("gatewayfixmakerorders -> sequencera", sim::IpcSocket::End::Writes, cfg.to_sequencera_gatewayfixmakerorders_link.host, cfg.to_sequencera_gatewayfixmakerorders_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixmakerorders("gatewayfixmakerorders -> sequencerb", sim::IpcSocket::End::Writes, cfg.to_sequencerb_gatewayfixmakerorders_link.host, cfg.to_sequencerb_gatewayfixmakerorders_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // FixMakerOrders's gateway: each client's session reaches the engine as framed Ipc messages.
        // Each order goes to the engine that trades its instrument, as the instrument store said it.
        sim::Routes gatewayfixmakerorders_routes;
        bool gatewayfixmakerorders_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayfixmakerorders_emit = [&](const char* b, std::size_t n) {
            if (gatewayfixmakerorders_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (gatewayfixmakerorders_routes.engine_of(std::string_view(b, n))) {
                case 1: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencera_gatewayfixmakerorders, b, n); break;
                case 2: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencerb_gatewayfixmakerorders, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no engine was heard to trade\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewayfixmakerorders_emit)> gatewayfixmakerorders(gatewayfixmakerorders_emit, 7, 8);
        const int gatewayfixmakerorders_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayfixmakerorders.backlog(static_cast<std::size_t>(gatewayfixmakerorders_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayfixmakerorders: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayfixmakerorders_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayfixmakerorders_backlog / 2);
        gatewayfixmakerorders.allow("TAKER1", "taker10000");
        gatewayfixmakerorders.allow("ASKER1", "asker10000");
        gatewayfixmakerorders.allow("FIXMKR", "fixmkr0000");
        gatewayfixmakerorders.allow("DEFLT1", "deflt10000");
        gatewayfixmakerorders.allow("DEFLT2", "deflt20000");
        gatewayfixmakerorders.allow("FIXETC", "fixetc0000");
        gatewayfixmakerorders.allow("FIXOPT", "fixopt0000");
        gatewayfixmakerorders.allow("FIXRSK", "fixrsk0000");
        gatewayfixmakerorders.routed();   // its clients' orders come over an order router

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayfixmakerorders_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayfixmakerorders.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayfixmakerorders.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayfixmakerorders.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayfixmakerorders.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayfixmakerorders.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayfixmakerorders.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayfixmakerorders.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayfixmakerorders.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayfixmakerorders.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayfixmakerorders.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayfixmakerorders.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayfixmakerorders.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayfixmakerorders.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayfixmakerorders_take = [&](std::string_view message) { gatewayfixmakerorders_routes.heard(message); gatewayfixmakerorders_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        gatewayfixmakerorders.journal(cfg.restart_inputs + ".gatewayfixmakerorders", gatewayfixmakerorders_quiet, gatewayfixmakerorders_take);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayfixmakerorders_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewayfixmakerorders: order entry on %s:%u, 0 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixmakerorders_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-gatewayfixmakerorders");
        auto finished = [&] {
            return to_clients_gatewayfixmakerorders.finished(false)
                && to_sequencera_gatewayfixmakerorders.flushed()
                && to_sequencerb_gatewayfixmakerorders.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewayfixmakerorders.read([&](std::string_view message) { gatewayfixmakerorders.take_event(message, gatewayfixmakerorders_take); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayfixmakerorders.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayfixmakerorders.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayfixmakerorders.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayfixmakerorders.tick();
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayfixmakerorders.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayfixmakerorders.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencera_gatewayfixmakerorders.deliver();
            to_sequencerb_gatewayfixmakerorders.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewayfixmakerorders.gaps() > 0) std::printf("nasdaq-gatewayfixmakerorders: %llu gap(s) on outbound -> gatewayfixmakerorders — messages were lost\n", (unsigned long long)to_clients_gatewayfixmakerorders.gaps());
        std::printf("nasdaq-gatewayfixmakerorders: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewayfixmakerorders.open_orders());

        return 0;
    }
};

}  // namespace program
