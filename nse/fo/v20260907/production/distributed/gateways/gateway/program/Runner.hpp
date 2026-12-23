#pragma once

// Generated Nse Futures and Options Production order-entry gateway — one component, one process.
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
        sim::IpcSocket to_clients("engine -> gateway", sim::IpcSocket::End::Reads, cfg.to_clients_link.host, cfg.to_clients_link.port);
        sim::MessageSocket from_makerbasic("makerbasic -> gateway", sim::MessageSocket::End::Reads, cfg.from_makerbasic_link.host, cfg.from_makerbasic_link.port);
        sim::MessageSocket from_takerbasic("takerbasic -> gateway", sim::MessageSocket::End::Reads, cfg.from_takerbasic_link.host, cfg.from_takerbasic_link.port);
        sim::IpcSocket to_sequencer("gateway -> sequencer", sim::IpcSocket::End::Writes, cfg.to_sequencer_link.host, cfg.to_sequencer_link.port);
        sim::MessageSocket to_makerbasic("gateway -> makerbasic", sim::MessageSocket::End::Writes, cfg.to_makerbasic_link.host, cfg.to_makerbasic_link.port);
        sim::MessageSocket to_takerbasic("gateway -> takerbasic", sim::MessageSocket::End::Writes, cfg.to_takerbasic_link.host, cfg.to_takerbasic_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // Order entry: each client's session reaches the engine as framed Ipc messages.
        auto gateway_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::nnf_gateway_inbound_sequencer>(to_sequencer, b, n);
        };
        sim::orderentry::Gateway<decltype(gateway_emit)> gateway(gateway_emit, 1, 2);
        gateway.allow("10001", "maker001");
        gateway.allow("10002", "taker001");
        gateway.allow("10003", "direct01");
        gateway.allow("10011", "limit001");
        gateway.allow("10012", "limit002");
        gateway.allow("10013", "close001");
        gateway.allow("10014", "suspend1");
        gateway.allow("10015", "client01");
        gateway.allow("10016", "debar001");
        gateway.allow("10021", "corpmgr1");
        gateway.allow("10022", "branch01");
        gateway.allow("10023", "dealer01");
        gateway.allow("10024", "dealer02");
        gateway.allow("10031", "openval1");
        // Served, it numbers orders from those it keeps: the book a venue started again carries on
        // holds the orders it numbered before.
        gateway.keep(cfg.restart_orders + ".gateway");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcRouteEventServer client_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway.on_event(t); },
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway.on_event(j); },
            [&](const sim::ipc_ns::phase_announced_message& s) { gateway.on_event(s); },
            [&](const sim::ipc_ns::order_replaced_message& w) { gateway.on_event(w); },
            [&](const sim::ipc_ns::cancel_refused_message& k) { gateway.on_event(k); },
            [&](const sim::ipc_ns::trade_broken_message& x) { gateway.on_event(x); },
            [&](const sim::ipc_ns::order_triggered_message& g) { gateway.on_event(g); });

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        const std::size_t makerbasic_client = gateway.connect([&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic, b, n); });
        const std::size_t takerbasic_client = gateway.connect([&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); });

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.order_entry.port);
        std::map<int, std::size_t> sessions;

        std::printf("nse-gateway: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.order_entry.port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nse-gateway");
        auto finished = [&] {
            return to_clients.finished(false)
                && from_makerbasic.finished(false)
                && from_takerbasic.finished(false)
                && to_sequencer.flushed()
                && to_makerbasic.flushed()
                && to_takerbasic.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients.read([&](std::string_view message) { client_events.on_message(message); }) || worked;
            worked = from_makerbasic.read([&](std::string_view bytes) { gateway.on_bytes(makerbasic_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic.read([&](std::string_view bytes) { gateway.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            to_sequencer.deliver();
            to_makerbasic.deliver();
            to_takerbasic.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients.gaps() > 0) std::printf("nse-gateway: %llu gap(s) on engine -> gateway — messages were lost\n", (unsigned long long)to_clients.gaps());
        if (from_makerbasic.gaps() > 0) std::printf("nse-gateway: %llu gap(s) on makerbasic -> gateway — messages were lost\n", (unsigned long long)from_makerbasic.gaps());
        if (from_takerbasic.gaps() > 0) std::printf("nse-gateway: %llu gap(s) on takerbasic -> gateway — messages were lost\n", (unsigned long long)from_takerbasic.gaps());
        std::printf("nse-gateway: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway.open_orders());

        return 0;
    }
};

}  // namespace program
