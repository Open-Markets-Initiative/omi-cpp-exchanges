#pragma once

// Generated Nse Futures and Options Production order-entry gateway — one component, one process.
// 
// The sessions it serves and the orders it admits are the same ones the single binary
// serves; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/orderentry/nnfdirect/Gateway.hpp"
#include "protocols/orderentry/nnfdirect/Router.hpp"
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
        sim::IpcSocket to_clients_gatewaynnfdirect("engine -> gatewaynnfdirect", sim::IpcSocket::End::Reads, cfg.to_clients_gatewaynnfdirect_link.host, cfg.to_clients_gatewaynnfdirect_link.port);
        sim::MessageSocket from_directmaker("directmaker -> gatewaynnfdirect", sim::MessageSocket::End::Reads, cfg.from_directmaker_link.host, cfg.from_directmaker_link.port);
        sim::IpcSocket to_sequencer_gatewaynnfdirect("gatewaynnfdirect -> sequencer", sim::IpcSocket::End::Writes, cfg.to_sequencer_gatewaynnfdirect_link.host, cfg.to_sequencer_gatewaynnfdirect_link.port);
        sim::MessageSocket to_directmaker("gatewaynnfdirect -> directmaker", sim::MessageSocket::End::Writes, cfg.to_directmaker_link.host, cfg.to_directmaker_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // Order entry: each client's session reaches the engine as framed Ipc messages.
        auto gatewaynnfdirect_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::nnf_direct_gateway_inbound_sequencer>(to_sequencer_gatewaynnfdirect, b, n);
        };
        sim::orderentry::nnfdirect::Gateway<decltype(gatewaynnfdirect_emit)> gatewaynnfdirect(gatewaynnfdirect_emit, 2, 2);
        gatewaynnfdirect.allow("10001", "maker001");
        gatewaynnfdirect.allow("10002", "taker001");
        gatewaynnfdirect.allow("10003", "direct01");
        gatewaynnfdirect.allow("10011", "limit001");
        gatewaynnfdirect.allow("10012", "limit002");
        gatewaynnfdirect.allow("10013", "close001");
        gatewaynnfdirect.allow("10014", "suspend1");
        gatewaynnfdirect.allow("10015", "client01");
        gatewaynnfdirect.allow("10016", "debar001");
        gatewaynnfdirect.allow("10021", "corpmgr1");
        gatewaynnfdirect.allow("10022", "branch01");
        gatewaynnfdirect.allow("10023", "dealer01");
        gatewaynnfdirect.allow("10024", "dealer02");
        gatewaynnfdirect.allow("10031", "openval1");
        // The boxes it admits: what each signs on with, and the keys its connection is sealed with.
        gatewaynnfdirect.allow_box(1001u, "12345", "SESSKEY1", "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f", "a0a1a2a3a4a5a6a7", 1LL, "b0b1b2b3b4b5b6b7b8b9babb");
        // Served, it numbers orders from those it keeps: the book a venue started again carries on
        // holds the orders it numbered before.
        gatewaynnfdirect.keep(cfg.restart_orders + ".gatewaynnfdirect");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer gatewaynnfdirect_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewaynnfdirect.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewaynnfdirect.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewaynnfdirect.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewaynnfdirect.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewaynnfdirect.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gatewaynnfdirect.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gatewaynnfdirect.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gatewaynnfdirect.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gatewaynnfdirect.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gatewaynnfdirect.on_event(g); });

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto directmaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_directmaker, b, n); };
        std::size_t directmaker_client = gatewaynnfdirect.connect(directmaker_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry_nnfdirect.host, cfg.order_entry_nnfdirect.port);
        std::map<int, std::size_t> sessions;
        // Its gateway router: where a box asks, over Tls, for this gateway and the keys it signs on with.
        sim::orderentry::nnfdirect::Router<decltype(gatewaynnfdirect)> gatewaynnfdirect_router(gatewaynnfdirect, cfg.order_entry_nnfdirect_router_address, cfg.order_entry_nnfdirect.port, cfg.order_entry_nnfdirect_router.host, cfg.order_entry_nnfdirect_router.port, cfg.order_entry_nnfdirect_router_certificate, cfg.order_entry_nnfdirect_router_key);

        std::printf("nse-gatewaynnfdirect: order entry on %s:%u, 1 trader(s) on sockets\n",
                    cfg.order_entry_nnfdirect.host.c_str(), (unsigned)cfg.order_entry_nnfdirect.port);
        std::printf("nse-gatewaynnfdirect: gateway router on %s:%u (Tls)\n", cfg.order_entry_nnfdirect_router.host.c_str(), (unsigned)cfg.order_entry_nnfdirect_router.port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nse-gatewaynnfdirect");
        auto finished = [&] {
            return to_clients_gatewaynnfdirect.finished(false)
                && from_directmaker.finished(false)
                && to_sequencer_gatewaynnfdirect.flushed()
                && to_directmaker.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients_gatewaynnfdirect.read([&](std::string_view message) { gatewaynnfdirect_events.on_message(message); }) || worked;
            worked = from_directmaker.read([&](std::string_view bytes) { gatewaynnfdirect.on_bytes(directmaker_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewaynnfdirect.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewaynnfdirect.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewaynnfdirect.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            worked = gatewaynnfdirect_router.poll() || worked;
            gatewaynnfdirect.tick();
            if (gatewaynnfdirect.ended(directmaker_client)) {
                gatewaynnfdirect.disconnect(directmaker_client);
                directmaker_client = gatewaynnfdirect.connect(directmaker_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewaynnfdirect.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewaynnfdirect.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer_gatewaynnfdirect.deliver();
            to_directmaker.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients_gatewaynnfdirect.gaps() > 0) std::printf("nse-gatewaynnfdirect: %llu gap(s) on engine -> gatewaynnfdirect — messages were lost\n", (unsigned long long)to_clients_gatewaynnfdirect.gaps());
        if (from_directmaker.gaps() > 0) std::printf("nse-gatewaynnfdirect: %llu gap(s) on directmaker -> gatewaynnfdirect — messages were lost\n", (unsigned long long)from_directmaker.gaps());
        std::printf("nse-gatewaynnfdirect: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewaynnfdirect.open_orders());

        return 0;
    }
};

}  // namespace program
