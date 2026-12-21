#pragma once

// Generated Nasdaq Stock Market Production TotalViewTcp — one component, one process.
// 
// A stream service over TotalView: it holds what the feed has published and
// serves a client from where that client asks. The same service the single binary runs as a
// thread; only its link differs, and that is one of sockets.

#include "protocols/replay/totalviewtcp/ReplayServer.hpp"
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
        sim::MessageSocket to_totalviewtcp("totalview -> totalviewtcp", sim::MessageSocket::End::Reads, cfg.to_totalviewtcp_link.host, cfg.to_totalviewtcp_link.port);

        sim::replay::totalviewtcp::Server<std::function<void(const char*, std::size_t)>, sim::clock::Nanos> totalviewtcp("NSMTV00001");
        totalviewtcp.allow("MAKER1", "maker10000");
        totalviewtcp.allow("TAKER1", "taker10000");
        totalviewtcp.allow("REPLAY", "replay0000");
        totalviewtcp.allow("ASKER1", "asker10000");
        totalviewtcp.allow("TESTER", "tester0000");
        totalviewtcp.allow("MAKER2", "maker20000");
        totalviewtcp.allow("TAKER2", "taker20000");
        totalviewtcp.allow("FIXMKR", "fixmkr0000");
        totalviewtcp.allow("FIXTKR", "fixtkr0000");
        totalviewtcp.allow("DEFLT1", "deflt10000");
        totalviewtcp.allow("DEFLT2", "deflt20000");
        totalviewtcp.allow("RISKST", "riskst0000");
        totalviewtcp.allow("RSTRCT", "rstrct0000");
        totalviewtcp.allow("RATEDP", "ratedp0000");
        totalviewtcp.allow("KILLSW", "killsw0000");
        totalviewtcp.allow("GROSSX", "grossx0000");
        totalviewtcp.allow("FATFNG", "fatfng0000");
        totalviewtcp.allow("LOCREQ", "locreq0000");
        totalviewtcp.allow("OUCETC", "oucetc0000");
        totalviewtcp.allow("HALTCX", "haltcx0000");
        totalviewtcp.allow("MELOBY", "meloby0000");
        totalviewtcp.allow("MELOSL", "melosl0000");
        totalviewtcp.allow("MELOPG", "melopg0000");
        totalviewtcp.allow("FIXETC", "fixetc0000");
        totalviewtcp.allow("FIXOPT", "fixopt0000");
        totalviewtcp.allow("FIXRSK", "fixrsk0000");

        // Its own socket: the clients that ask it for a replay dial this, not the gateway.
        net::TcpServer totalviewtcp_server(cfg.totalviewtcp_replay_host, cfg.totalviewtcp_replay_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> totalviewtcp_sessions;

        std::printf("nasdaq-totalviewtcp: serving stream of TotalView on port %u\n", (unsigned)cfg.totalviewtcp_replay_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-totalviewtcp");
        auto finished = [&] {
            return to_totalviewtcp.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_totalviewtcp.read([&](std::string_view message) { totalviewtcp.on_message(message.data(), message.size()); }) || worked;
            worked = totalviewtcp_server.poll([&](int fd, std::string_view bytes) {
                totalviewtcp.on_bytes(totalviewtcp_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = totalviewtcp_sessions.find(fd); gone != totalviewtcp_sessions.end()) {
                    totalviewtcp.disconnect(gone->second);
                    totalviewtcp_sessions.erase(gone);
                }
            }, [&](int fd) { totalviewtcp_sessions.emplace(fd, totalviewtcp.connect([&server = totalviewtcp_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            totalviewtcp.tick();
            for (auto session = totalviewtcp_sessions.begin(); session != totalviewtcp_sessions.end(); ) {
                if (!totalviewtcp.ended(session->second)) { ++session; continue; }
                totalviewtcp_server.close(session->first);
                totalviewtcp.disconnect(session->second);
                session = totalviewtcp_sessions.erase(session);
                worked = true;
            }
            // What it has to serve a waiting client, a step at a time.
            worked = totalviewtcp.pump() || worked;
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_totalviewtcp.gaps() > 0) std::printf("nasdaq-totalviewtcp: %llu gap(s) on totalview -> totalviewtcp — messages were lost\n", (unsigned long long)to_totalviewtcp.gaps());
        std::printf("nasdaq-totalviewtcp: stopped — %llu messages held\n", (unsigned long long)totalviewtcp.seen());

        return 0;
    }
};

}  // namespace program
