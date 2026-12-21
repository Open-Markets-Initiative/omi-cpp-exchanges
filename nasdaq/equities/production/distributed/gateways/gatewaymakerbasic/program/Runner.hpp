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
        sim::IpcSocket to_clients_gatewaymakerbasic("outbound -> gatewaymakerbasic", sim::IpcSocket::End::Reads, cfg.to_clients_gatewaymakerbasic_link.host, cfg.to_clients_gatewaymakerbasic_link.port);
        sim::MessageSocket from_makerbasic("makerbasic -> gatewaymakerbasic", sim::MessageSocket::End::Reads, cfg.from_makerbasic_link.host, cfg.from_makerbasic_link.port);
        sim::IpcSocket to_sequencera_gatewaymakerbasic("gatewaymakerbasic -> sequencera", sim::IpcSocket::End::Writes, cfg.to_sequencera_gatewaymakerbasic_link.host, cfg.to_sequencera_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencerb_gatewaymakerbasic("gatewaymakerbasic -> sequencerb", sim::IpcSocket::End::Writes, cfg.to_sequencerb_gatewaymakerbasic_link.host, cfg.to_sequencerb_gatewaymakerbasic_link.port);
        sim::MessageSocket to_makerbasic("gatewaymakerbasic -> makerbasic", sim::MessageSocket::End::Writes, cfg.to_makerbasic_link.host, cfg.to_makerbasic_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // MakerBasic's gateway: each client's session reaches the engine as framed Ipc messages.
        // Each order goes to the engine that trades its instrument, as the instrument store said it.
        sim::Routes gatewaymakerbasic_routes;
        bool gatewaymakerbasic_quiet = false;   // set while it takes its journal in again: what it sends the sequencer then was sent before
        auto gatewaymakerbasic_emit = [&](const char* b, std::size_t n) {
            if (gatewaymakerbasic_quiet) return;   // the sequencer's journal holds it
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (gatewaymakerbasic_routes.engine_of(std::string_view(b, n))) {
                case 1: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencera_gatewaymakerbasic, b, n); break;
                case 2: sim::routes::carry<sim::routes::complete_ouch_gateway_inbound_sequencer>(to_sequencerb_gatewaymakerbasic, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no engine was heard to trade\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewaymakerbasic_emit)> gatewaymakerbasic(gatewaymakerbasic_emit, 1, 8);
        const int gatewaymakerbasic_backlog = cfg.backlog_limit > 0 ? cfg.backlog_limit : 10000;   // its backlog rule: the declared limit, or the [backlog] limit over it
        gatewaymakerbasic.backlog(static_cast<std::size_t>(gatewaymakerbasic_backlog), [] { return sim::backlog(); });
        std::printf("nasdaq-gatewaymakerbasic: backlog limit %d messages (%s), busy past it, admitting again under %d\n", gatewaymakerbasic_backlog, cfg.backlog_limit > 0 ? "[backlog] limit" : "declared", gatewaymakerbasic_backlog / 2);
        gatewaymakerbasic.allow("MAKER1", "maker10000");
        gatewaymakerbasic.allow("DEFLT1", "deflt10000");
        gatewaymakerbasic.allow("DEFLT2", "deflt20000");
        gatewaymakerbasic.allow("RISKST", "riskst0000");
        gatewaymakerbasic.allow("RSTRCT", "rstrct0000");
        gatewaymakerbasic.allow("RATEDP", "ratedp0000");
        gatewaymakerbasic.allow("KILLSW", "killsw0000");
        gatewaymakerbasic.allow("GROSSX", "grossx0000");
        gatewaymakerbasic.allow("FATFNG", "fatfng0000");
        gatewaymakerbasic.allow("LOCREQ", "locreq0000");
        gatewaymakerbasic.allow("OUCETC", "oucetc0000");
        gatewaymakerbasic.allow("HALTCX", "haltcx0000");
        gatewaymakerbasic.allow("MELOBY", "meloby0000");
        gatewaymakerbasic.allow("MELOSL", "melosl0000");
        gatewaymakerbasic.allow("MELOPG", "melopg0000");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaymakerbasic_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaymakerbasic.on_event(t); },
            [&](const sim::ipc_ns::order_rested_message& o) { gatewaymakerbasic.on_event(o); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaymakerbasic.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaymakerbasic.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaymakerbasic.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaymakerbasic.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaymakerbasic.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaymakerbasic.on_event(w); },
            [&](const sim::ipc_ns::order_reduced_message& y) { gatewaymakerbasic.on_event(y); },
            [&](const sim::ipc_ns::cancel_pending_message& g) { gatewaymakerbasic.on_event(g); },
            [&](const sim::ipc_ns::reduce_refused_message& z) { gatewaymakerbasic.on_event(z); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaymakerbasic.on_event(x); },
            [&](const sim::ipc_ns::instrument_message& l) { gatewaymakerbasic.on_event(l); });

        // What it does with an engine event, as it takes it and as it takes its journal in again.
        auto gatewaymakerbasic_take = [&](std::string_view message) { gatewaymakerbasic_routes.heard(message); gatewaymakerbasic_events.on_message(message); };
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds -
        // its connections, its clients' bytes, their ends and the engine's events, each at the time it took it - so
        // it holds the day's orders and answers its clients as it did. Nothing it sends the sequencer is sent again.
        gatewaymakerbasic.journal(cfg.restart_inputs + ".gatewaymakerbasic", gatewaymakerbasic_quiet, gatewaymakerbasic_take);

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); };
        std::size_t makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewaymakerbasic_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewaymakerbasic: order entry on %s:%u, 1 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewaymakerbasic_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-gatewaymakerbasic");
        auto finished = [&] {
            return to_clients_gatewaymakerbasic.finished(false)
                && from_makerbasic.finished(false)
                && to_sequencera_gatewaymakerbasic.flushed()
                && to_sequencerb_gatewaymakerbasic.flushed()
                && to_makerbasic.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewaymakerbasic.read([&](std::string_view message) { gatewaymakerbasic.take_event(message, gatewaymakerbasic_take); }) || worked;
            worked = from_makerbasic.read([&](std::string_view bytes) { gatewaymakerbasic.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewaymakerbasic.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewaymakerbasic.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewaymakerbasic.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewaymakerbasic.tick();
            if (gatewaymakerbasic.ended(makerbasic_client)) {
                gatewaymakerbasic.disconnect(makerbasic_client);
                makerbasic_client = gatewaymakerbasic.connect(makerbasic_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewaymakerbasic.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewaymakerbasic.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencera_gatewaymakerbasic.deliver();
            to_sequencerb_gatewaymakerbasic.deliver();
            to_makerbasic.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-gatewaymakerbasic: %llu gap(s) on outbound -> gatewaymakerbasic — messages were lost\n", (unsigned long long)to_clients_gatewaymakerbasic.gaps());
        if (from_makerbasic.gaps() > 0) std::printf("nasdaq-gatewaymakerbasic: %llu gap(s) on makerbasic -> gatewaymakerbasic — messages were lost\n", (unsigned long long)from_makerbasic.gaps());
        std::printf("nasdaq-gatewaymakerbasic: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewaymakerbasic.open_orders());

        return 0;
    }
};

}  // namespace program
