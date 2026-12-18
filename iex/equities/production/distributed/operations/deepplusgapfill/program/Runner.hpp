#pragma once

// Generated Investors Exchange Equities Production DeepPlusGapFill — one component, one process.
// 
// A retransmission service over DeepPlus: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/deepplusgapfill/ReplayServer.hpp"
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
        sim::MessageSocket to_deepplusgapfill("deepplus -> deepplusgapfill", sim::MessageSocket::End::Reads, cfg.to_deepplusgapfill_link.host, cfg.to_deepplusgapfill_link.port);

        sim::replay::deepplusgapfill::Server<std::function<void(const char*, std::size_t)>> deepplusgapfill("");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer deepplusgapfill_server(cfg.deepplusgapfill_replay_host, cfg.deepplusgapfill_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> deepplusgapfill_sessions;

        std::printf("iex-deepplusgapfill: serving retransmission of DeepPlus on port %u\n", (unsigned)cfg.deepplusgapfill_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-deepplusgapfill");
        auto finished = [&] {
            return to_deepplusgapfill.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_deepplusgapfill.read([&](std::string_view message) { deepplusgapfill.on_message(message.data(), message.size()); }) || worked;
            worked = deepplusgapfill_server.poll([&](int fd, std::string_view bytes) {
                deepplusgapfill.on_bytes(deepplusgapfill_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = deepplusgapfill_sessions.find(fd); gone != deepplusgapfill_sessions.end()) {
                    deepplusgapfill.disconnect(gone->second);
                    deepplusgapfill_sessions.erase(gone);
                }
            }, [&](int fd) { deepplusgapfill_sessions.emplace(fd, deepplusgapfill.connect([&server = deepplusgapfill_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            deepplusgapfill.tick();
            for (auto session = deepplusgapfill_sessions.begin(); session != deepplusgapfill_sessions.end(); ) {
                if (!deepplusgapfill.ended(session->second)) { ++session; continue; }
                if (!deepplusgapfill_server.drained(session->first)) { ++session; continue; }
                deepplusgapfill_server.close(session->first);
                deepplusgapfill.disconnect(session->second);
                session = deepplusgapfill_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = deepplusgapfill.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_deepplusgapfill.gaps() > 0) std::printf("iex-deepplusgapfill: %llu gap(s) on deepplus -> deepplusgapfill — messages were lost\n", (unsigned long long)to_deepplusgapfill.gaps());
        std::printf("iex-deepplusgapfill: stopped — %llu messages held\n", (unsigned long long)deepplusgapfill.seen());

        return 0;
    }
};

}  // namespace program
