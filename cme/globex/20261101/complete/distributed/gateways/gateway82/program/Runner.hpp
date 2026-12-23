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
        sim::IpcSocket to_clients82_gateway82("board82 -> gateway82", sim::IpcSocket::End::Reads, cfg.to_clients82_gateway82_link.host, cfg.to_clients82_gateway82_link.port);
        sim::MessageSocket from_makerbasic82("makerbasic82 -> gateway82", sim::MessageSocket::End::Reads, cfg.from_makerbasic82_link.host, cfg.from_makerbasic82_link.port);
        sim::MessageSocket from_takerbasic82("takerbasic82 -> gateway82", sim::MessageSocket::End::Reads, cfg.from_takerbasic82_link.host, cfg.from_takerbasic82_link.port);
        sim::IpcSocket to_sequencer82_gateway82("gateway82 -> sequencer82", sim::IpcSocket::End::Writes, cfg.to_sequencer82_gateway82_link.host, cfg.to_sequencer82_gateway82_link.port);
        sim::MessageSocket to_makerbasic82("gateway82 -> makerbasic82", sim::MessageSocket::End::Writes, cfg.to_makerbasic82_link.host, cfg.to_makerbasic82_link.port);
        sim::MessageSocket to_takerbasic82("gateway82 -> takerbasic82", sim::MessageSocket::End::Writes, cfg.to_takerbasic82_link.host, cfg.to_takerbasic82_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board82's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway82_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 3: sim::write_blocking(to_sequencer82_gateway82, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway82_emit)> gateway82(gateway82_emit, 4, 22);
        gateway82.allow("TST", "TESTR");
        gateway82.allow("M82", "MAKER");
        gateway82.allow("T82", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway82.reach(3);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway82_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway82.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway82.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway82.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway82.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway82.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic82_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic82, b, n); };
        std::size_t makerbasic82_client = gateway82.connect(makerbasic82_reply);
        auto takerbasic82_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic82, b, n); };
        std::size_t takerbasic82_client = gateway82.connect(takerbasic82_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway82_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway82: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway82_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway82");
        auto finished = [&] {
            return to_clients82_gateway82.finished(false)
                && from_makerbasic82.finished(false)
                && from_takerbasic82.finished(false)
                && to_sequencer82_gateway82.flushed()
                && to_makerbasic82.flushed()
                && to_takerbasic82.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients82_gateway82.read([&](std::string_view message) { gateway82_events.on_message(message); }) || worked;
            worked = from_makerbasic82.read([&](std::string_view bytes) { gateway82.on_bytes(makerbasic82_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic82.read([&](std::string_view bytes) { gateway82.on_bytes(takerbasic82_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway82.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway82.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway82.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway82.tick();
            if (gateway82.ended(makerbasic82_client)) {
                gateway82.disconnect(makerbasic82_client);
                makerbasic82_client = gateway82.connect(makerbasic82_reply);
                worked = true;
            }
            if (gateway82.ended(takerbasic82_client)) {
                gateway82.disconnect(takerbasic82_client);
                takerbasic82_client = gateway82.connect(takerbasic82_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway82.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway82.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer82_gateway82.deliver();
            to_makerbasic82.deliver();
            to_takerbasic82.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients82_gateway82.gaps() > 0) std::printf("cme-gateway82: %llu gap(s) on board82 -> gateway82 — messages were lost\n", (unsigned long long)to_clients82_gateway82.gaps());
        if (from_makerbasic82.gaps() > 0) std::printf("cme-gateway82: %llu gap(s) on makerbasic82 -> gateway82 — messages were lost\n", (unsigned long long)from_makerbasic82.gaps());
        if (from_takerbasic82.gaps() > 0) std::printf("cme-gateway82: %llu gap(s) on takerbasic82 -> gateway82 — messages were lost\n", (unsigned long long)from_takerbasic82.gaps());
        std::printf("cme-gateway82: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway82.open_orders());

        return 0;
    }
};

}  // namespace program
