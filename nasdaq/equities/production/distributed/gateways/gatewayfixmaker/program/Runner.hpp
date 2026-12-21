#pragma once

// Generated Nasdaq Stock Market Production order router — one component, one process.
// 
// Its clients' orders are entered at gatewayfixmakerorders as that gateway's own clients enter theirs: it dials the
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
        sim::MessageSocket from_fixmaker("fixmaker -> gatewayfixmaker", sim::MessageSocket::End::Reads, cfg.from_fixmaker_link.host, cfg.from_fixmaker_link.port);
        sim::MessageSocket to_fixmaker("gatewayfixmaker -> fixmaker", sim::MessageSocket::End::Writes, cfg.to_fixmaker_link.host, cfg.to_fixmaker_link.port);

        net::TcpDialler gatewayfixmaker_line(cfg.gatewayfixmaker_target, cfg.gatewayfixmakerorders_port);
        // FixMaker's order router: each client's orders entered at gatewayfixmakerorders, as that gateway's own client.
        sim::orderentry::fix::Gateway<> gatewayfixmaker([&](std::size_t client) { return gatewayfixmaker_line.dial(client); }, [&](std::size_t client) { gatewayfixmaker_line.hang(client); }, 1, 2);
        gatewayfixmaker.allow("TAKER1", "taker10000");
        gatewayfixmaker.allow("ASKER1", "asker10000");
        gatewayfixmaker.allow("FIXMKR", "fixmkr0000");
        gatewayfixmaker.allow("DEFLT1", "deflt10000");
        gatewayfixmaker.allow("DEFLT2", "deflt20000");
        gatewayfixmaker.allow("FIXETC", "fixetc0000");
        gatewayfixmaker.allow("FIXOPT", "fixopt0000");
        gatewayfixmaker.allow("FIXRSK", "fixrsk0000");
        // Served, it keeps a journal of what it takes in, and first takes in again what one already there holds: its
        // clients' orders and sessions are as they were, and it asks its target for what it was told since.
        gatewayfixmaker.journal(cfg.restart_inputs + ".gatewayfixmaker");

        auto fixmaker_reply = [&](const char* b, std::size_t n) { sim::write_blocking(to_fixmaker, b, n); };
        std::size_t fixmaker_client = gatewayfixmaker.connect(fixmaker_reply);
        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayfixmaker_port);
        std::map<int, std::size_t> sessions;

        std::printf("nasdaq-gatewayfixmaker: order entry on %s:%u, 1 trader(s) on sockets, orders entered at gatewayfixmakerorders on %s:%u\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayfixmaker_port, cfg.gatewayfixmaker_target.c_str(), (unsigned)cfg.gatewayfixmakerorders_port);

        sim::Stopping stopping("nasdaq-gatewayfixmaker");
        auto finished = [&] {
            return from_fixmaker.finished(false)
                && to_fixmaker.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = gatewayfixmaker_line.poll(gatewayfixmaker);
            worked = from_fixmaker.read([&](std::string_view bytes) { gatewayfixmaker.on_bytes(fixmaker_client, bytes.data(), bytes.size()); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayfixmaker.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayfixmaker.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayfixmaker.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayfixmaker.tick();
            if (gatewayfixmaker.ended(fixmaker_client)) {
                gatewayfixmaker.disconnect(fixmaker_client);
                fixmaker_client = gatewayfixmaker.connect(fixmaker_reply);
                worked = true;
            }
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayfixmaker.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayfixmaker.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_fixmaker.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_fixmaker.gaps() > 0) std::printf("nasdaq-gatewayfixmaker: %llu gap(s) on fixmaker -> gatewayfixmaker — messages were lost\n", (unsigned long long)from_fixmaker.gaps());
        std::printf("nasdaq-gatewayfixmaker: stopped — %zu open order(s)\n", gatewayfixmaker.open_orders());

        return 0;
    }
};

}  // namespace program
