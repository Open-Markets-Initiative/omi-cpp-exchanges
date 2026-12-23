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
        sim::IpcSocket to_clients88_gateway88("board88 -> gateway88", sim::IpcSocket::End::Reads, cfg.to_clients88_gateway88_link.host, cfg.to_clients88_gateway88_link.port);
        sim::MessageSocket from_makerbasic88("makerbasic88 -> gateway88", sim::MessageSocket::End::Reads, cfg.from_makerbasic88_link.host, cfg.from_makerbasic88_link.port);
        sim::MessageSocket from_takerbasic88("takerbasic88 -> gateway88", sim::MessageSocket::End::Reads, cfg.from_takerbasic88_link.host, cfg.from_takerbasic88_link.port);
        sim::IpcSocket to_sequencer88_gateway88("gateway88 -> sequencer88", sim::IpcSocket::End::Writes, cfg.to_sequencer88_gateway88_link.host, cfg.to_sequencer88_gateway88_link.port);
        sim::MessageSocket to_makerbasic88("gateway88 -> makerbasic88", sim::MessageSocket::End::Writes, cfg.to_makerbasic88_link.host, cfg.to_makerbasic88_link.port);
        sim::MessageSocket to_takerbasic88("gateway88 -> takerbasic88", sim::MessageSocket::End::Writes, cfg.to_takerbasic88_link.host, cfg.to_takerbasic88_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board88's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway88_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 19: sim::write_blocking(to_sequencer88_gateway88, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway88_emit)> gateway88(gateway88_emit, 20, 22);
        gateway88.allow("TST", "TESTR");
        gateway88.allow("M88", "MAKER");
        gateway88.allow("T88", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway88.reach(19);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway88_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway88.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway88.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway88.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway88.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway88.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic88_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic88, b, n); };
        std::size_t makerbasic88_client = gateway88.connect(makerbasic88_reply);
        auto takerbasic88_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic88, b, n); };
        std::size_t takerbasic88_client = gateway88.connect(takerbasic88_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway88_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway88: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway88_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway88");
        auto finished = [&] {
            return to_clients88_gateway88.finished(false)
                && from_makerbasic88.finished(false)
                && from_takerbasic88.finished(false)
                && to_sequencer88_gateway88.flushed()
                && to_makerbasic88.flushed()
                && to_takerbasic88.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients88_gateway88.read([&](std::string_view message) { gateway88_events.on_message(message); }) || worked;
            worked = from_makerbasic88.read([&](std::string_view bytes) { gateway88.on_bytes(makerbasic88_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic88.read([&](std::string_view bytes) { gateway88.on_bytes(takerbasic88_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway88.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway88.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway88.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway88.tick();
            if (gateway88.ended(makerbasic88_client)) {
                gateway88.disconnect(makerbasic88_client);
                makerbasic88_client = gateway88.connect(makerbasic88_reply);
                worked = true;
            }
            if (gateway88.ended(takerbasic88_client)) {
                gateway88.disconnect(takerbasic88_client);
                takerbasic88_client = gateway88.connect(takerbasic88_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway88.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway88.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer88_gateway88.deliver();
            to_makerbasic88.deliver();
            to_takerbasic88.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients88_gateway88.gaps() > 0) std::printf("cme-gateway88: %llu gap(s) on board88 -> gateway88 — messages were lost\n", (unsigned long long)to_clients88_gateway88.gaps());
        if (from_makerbasic88.gaps() > 0) std::printf("cme-gateway88: %llu gap(s) on makerbasic88 -> gateway88 — messages were lost\n", (unsigned long long)from_makerbasic88.gaps());
        if (from_takerbasic88.gaps() > 0) std::printf("cme-gateway88: %llu gap(s) on takerbasic88 -> gateway88 — messages were lost\n", (unsigned long long)from_takerbasic88.gaps());
        std::printf("cme-gateway88: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway88.open_orders());

        return 0;
    }
};

}  // namespace program
