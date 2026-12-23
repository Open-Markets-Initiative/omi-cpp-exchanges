#pragma once

// Generated London Stock Exchange Basic order-entry gateway — one component, one process.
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
        sim::MessageSocket from_ordercache_gateway2("ordercache -> gateway2", sim::MessageSocket::End::Reads, cfg.from_ordercache_gateway2_link.host, cfg.from_ordercache_gateway2_link.port);
        sim::MessageSocket from_takerbasic("takerbasic -> gateway2", sim::MessageSocket::End::Reads, cfg.from_takerbasic_link.host, cfg.from_takerbasic_link.port);
        sim::MessageSocket to_ordercache_gateway2("gateway2 -> ordercache", sim::MessageSocket::End::Writes, cfg.to_ordercache_gateway2_link.host, cfg.to_ordercache_gateway2_link.port);
        sim::MessageSocket to_takerbasic("gateway2 -> takerbasic", sim::MessageSocket::End::Writes, cfg.to_takerbasic_link.host, cfg.to_takerbasic_link.port);

        // pool place 2's gateway: each client's session's requests handed to the order cache, under the user it logged on as.
        auto gateway2_forward = [&](char kind, std::string_view user, std::string_view bytes) {
            const auto framed = sim::orderentry::addressed(kind, user, bytes);
            sim::write_blocking(to_ordercache_gateway2, framed.data(), framed.size());
        };
        sim::orderentry::Gateway<decltype(gateway2_forward)> gateway2(gateway2_forward);
        gateway2.allow("MAKER1", "maker001");
        gateway2.allow("TAKER1", "taker001");
        gateway2.allow("TESTER", "tester01");

        // A session per trader process, against the link that carries it. To the gateway a
        // trader on a link is what a client on a socket is: somewhere to write bytes.
        auto takerbasic_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_takerbasic, b, n); };
        std::size_t takerbasic_client = gateway2.connect(takerbasic_reply);

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gateway2_port);
        std::map<int, std::size_t> sessions;

        std::printf("lseg-gateway2: order entry on %s:%u, 1 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gateway2_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("lseg-gateway2");
        auto finished = [&] {
            return from_ordercache_gateway2.finished(false)
                && from_takerbasic.finished(false)
                && to_ordercache_gateway2.flushed()
                && to_takerbasic.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = from_ordercache_gateway2.read([&](std::string_view message) { gateway2.on_message(message); }) || worked;
            worked = from_takerbasic.read([&](std::string_view bytes) { gateway2.on_bytes(takerbasic_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gateway2.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gateway2.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gateway2.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gateway2.tick();
            if (gateway2.ended(takerbasic_client)) {
                gateway2.disconnect(takerbasic_client);
                takerbasic_client = gateway2.connect(takerbasic_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gateway2.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gateway2.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_ordercache_gateway2.deliver();
            to_takerbasic.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_ordercache_gateway2.gaps() > 0) std::printf("lseg-gateway2: %llu gap(s) on ordercache -> gateway2 — messages were lost\n", (unsigned long long)from_ordercache_gateway2.gaps());
        if (from_takerbasic.gaps() > 0) std::printf("lseg-gateway2: %llu gap(s) on takerbasic -> gateway2 — messages were lost\n", (unsigned long long)from_takerbasic.gaps());
        std::printf("lseg-gateway2: stopped — %zu session(s) open\n", gateway2.sessions());

        return 0;
    }
};

}  // namespace program
