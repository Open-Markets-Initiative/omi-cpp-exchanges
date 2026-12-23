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
        sim::IpcSocket to_clients68_gateway68("board68 -> gateway68", sim::IpcSocket::End::Reads, cfg.to_clients68_gateway68_link.host, cfg.to_clients68_gateway68_link.port);
        sim::MessageSocket from_makerbasic68("makerbasic68 -> gateway68", sim::MessageSocket::End::Reads, cfg.from_makerbasic68_link.host, cfg.from_makerbasic68_link.port);
        sim::MessageSocket from_takerbasic68("takerbasic68 -> gateway68", sim::MessageSocket::End::Reads, cfg.from_takerbasic68_link.host, cfg.from_takerbasic68_link.port);
        sim::IpcSocket to_sequencer68_gateway68("gateway68 -> sequencer68", sim::IpcSocket::End::Writes, cfg.to_sequencer68_gateway68_link.host, cfg.to_sequencer68_gateway68_link.port);
        sim::MessageSocket to_makerbasic68("gateway68 -> makerbasic68", sim::MessageSocket::End::Writes, cfg.to_makerbasic68_link.host, cfg.to_makerbasic68_link.port);
        sim::MessageSocket to_takerbasic68("gateway68 -> takerbasic68", sim::MessageSocket::End::Writes, cfg.to_takerbasic68_link.host, cfg.to_takerbasic68_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // board68's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gateway68_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 10: sim::write_blocking(to_sequencer68_gateway68, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument of another segment than this gateway's\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gateway68_emit)> gateway68(gateway68_emit, 11, 22);
        gateway68.allow("TST", "TESTR");
        gateway68.allow("M68", "MAKER");
        gateway68.allow("T68", "TAKER");
        // The market segments it reaches: an order for an instrument of another it answers itself.
        gateway68.reach(10);

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gateway68_events(
            [&](const sim::ipc_ns::trade_message& t) { gateway68.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gateway68.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gateway68.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gateway68.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gateway68.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto makerbasic68_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_makerbasic68, b, n); };
        std::size_t makerbasic68_client = gateway68.connect(makerbasic68_reply);
        auto takerbasic68_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic68, b, n); };
        std::size_t takerbasic68_client = gateway68.connect(takerbasic68_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway68_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gateway68: order entry on %s:%u, 2 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway68_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gateway68");
        auto finished = [&] {
            return to_clients68_gateway68.finished(false)
                && from_makerbasic68.finished(false)
                && from_takerbasic68.finished(false)
                && to_sequencer68_gateway68.flushed()
                && to_makerbasic68.flushed()
                && to_takerbasic68.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients68_gateway68.read([&](std::string_view message) { gateway68_events.on_message(message); }) || worked;
            worked = from_makerbasic68.read([&](std::string_view bytes) { gateway68.on_bytes(makerbasic68_client, bytes.data(), bytes.size()); }) || worked;
            worked = from_takerbasic68.read([&](std::string_view bytes) { gateway68.on_bytes(takerbasic68_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway68.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway68.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway68.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway68.tick();
            if (gateway68.ended(makerbasic68_client)) {
                gateway68.disconnect(makerbasic68_client);
                makerbasic68_client = gateway68.connect(makerbasic68_reply);
                worked = true;
            }
            if (gateway68.ended(takerbasic68_client)) {
                gateway68.disconnect(takerbasic68_client);
                takerbasic68_client = gateway68.connect(takerbasic68_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway68.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway68.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer68_gateway68.deliver();
            to_makerbasic68.deliver();
            to_takerbasic68.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients68_gateway68.gaps() > 0) std::printf("cme-gateway68: %llu gap(s) on board68 -> gateway68 — messages were lost\n", (unsigned long long)to_clients68_gateway68.gaps());
        if (from_makerbasic68.gaps() > 0) std::printf("cme-gateway68: %llu gap(s) on makerbasic68 -> gateway68 — messages were lost\n", (unsigned long long)from_makerbasic68.gaps());
        if (from_takerbasic68.gaps() > 0) std::printf("cme-gateway68: %llu gap(s) on takerbasic68 -> gateway68 — messages were lost\n", (unsigned long long)from_takerbasic68.gaps());
        std::printf("cme-gateway68: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gateway68.open_orders());

        return 0;
    }
};

}  // namespace program
