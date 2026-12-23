#pragma once

// Generated Nse Futures and Options Production Snapshot — one component, one process.
// 
// A snapshot service over Mtbt: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/snapshot/ReplayServer.hpp"
#include "run/SocketLink.hpp"
#include "net/Network.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <functional>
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
    // A client hanging up must not take the service with it.
    std::signal(SIGPIPE, SIG_IGN);
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The service's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The link, attached the way its name says: what the feed publishes arrives here.
        sim::MessageSocket to_snapshot("mtbt -> snapshot", sim::MessageSocket::End::Reads, cfg.to_snapshot_link.host, cfg.to_snapshot_link.port);

        sim::replay::snapshot::Server<std::function<void(const char*, std::size_t)>> snapshot("1");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer snapshot_server(cfg.snapshot_replay_host, cfg.snapshot_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> snapshot_sessions;

        std::printf("nse-snapshot: serving snapshot of Mtbt on port %u\n", (unsigned)cfg.snapshot_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nse-snapshot");
        auto finished = [&] {
            return to_snapshot.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_snapshot.read([&](std::string_view message) { snapshot.on_message(message.data(), message.size()); }) || worked;
            worked = snapshot_server.poll([&](int fd, std::string_view bytes) {
                snapshot.on_bytes(snapshot_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = snapshot_sessions.find(fd); gone != snapshot_sessions.end()) {
                    snapshot.disconnect(gone->second);
                    snapshot_sessions.erase(gone);
                }
            }, [&](int fd) { snapshot_sessions.emplace(fd, snapshot.connect([&server = snapshot_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            snapshot.tick();
            for (auto session = snapshot_sessions.begin(); session != snapshot_sessions.end(); ) {
                if (!snapshot.ended(session->second)) { ++session; continue; }
                if (!snapshot_server.drained(session->first)) { ++session; continue; }
                snapshot_server.close(session->first);
                snapshot.disconnect(session->second);
                session = snapshot_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = snapshot.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_snapshot.gaps() > 0) std::printf("nse-snapshot: %llu gap(s) on mtbt -> snapshot — messages were lost\n", (unsigned long long)to_snapshot.gaps());
        std::printf("nse-snapshot: stopped — %llu messages held\n", (unsigned long long)snapshot.seen());

        return 0;
    }
};

}  // namespace program
