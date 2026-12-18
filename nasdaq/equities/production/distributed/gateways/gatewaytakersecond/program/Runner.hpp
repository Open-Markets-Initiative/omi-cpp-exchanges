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
        sim::IpcSocket to_clients_gatewaytakersecond("outbound -> gatewaytakersecond", sim::IpcSocket::End::Reads, cfg.to_clients_gatewaytakersecond_link.host, cfg.to_clients_gatewaytakersecond_link.port);
        sim::MessageSocket from_takersecond("takersecond -> gatewaytakersecond", sim::MessageSocket::End::Reads, cfg.from_takersecond_link.host, cfg.from_takersecond_link.port);
        sim::IpcSocket to_sequencera_gatewaytakersecond("gatewaytakersecond -> sequencera", sim::IpcSocket::End::Writes, cfg.to_sequencera_gatewaytakersecond_link.host, cfg.to_sequencera_gatewaytakersecond_link.port);
        sim::IpcSocket to_sequencerb_gatewaytakersecond("gatewaytakersecond -> sequencerb", sim::IpcSocket::End::Writes, cfg.to_sequencerb_gatewaytakersecond_link.host, cfg.to_sequencerb_gatewaytakersecond_link.port);
        sim::MessageSocket to_takersecond("gatewaytakersecond -> takersecond", sim::MessageSocket::End::Writes, cfg.to_takersecond_link.host, cfg.to_takersecond_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // TakerSecond's gateway: each client's session reaches the engine as framed Ipc messages.
        // Each order goes to the engine that trades its instrument, as the instrument store said it.
        sim::Routes gatewaytakersecond_routes;
        bool gatewaytakersecond_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewaytakersecond_emit = [&](const char* b, std::size_t n) {
            if (gatewaytakersecond_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (gatewaytakersecond_routes.engine_of(std::string_view(b, n))) {
                case 1: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencera_gatewaytakersecond, b, n); break;
                case 2: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencerb_gatewaytakersecond, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no engine was heard to trade\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewaytakersecond_emit)> gatewaytakersecond(gatewaytakersecond_emit, 6, 8);
        const int gatewaytakersecond_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaytakersecond.backlog(static_cast<std::size_t>(gatewaytakersecond_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewaytakersecond: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaytakersecond_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaytakersecond_backlog / 2);
        gatewaytakersecond.allow("TAKER2", "taker20000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaytakersecond_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaytakersecond.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaytakersecond.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaytakersecond.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaytakersecond.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaytakersecond.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaytakersecond.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaytakersecond.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaytakersecond.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaytakersecond.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaytakersecond.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaytakersecond.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaytakersecond.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaytakersecond.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewaytakersecond_take = [&](std::string_view message) { gatewaytakersecond_routes.heard(message); gatewaytakersecond_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        gatewaytakersecond.journal(cfg.restart_inputs + ".gatewaytakersecond", gatewaytakersecond_quiet, gatewaytakersecond_take);

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto takersecond_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takersecond, b, n); };
        std::size_t takersecond_client = gatewaytakersecond.connect(takersecond_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewaytakersecond_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewaytakersecond: order entry on %s:%u, 1 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaytakersecond_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-gatewaytakersecond");
        auto finished = [&] {
            return to_clients_gatewaytakersecond.finished(false)
                && from_takersecond.finished(false)
                && to_sequencera_gatewaytakersecond.flushed()
                && to_sequencerb_gatewaytakersecond.flushed()
                && to_takersecond.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewaytakersecond.read([&](std::string_view message) { gatewaytakersecond.take_event(message, gatewaytakersecond_take); }) || worked;
            worked = from_takersecond.read([&](std::string_view bytes) { gatewaytakersecond.on_bytes(takersecond_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewaytakersecond.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewaytakersecond.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewaytakersecond.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewaytakersecond.tick();
            if (gatewaytakersecond.ended(takersecond_client)) {
                gatewaytakersecond.disconnect(takersecond_client);
                takersecond_client = gatewaytakersecond.connect(takersecond_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewaytakersecond.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewaytakersecond.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencera_gatewaytakersecond.deliver();
            to_sequencerb_gatewaytakersecond.deliver();
            to_takersecond.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewaytakersecond.gaps() > 0) std::printf("nasdaq-gatewaytakersecond: %llu gap(s) on outbound -> gatewaytakersecond — messages were lost\n", (unsigned long long)to_clients_gatewaytakersecond.gaps());
        if (from_takersecond.gaps() > 0) std::printf("nasdaq-gatewaytakersecond: %llu gap(s) on takersecond -> gatewaytakersecond — messages were lost\n", (unsigned long long)from_takersecond.gaps());
        std::printf("nasdaq-gatewaytakersecond: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewaytakersecond.open_orders());

        return 0;
    }
};

}  // namespace program
