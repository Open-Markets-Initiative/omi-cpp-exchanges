#pragma once

// Generated Cme Globex Complete order-entry gateway — one component, one process.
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
        sim::IpcSocket to_clients54_gateway54("board54 -> gateway54", sim::IpcSocket::End::Reads, cfg.to_clients54_gateway54_link.host, cfg.to_clients54_gateway54_link.port);
        sim::MessageSocket from_makerbasic54("makerbasic54 -> gateway54", sim::MessageSocket::End::Reads, cfg.from_makerbasic54_link.host, cfg.from_makerbasic54_link.port);
        sim::MessageSocket from_takerbasic54("takerbasic54 -> gateway54", sim::MessageSocket::End::Reads, cfg.from_takerbasic54_link.host, cfg.from_takerbasic54_link.port);
        sim::IpcSocket to_sequencer54_gateway54("gateway54 -> sequencer54", sim::IpcSocket::End::Writes, cfg.to_sequencer54_gateway54_link.host, cfg.to_sequencer54_gateway54_link.port);
        sim::MessageSocket to_makerbasic54("gateway54 -> makerbasic54", sim::MessageSocket::End::Writes, cfg.to_makerbasic54_link.host, cfg.to_makerbasic54_link.port);
        sim::MessageSocket to_takerbasic54("gateway54 -> takerbasic54", sim::MessageSocket::End::Writes, cfg.to_takerbasic54_link.host, cfg.to_takerbasic54_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board54's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway54_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 1: sim::write_blocking(to_sequencer54_gateway54, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway54_emit)> gateway54(gateway54_emit, 2, 22);
        gateway54.allow("TST", "TESTR");
        gateway54.allow("M54", "MAKER");
        gateway54.allow("T54", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway54.reach(1);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway54_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway54.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway54.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway54.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway54.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway54.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic54_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic54, b, n); };
        std::size_t makerbasic54_client = gateway54.connect(makerbasic54_reply);
        auto takerbasic54_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic54, b, n); };
        std::size_t takerbasic54_client = gateway54.connect(takerbasic54_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway54_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway54: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway54_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway54");
        auto finished = [&] {
            return to_clients54_gateway54.finished(false)
                && from_makerbasic54.finished(false)
                && from_takerbasic54.finished(false)
                && to_sequencer54_gateway54.flushed()
                && to_makerbasic54.flushed()
                && to_takerbasic54.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients54_gateway54.read([&](std::string_view message) { gateway54_events.on_message(message); }) || worked;
            worked = from_makerbasic54.read([&](std::string_view bytes) { gateway54.on_bytes(makerbasic54_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic54.read([&](std::string_view bytes) { gateway54.on_bytes(takerbasic54_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway54.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway54.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway54.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway54.tick();
            if (gateway54.ended(makerbasic54_client)) {
                gateway54.disconnect(makerbasic54_client);
                makerbasic54_client = gateway54.connect(makerbasic54_reply);
                worked = true;
            }
            if (gateway54.ended(takerbasic54_client)) {
                gateway54.disconnect(takerbasic54_client);
                takerbasic54_client = gateway54.connect(takerbasic54_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway54.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway54.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer54_gateway54.deliver();
            to_makerbasic54.deliver();
            to_takerbasic54.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients54_gateway54.gaps() > 0) std::printf("cme-gateway54: %llu gap(s) on board54 -> gateway54 — messages were lost\n", (unsigned long long)to_clients54_gateway54.gaps());
        if (from_makerbasic54.gaps() > 0) std::printf("cme-gateway54: %llu gap(s) on makerbasic54 -> gateway54 — messages were lost\n", (unsigned long long)from_makerbasic54.gaps());
        if (from_takerbasic54.gaps() > 0) std::printf("cme-gateway54: %llu gap(s) on takerbasic54 -> gateway54 — messages were lost\n", (unsigned long long)from_takerbasic54.gaps());
        std::printf("cme-gateway54: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway54.open_orders());

        return 0;
    }
};

}  // namespace program
