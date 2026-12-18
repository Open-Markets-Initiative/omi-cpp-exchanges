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
        sim::IpcSocket to_clients_gatewayrequests("outbound -> gatewayrequests", sim::IpcSocket::End::Reads, cfg.to_clients_gatewayrequests_link.host, cfg.to_clients_gatewayrequests_link.port);
        sim::MessageSocket from_requests("requests -> gatewayrequests", sim::MessageSocket::End::Reads, cfg.from_requests_link.host, cfg.from_requests_link.port);
        sim::IpcSocket to_sequencera_gatewayrequests("gatewayrequests -> sequencera", sim::IpcSocket::End::Writes, cfg.to_sequencera_gatewayrequests_link.host, cfg.to_sequencera_gatewayrequests_link.port);
        sim::IpcSocket to_sequencerb_gatewayrequests("gatewayrequests -> sequencerb", sim::IpcSocket::End::Writes, cfg.to_sequencerb_gatewayrequests_link.host, cfg.to_sequencerb_gatewayrequests_link.port);
        sim::MessageSocket to_requests("gatewayrequests -> requests", sim::MessageSocket::End::Writes, cfg.to_requests_link.host, cfg.to_requests_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // Requests's gateway: each client's session reaches the engine as framed Ipc messages.
        // Each order goes to the engine that trades its instrument, as the instrument store said it.
        sim::Routes gatewayrequests_routes;
        bool gatewayrequests_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewayrequests_emit = [&](const char* b, std::size_t n) {
            if (gatewayrequests_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (gatewayrequests_routes.engine_of(std::string_view(b, n))) {
                case 1: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencera_gatewayrequests, b, n); break;
                case 2: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencerb_gatewayrequests, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no engine was heard to trade\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewayrequests_emit)> gatewayrequests(gatewayrequests_emit, 4, 8);
        const int gatewayrequests_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewayrequests.backlog(static_cast<std::size_t>(gatewayrequests_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewayrequests: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewayrequests_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewayrequests_backlog / 2);
        gatewayrequests.allow("ASKER1", "asker10000");
        gatewayrequests.allow("TESTER", "tester0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewayrequests_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayrequests.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewayrequests.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayrequests.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayrequests.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayrequests.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayrequests.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewayrequests.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewayrequests.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewayrequests.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewayrequests.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewayrequests.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewayrequests.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewayrequests.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewayrequests_take = [&](std::string_view message) { gatewayrequests_routes.heard(message); gatewayrequests_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        gatewayrequests.journal(cfg.restart_inputs + ".gatewayrequests", gatewayrequests_quiet, gatewayrequests_take);

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto requests_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_requests, b, n); };
        std::size_t requests_client = gatewayrequests.connect(requests_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayrequests_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewayrequests: order entry on %s:%u, 1 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayrequests_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-gatewayrequests");
        auto finished = [&] {
            return to_clients_gatewayrequests.finished(false)
                && from_requests.finished(false)
                && to_sequencera_gatewayrequests.flushed()
                && to_sequencerb_gatewayrequests.flushed()
                && to_requests.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewayrequests.read([&](std::string_view message) { gatewayrequests.take_event(message, gatewayrequests_take); }) || worked;
            worked = from_requests.read([&](std::string_view bytes) { gatewayrequests.on_bytes(requests_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayrequests.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayrequests.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayrequests.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayrequests.tick();
            if (gatewayrequests.ended(requests_client)) {
                gatewayrequests.disconnect(requests_client);
                requests_client = gatewayrequests.connect(requests_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayrequests.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayrequests.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencera_gatewayrequests.deliver();
            to_sequencerb_gatewayrequests.deliver();
            to_requests.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewayrequests.gaps() > 0) std::printf("nasdaq-gatewayrequests: %llu gap(s) on outbound -> gatewayrequests — messages were lost\n", (unsigned long long)to_clients_gatewayrequests.gaps());
        if (from_requests.gaps() > 0) std::printf("nasdaq-gatewayrequests: %llu gap(s) on requests -> gatewayrequests — messages were lost\n", (unsigned long long)from_requests.gaps());
        std::printf("nasdaq-gatewayrequests: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewayrequests.open_orders());

        return 0;
    }
};

}  // namespace program
