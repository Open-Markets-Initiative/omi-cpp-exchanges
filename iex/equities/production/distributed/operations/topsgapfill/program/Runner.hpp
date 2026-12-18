#pragma once

// Generated Investors Exchange Equities Production TopsGapFill — one component, one process.
// 
// A retransmission service over Tops: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/topsgapfill/ReplayServer.hpp"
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
        sim::MessageSocket to_topsgapfill("tops -> topsgapfill", sim::MessageSocket::End::Reads, cfg.to_topsgapfill_link.host, cfg.to_topsgapfill_link.port);

        sim::replay::topsgapfill::Server<std::function<void(const char*, std::size_t)>> topsgapfill("");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer topsgapfill_server(cfg.topsgapfill_replay_host, cfg.topsgapfill_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> topsgapfill_sessions;

        std::printf("iex-topsgapfill: serving retransmission of Tops on port %u\n", (unsigned)cfg.topsgapfill_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-topsgapfill");
        auto finished = [&] {
            return to_topsgapfill.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_topsgapfill.read([&](std::string_view message) { topsgapfill.on_message(message.data(), message.size()); }) || worked;
            worked = topsgapfill_server.poll([&](int fd, std::string_view bytes) {
                topsgapfill.on_bytes(topsgapfill_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = topsgapfill_sessions.find(fd); gone != topsgapfill_sessions.end()) {
                    topsgapfill.disconnect(gone->second);
                    topsgapfill_sessions.erase(gone);
                }
            }, [&](int fd) { topsgapfill_sessions.emplace(fd, topsgapfill.connect([&server = topsgapfill_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            topsgapfill.tick();
            for (auto session = topsgapfill_sessions.begin(); session != topsgapfill_sessions.end(); ) {
                if (!topsgapfill.ended(session->second)) { ++session; continue; }
                if (!topsgapfill_server.drained(session->first)) { ++session; continue; }
                topsgapfill_server.close(session->first);
                topsgapfill.disconnect(session->second);
                session = topsgapfill_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = topsgapfill.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_topsgapfill.gaps() > 0) std::printf("iex-topsgapfill: %llu gap(s) on tops -> topsgapfill — messages were lost\n", (unsigned long long)to_topsgapfill.gaps());
        std::printf("iex-topsgapfill: stopped — %llu messages held\n", (unsigned long long)topsgapfill.seen());

        return 0;
    }
};

}  // namespace program
