#pragma once

// Generated Investors Exchange Equities Production DeepSnap — one component, one process.
// 
// A snapshot service over Deep: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/deepsnap/ReplayServer.hpp"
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
        sim::MessageSocket to_deepsnap("deep -> deepsnap", sim::MessageSocket::End::Reads, cfg.to_deepsnap_link.host, cfg.to_deepsnap_link.port);

        sim::replay::deepsnap::Server<std::function<void(const char*, std::size_t)>> deepsnap("");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer deepsnap_server(cfg.deepsnap_replay_host, cfg.deepsnap_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> deepsnap_sessions;

        std::printf("iex-deepsnap: serving snapshot of Deep on port %u\n", (unsigned)cfg.deepsnap_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deepsnap");
        auto finished = [&] {
            return to_deepsnap.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deepsnap.read([&](std::string_view message) { deepsnap.on_message(message.data(), message.size()); }) || worked;
            worked = deepsnap_server.poll([&](int fd, std::string_view bytes) {
                deepsnap.on_bytes(deepsnap_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepsnap_sessions.find(fd); gone != deepsnap_sessions.end()) {
                    deepsnap.disconnect(gone->second);
                    deepsnap_sessions.erase(gone);
                }
            }, [&](int fd) { deepsnap_sessions.emplace(fd, deepsnap.connect([&server = deepsnap_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            deepsnap.tick();
            for (auto session = deepsnap_sessions.begin(); session != deepsnap_sessions.end(); ) {
                if (!deepsnap.ended(session->second)) { ++session; continue; }
                if (!deepsnap_server.drained(session->first)) { ++session; continue; }
                deepsnap_server.close(session->first);
                deepsnap.disconnect(session->second);
                session = deepsnap_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = deepsnap.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_deepsnap.gaps() > 0) std::printf("iex-deepsnap: %llu gap(s) on deep -> deepsnap — messages were lost\n", (unsigned long long)to_deepsnap.gaps());
        std::printf("iex-deepsnap: stopped — %llu messages held\n", (unsigned long long)deepsnap.seen());

        return 0;
    }
};

}  // namespace program
