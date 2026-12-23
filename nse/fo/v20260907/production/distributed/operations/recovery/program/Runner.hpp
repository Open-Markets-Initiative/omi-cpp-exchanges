#pragma once

// Generated Nse Futures and Options Production Recovery — one component, one process.
// 
// A range service over Mtbt: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/recovery/ReplayServer.hpp"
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
        sim::MessageSocket to_recovery("mtbt -> recovery", sim::MessageSocket::End::Reads, cfg.to_recovery_link.host, cfg.to_recovery_link.port);

        sim::replay::recovery::Server<std::function<void(const char*, std::size_t)>> recovery("1");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer recovery_server(cfg.recovery_replay_host, cfg.recovery_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> recovery_sessions;

        std::printf("nse-recovery: serving range of Mtbt on port %u\n", (unsigned)cfg.recovery_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nse-recovery");
        auto finished = [&] {
            return to_recovery.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_recovery.read([&](std::string_view message) { recovery.on_message(message.data(), message.size()); }) || worked;
            worked = recovery_server.poll([&](int fd, std::string_view bytes) {
                recovery.on_bytes(recovery_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = recovery_sessions.find(fd); gone != recovery_sessions.end()) {
                    recovery.disconnect(gone->second);
                    recovery_sessions.erase(gone);
                }
            }, [&](int fd) { recovery_sessions.emplace(fd, recovery.connect([&server = recovery_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            recovery.tick();
            for (auto session = recovery_sessions.begin(); session != recovery_sessions.end(); ) {
                if (!recovery.ended(session->second)) { ++session; continue; }
                if (!recovery_server.drained(session->first)) { ++session; continue; }
                recovery_server.close(session->first);
                recovery.disconnect(session->second);
                session = recovery_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = recovery.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_recovery.gaps() > 0) std::printf("nse-recovery: %llu gap(s) on mtbt -> recovery — messages were lost\n", (unsigned long long)to_recovery.gaps());
        std::printf("nse-recovery: stopped — %llu messages held\n", (unsigned long long)recovery.seen());

        return 0;
    }
};

}  // namespace program
