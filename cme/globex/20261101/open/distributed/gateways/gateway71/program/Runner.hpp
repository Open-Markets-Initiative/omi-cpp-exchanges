#pragma once

// Generated Cme Globex Open order-entry gateway — one component, one process.
// 
// The sessions it serves and the orders it admits are the same ones the single binary
// serves; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/orderentry/Gateway.hpp"
#include "protocols/ipc/IpcBus.hpp"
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
        sim::IpcSocket to_clients71_gateway71("board71 -> gateway71", sim::IpcSocket::End::Reads, cfg.to_clients71_gateway71_link.host, cfg.to_clients71_gateway71_link.port);
        sim::MessageSocket from_makerbasic71("makerbasic71 -> gateway71", sim::MessageSocket::End::Reads, cfg.from_makerbasic71_link.host, cfg.from_makerbasic71_link.port);
        sim::MessageSocket from_takerbasic71("takerbasic71 -> gateway71", sim::MessageSocket::End::Reads, cfg.from_takerbasic71_link.host, cfg.from_takerbasic71_link.port);
        sim::IpcSocket to_sequencer71_gateway71("gateway71 -> sequencer71", sim::IpcSocket::End::Writes, cfg.to_sequencer71_gateway71_link.host, cfg.to_sequencer71_gateway71_link.port);
        sim::MessageSocket to_makerbasic71("gateway71 -> makerbasic71", sim::MessageSocket::End::Writes, cfg.to_makerbasic71_link.host, cfg.to_makerbasic71_link.port);
        sim::MessageSocket to_takerbasic71("gateway71 -> takerbasic71", sim::MessageSocket::End::Writes, cfg.to_takerbasic71_link.host, cfg.to_takerbasic71_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board71's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway71_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 12: sim::write_blocking(to_sequencer71_gateway71, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway71_emit)> gateway71(gateway71_emit, 13, 22);
        gateway71.allow("TST", "TESTR");
        gateway71.allow("M71", "MAKER");
        gateway71.allow("T71", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway71.reach(12);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway71_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway71.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway71.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway71.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway71.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway71.on_event(j); });

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic71_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic71, b, n); };
        std::size_t makerbasic71_client = gateway71.connect(makerbasic71_reply);
        auto takerbasic71_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic71, b, n); };
        std::size_t takerbasic71_client = gateway71.connect(takerbasic71_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway71_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway71: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway71_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway71");
        auto finished = [&] {
            return to_clients71_gateway71.finished(false)
                && from_makerbasic71.finished(false)
                && from_takerbasic71.finished(false)
                && to_sequencer71_gateway71.flushed()
                && to_makerbasic71.flushed()
                && to_takerbasic71.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients71_gateway71.read([&](std::string_view message) { gateway71_events.on_message(message); }) || worked;
            worked = from_makerbasic71.read([&](std::string_view bytes) { gateway71.on_bytes(makerbasic71_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic71.read([&](std::string_view bytes) { gateway71.on_bytes(takerbasic71_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway71.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway71.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway71.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway71.tick();
            if (gateway71.ended(makerbasic71_client)) {
                gateway71.disconnect(makerbasic71_client);
                makerbasic71_client = gateway71.connect(makerbasic71_reply);
                worked = true;
            }
            if (gateway71.ended(takerbasic71_client)) {
                gateway71.disconnect(takerbasic71_client);
                takerbasic71_client = gateway71.connect(takerbasic71_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway71.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway71.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer71_gateway71.deliver();
            to_makerbasic71.deliver();
            to_takerbasic71.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients71_gateway71.gaps() > 0) std::printf("cme-gateway71: %llu gap(s) on board71 -> gateway71 — messages were lost\n", (unsigned long long)to_clients71_gateway71.gaps());
        if (from_makerbasic71.gaps() > 0) std::printf("cme-gateway71: %llu gap(s) on makerbasic71 -> gateway71 — messages were lost\n", (unsigned long long)from_makerbasic71.gaps());
        if (from_takerbasic71.gaps() > 0) std::printf("cme-gateway71: %llu gap(s) on takerbasic71 -> gateway71 — messages were lost\n", (unsigned long long)from_takerbasic71.gaps());
        std::printf("cme-gateway71: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway71.open_orders());

        return 0;
    }
};

}  // namespace program
