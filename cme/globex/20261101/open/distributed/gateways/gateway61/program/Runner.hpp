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
        sim::IpcSocket to_clients61_gateway61("board61 -> gateway61", sim::IpcSocket::End::Reads, cfg.to_clients61_gateway61_link.host, cfg.to_clients61_gateway61_link.port);
        sim::MessageSocket from_makerbasic61("makerbasic61 -> gateway61", sim::MessageSocket::End::Reads, cfg.from_makerbasic61_link.host, cfg.from_makerbasic61_link.port);
        sim::MessageSocket from_takerbasic61("takerbasic61 -> gateway61", sim::MessageSocket::End::Reads, cfg.from_takerbasic61_link.host, cfg.from_takerbasic61_link.port);
        sim::IpcSocket to_sequencer61_gateway61("gateway61 -> sequencer61", sim::IpcSocket::End::Writes, cfg.to_sequencer61_gateway61_link.host, cfg.to_sequencer61_gateway61_link.port);
        sim::MessageSocket to_makerbasic61("gateway61 -> makerbasic61", sim::MessageSocket::End::Writes, cfg.to_makerbasic61_link.host, cfg.to_makerbasic61_link.port);
        sim::MessageSocket to_takerbasic61("gateway61 -> takerbasic61", sim::MessageSocket::End::Writes, cfg.to_takerbasic61_link.host, cfg.to_takerbasic61_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board61's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway61_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 8: sim::write_blocking(to_sequencer61_gateway61, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway61_emit)> gateway61(gateway61_emit, 9, 22);
        gateway61.allow("TST", "TESTR");
        gateway61.allow("M61", "MAKER");
        gateway61.allow("T61", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway61.reach(8);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway61_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway61.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway61.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway61.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway61.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway61.on_event(j); });

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic61_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic61, b, n); };
        std::size_t makerbasic61_client = gateway61.connect(makerbasic61_reply);
        auto takerbasic61_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic61, b, n); };
        std::size_t takerbasic61_client = gateway61.connect(takerbasic61_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway61_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway61: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway61_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway61");
        auto finished = [&] {
            return to_clients61_gateway61.finished(false)
                && from_makerbasic61.finished(false)
                && from_takerbasic61.finished(false)
                && to_sequencer61_gateway61.flushed()
                && to_makerbasic61.flushed()
                && to_takerbasic61.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients61_gateway61.read([&](std::string_view message) { gateway61_events.on_message(message); }) || worked;
            worked = from_makerbasic61.read([&](std::string_view bytes) { gateway61.on_bytes(makerbasic61_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic61.read([&](std::string_view bytes) { gateway61.on_bytes(takerbasic61_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway61.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway61.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway61.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway61.tick();
            if (gateway61.ended(makerbasic61_client)) {
                gateway61.disconnect(makerbasic61_client);
                makerbasic61_client = gateway61.connect(makerbasic61_reply);
                worked = true;
            }
            if (gateway61.ended(takerbasic61_client)) {
                gateway61.disconnect(takerbasic61_client);
                takerbasic61_client = gateway61.connect(takerbasic61_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway61.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway61.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer61_gateway61.deliver();
            to_makerbasic61.deliver();
            to_takerbasic61.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients61_gateway61.gaps() > 0) std::printf("cme-gateway61: %llu gap(s) on board61 -> gateway61 — messages were lost\n", (unsigned long long)to_clients61_gateway61.gaps());
        if (from_makerbasic61.gaps() > 0) std::printf("cme-gateway61: %llu gap(s) on makerbasic61 -> gateway61 — messages were lost\n", (unsigned long long)from_makerbasic61.gaps());
        if (from_takerbasic61.gaps() > 0) std::printf("cme-gateway61: %llu gap(s) on takerbasic61 -> gateway61 — messages were lost\n", (unsigned long long)from_takerbasic61.gaps());
        std::printf("cme-gateway61: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway61.open_orders());

        return 0;
    }
};

}  // namespace program
