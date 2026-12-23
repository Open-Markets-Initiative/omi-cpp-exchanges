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
        sim::IpcSocket to_clients78_gateway78("board78 -> gateway78", sim::IpcSocket::End::Reads, cfg.to_clients78_gateway78_link.host, cfg.to_clients78_gateway78_link.port);
        sim::MessageSocket from_makerbasic78("makerbasic78 -> gateway78", sim::MessageSocket::End::Reads, cfg.from_makerbasic78_link.host, cfg.from_makerbasic78_link.port);
        sim::MessageSocket from_takerbasic78("takerbasic78 -> gateway78", sim::MessageSocket::End::Reads, cfg.from_takerbasic78_link.host, cfg.from_takerbasic78_link.port);
        sim::IpcSocket to_sequencer78_gateway78("gateway78 -> sequencer78", sim::IpcSocket::End::Writes, cfg.to_sequencer78_gateway78_link.host, cfg.to_sequencer78_gateway78_link.port);
        sim::MessageSocket to_makerbasic78("gateway78 -> makerbasic78", sim::MessageSocket::End::Writes, cfg.to_makerbasic78_link.host, cfg.to_makerbasic78_link.port);
        sim::MessageSocket to_takerbasic78("gateway78 -> takerbasic78", sim::MessageSocket::End::Writes, cfg.to_takerbasic78_link.host, cfg.to_takerbasic78_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board78's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway78_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 16: sim::write_blocking(to_sequencer78_gateway78, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway78_emit)> gateway78(gateway78_emit, 17, 22);
        gateway78.allow("TST", "TESTR");
        gateway78.allow("M78", "MAKER");
        gateway78.allow("T78", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway78.reach(16);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway78_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway78.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway78.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway78.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway78.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway78.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic78_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic78, b, n); };
        std::size_t makerbasic78_client = gateway78.connect(makerbasic78_reply);
        auto takerbasic78_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic78, b, n); };
        std::size_t takerbasic78_client = gateway78.connect(takerbasic78_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway78_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway78: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway78_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway78");
        auto finished = [&] {
            return to_clients78_gateway78.finished(false)
                && from_makerbasic78.finished(false)
                && from_takerbasic78.finished(false)
                && to_sequencer78_gateway78.flushed()
                && to_makerbasic78.flushed()
                && to_takerbasic78.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients78_gateway78.read([&](std::string_view message) { gateway78_events.on_message(message); }) || worked;
            worked = from_makerbasic78.read([&](std::string_view bytes) { gateway78.on_bytes(makerbasic78_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic78.read([&](std::string_view bytes) { gateway78.on_bytes(takerbasic78_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway78.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway78.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway78.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway78.tick();
            if (gateway78.ended(makerbasic78_client)) {
                gateway78.disconnect(makerbasic78_client);
                makerbasic78_client = gateway78.connect(makerbasic78_reply);
                worked = true;
            }
            if (gateway78.ended(takerbasic78_client)) {
                gateway78.disconnect(takerbasic78_client);
                takerbasic78_client = gateway78.connect(takerbasic78_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway78.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway78.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer78_gateway78.deliver();
            to_makerbasic78.deliver();
            to_takerbasic78.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients78_gateway78.gaps() > 0) std::printf("cme-gateway78: %llu gap(s) on board78 -> gateway78 — messages were lost\n", (unsigned long long)to_clients78_gateway78.gaps());
        if (from_makerbasic78.gaps() > 0) std::printf("cme-gateway78: %llu gap(s) on makerbasic78 -> gateway78 — messages were lost\n", (unsigned long long)from_makerbasic78.gaps());
        if (from_takerbasic78.gaps() > 0) std::printf("cme-gateway78: %llu gap(s) on takerbasic78 -> gateway78 — messages were lost\n", (unsigned long long)from_takerbasic78.gaps());
        std::printf("cme-gateway78: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway78.open_orders());

        return 0;
    }
};

}  // namespace program
