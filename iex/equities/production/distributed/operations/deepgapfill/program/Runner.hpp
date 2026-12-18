#pragma once

// Generated Investors Exchange Equities Production DeepGapFill — one component, one process.
// 
// A retransmission service over Deep: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/deepgapfill/ReplayServer.hpp"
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
        sim::MessageSocket to_deepgapfill("deep -> deepgapfill", sim::MessageSocket::End::Reads, cfg.to_deepgapfill_link.host, cfg.to_deepgapfill_link.port);

        sim::replay::deepgapfill::Server<std::function<void(const char*, std::size_t)>> deepgapfill("");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer deepgapfill_server(cfg.deepgapfill_replay_host, cfg.deepgapfill_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> deepgapfill_sessions;

        std::printf("iex-deepgapfill: serving retransmission of Deep on port %u\n", (unsigned)cfg.deepgapfill_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deepgapfill");
        auto finished = [&] {
            return to_deepgapfill.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deepgapfill.read([&](std::string_view message) { deepgapfill.on_message(message.data(), message.size()); }) || worked;
            worked = deepgapfill_server.poll([&](int fd, std::string_view bytes) {
                deepgapfill.on_bytes(deepgapfill_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepgapfill_sessions.find(fd); gone != deepgapfill_sessions.end()) {
                    deepgapfill.disconnect(gone->second);
                    deepgapfill_sessions.erase(gone);
                }
            }, [&](int fd) { deepgapfill_sessions.emplace(fd, deepgapfill.connect([&server = deepgapfill_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            deepgapfill.tick();
            for (auto session = deepgapfill_sessions.begin(); session != deepgapfill_sessions.end(); ) {
                if (!deepgapfill.ended(session->second)) { ++session; continue; }
                if (!deepgapfill_server.drained(session->first)) { ++session; continue; }
                deepgapfill_server.close(session->first);
                deepgapfill.disconnect(session->second);
                session = deepgapfill_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = deepgapfill.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_deepgapfill.gaps() > 0) std::printf("iex-deepgapfill: %llu gap(s) on deep -> deepgapfill — messages were lost\n", (unsigned long long)to_deepgapfill.gaps());
        std::printf("iex-deepgapfill: stopped — %llu messages held\n", (unsigned long long)deepgapfill.seen());

        return 0;
    }
};

}  // namespace program
