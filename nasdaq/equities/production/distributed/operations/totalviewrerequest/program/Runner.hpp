#pragma once

// Generated Nasdaq Stock Market Production TotalViewRerequest — one component, one process.
// 
// A retransmission service over TotalView: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/totalviewrerequest/ReplayServer.hpp"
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
        sim::MessageSocket to_totalviewrerequest("totalview -> totalviewrerequest", sim::MessageSocket::End::Reads, cfg.to_totalviewrerequest_link.host, cfg.to_totalviewrerequest_link.port);

        sim::replay::totalviewrerequest::Server<std::function<void(const char*, std::size_t)>> totalviewrerequest("NSMTV00001");

        // Its own socket: the clients that ask it for a replay send their requests here, not to the gateway.
        net::UdpServer totalviewrerequest_server(cfg.totalviewrerequest_replay_host, cfg.totalviewrerequest_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> totalviewrerequest_sessions;

        std::printf("nasdaq-totalviewrerequest: serving retransmission of TotalView on port %u\n", (unsigned)cfg.totalviewrerequest_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-totalviewrerequest");
        auto finished = [&] {
            return to_totalviewrerequest.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_totalviewrerequest.read([&](std::string_view message) { totalviewrerequest.on_message(message.data(), message.size()); }) || worked;
            worked = totalviewrerequest_server.poll([&](int fd, std::string_view bytes) {
                totalviewrerequest.on_bytes(totalviewrerequest_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = totalviewrerequest_sessions.find(fd); gone != totalviewrerequest_sessions.end()) {
                    totalviewrerequest.disconnect(gone->second);
                    totalviewrerequest_sessions.erase(gone);
                }
            }, [&](int fd) { totalviewrerequest_sessions.emplace(fd, totalviewrerequest.connect([&server = totalviewrerequest_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            totalviewrerequest.tick();
            for (auto session = totalviewrerequest_sessions.begin(); session != totalviewrerequest_sessions.end(); ) {
                if (!totalviewrerequest.ended(session->second)) { ++session; continue; }
                if (!totalviewrerequest_server.drained(session->first)) { ++session; continue; }
                totalviewrerequest_server.close(session->first);
                totalviewrerequest.disconnect(session->second);
                session = totalviewrerequest_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = totalviewrerequest.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_totalviewrerequest.gaps() > 0) std::printf("nasdaq-totalviewrerequest: %llu gap(s) on totalview -> totalviewrerequest — messages were lost\n", (unsigned long long)to_totalviewrerequest.gaps());
        std::printf("nasdaq-totalviewrerequest: stopped — %llu messages held\n", (unsigned long long)totalviewrerequest.seen());

        return 0;
    }
};

}  // namespace program
