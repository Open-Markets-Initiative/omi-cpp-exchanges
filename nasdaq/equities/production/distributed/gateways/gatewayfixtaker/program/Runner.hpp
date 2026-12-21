#pragma once

// Generated Nasdaq Stock Market Production order router — one component, one process.
// 
// Its clients' orders are entered at gatewayfixtakerorders as that gateway's own clients enter theirs: it dials the
// port the gateway listens on, once for each of them, and is linked to nothing else behind it.

#include "protocols/orderentry/fix/Gateway.hpp"
#include "run/SocketLink.hpp"
#include "net/Dialler.hpp"
#include "net/Network.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstddef>
#include <cstdio>
#include <map>
#include <string_view>
#include <thread>

#include "Settings.hpp"

namespace program {

// Interrupted by the launcher stopping the venue; the handler only asks.
inline std::atomic<bool> running{true};
inline void on_interrupt(int) { running.store(false, std::memory_order_release); }

// Called by main.cpp before anything else: a signal only asks the run to stop.
inline void stop_on_signals() {
    // A client hanging up, or the gateway it dials, must not end it.
    std::signal(SIGPIPE, SIG_IGN);
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The router's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::MessageSocket from_fixtaker("fixtaker -> gatewayfixtaker", sim::MessageSocket::End::Reads, cfg.from_fixtaker_link.host, cfg.from_fixtaker_link.port);
        sim::MessageSocket to_fixtaker("gatewayfixtaker -> fixtaker", sim::MessageSocket::End::Writes, cfg.to_fixtaker_link.host, cfg.to_fixtaker_link.port);

        net::TcpDialler gatewayfixtaker_line(cfg.gatewayfixtaker_target, cfg.gatewayfixtakerorders_port);
        // FixTaker's order router: each client's orders entered at gatewayfixtakerorders, as that gateway's own client.
        sim::orderentry::fix::Gateway<> gatewayfixtaker([&](std::size_t client) { return gatewayfixtaker_line.dial(client); }, [&](std::size_t client) { gatewayfixtaker_line.hang(client); }, 2, 2);
        gatewayfixtaker.allow("FIXTKR", "fixtkr0000");
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds: its
        // clients' orders and sessions are as they were, and it asks its target for what it was told since.
        gatewayfixtaker.journal(cfg.restart_inputs + ".gatewayfixtaker");

        auto fixtaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_fixtaker, b, n); };
        std::size_t fixtaker_client = gatewayfixtaker.connect(fixtaker_reply);
        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayfixtaker_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewayfixtaker: order entry on %s:%u, 1 trader(s) on sockets, orders entered at gatewayfixtakerorders on %s:%u\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixtaker_port, cfg.gatewayfixtaker_target.c_str(), (unsigned)cfg.gatewayfixtakerorders_port);

        sim::Stopping stopping("nasdaq-gatewayfixtaker");
        auto finished = [&] {
            return from_fixtaker.finished(false)
                && to_fixtaker.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = gatewayfixtaker_line.poll(gatewayfixtaker);
            worked = from_fixtaker.read([&](std::string_view bytes) { gatewayfixtaker.on_bytes(fixtaker_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayfixtaker.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayfixtaker.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayfixtaker.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayfixtaker.tick();
            if (gatewayfixtaker.ended(fixtaker_client)) {
                gatewayfixtaker.disconnect(fixtaker_client);
                fixtaker_client = gatewayfixtaker.connect(fixtaker_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayfixtaker.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayfixtaker.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_fixtaker.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_fixtaker.gaps() > 0) std::printf("nasdaq-gatewayfixtaker: %llu gap(s) on fixtaker -> gatewayfixtaker — messages were lost\n", (unsigned long long)from_fixtaker.gaps());
        std::printf("nasdaq-gatewayfixtaker: stopped — %zu open order(s)\n", gatewayfixtaker.open_orders());

        return 0;
    }
};

}  // namespace program
