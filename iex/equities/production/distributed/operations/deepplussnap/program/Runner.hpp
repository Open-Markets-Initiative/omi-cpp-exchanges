#pragma once

// Generated Investors Exchange Equities Production DeepPlusSnap — one component, one process.
// 
// A snapshot service over DeepPlus: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/deepplussnap/ReplayServer.hpp"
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
        sim::MessageSocket to_deepplussnap("deepplus -> deepplussnap", sim::MessageSocket::End::Reads, cfg.to_deepplussnap_link.host, cfg.to_deepplussnap_link.port);

        sim::replay::deepplussnap::Server<std::function<void(const char*, std::size_t)>> deepplussnap("");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer deepplussnap_server(cfg.deepplussnap_replay_host, cfg.deepplussnap_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> deepplussnap_sessions;

        std::printf("iex-deepplussnap: serving snapshot of DeepPlus on port %u\n", (unsigned)cfg.deepplussnap_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deepplussnap");
        auto finished = [&] {
            return to_deepplussnap.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deepplussnap.read([&](std::string_view message) { deepplussnap.on_message(message.data(), message.size()); }) || worked;
            worked = deepplussnap_server.poll([&](int fd, std::string_view bytes) {
                deepplussnap.on_bytes(deepplussnap_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepplussnap_sessions.find(fd); gone != deepplussnap_sessions.end()) {
                    deepplussnap.disconnect(gone->second);
                    deepplussnap_sessions.erase(gone);
                }
            }, [&](int fd) { deepplussnap_sessions.emplace(fd, deepplussnap.connect([&server = deepplussnap_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            deepplussnap.tick();
            for (auto session = deepplussnap_sessions.begin(); session != deepplussnap_sessions.end(); ) {
                if (!deepplussnap.ended(session->second)) { ++session; continue; }
                if (!deepplussnap_server.drained(session->first)) { ++session; continue; }
                deepplussnap_server.close(session->first);
                deepplussnap.disconnect(session->second);
                session = deepplussnap_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = deepplussnap.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_deepplussnap.gaps() > 0) std::printf("iex-deepplussnap: %llu gap(s) on deepplus -> deepplussnap — messages were lost\n", (unsigned long long)to_deepplussnap.gaps());
        std::printf("iex-deepplussnap: stopped — %llu messages held\n", (unsigned long long)deepplussnap.seen());

        return 0;
    }
};

}  // namespace program
