#pragma once

// Generated London Stock Exchange Basic NtgiRecovery — one component, one process.
// 
// The Ntgi order entry's recovery channel: it keeps what it is told of each user, and serves a user
// logged on at the order entry again what it missed. The same service the single binary runs as a thread;
// only its link differs, and that is one of sockets.

#include "protocols/replay/ntgirecovery/RecoveryServer.hpp"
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

// The recovery channel's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The link, attached the way its name says: what ordercache tells of each user arrives here.
        sim::MessageSocket to_ntgirecovery("ordercache -> ntgirecovery", sim::MessageSocket::End::Reads, cfg.to_ntgirecovery_link.host, cfg.to_ntgirecovery_link.port);

        sim::replay::ntgirecovery::Server<std::function<void(const char*, std::size_t)>> ntgirecovery;
        ntgirecovery.allow("MAKER1", "maker001");
        ntgirecovery.allow("TAKER1", "taker001");
        ntgirecovery.allow("TESTER", "tester01");

        // Its own socket: a user recovering dials this, not the gateway.
        net::TcpServer ntgirecovery_server(cfg.ntgirecovery_recovery_host, cfg.ntgirecovery_recovery_port);   // where its settings say: every interface in a container
        std::map<int, std::size_t> ntgirecovery_sessions;

        std::printf("lseg-ntgirecovery: serving NtgiRecovery on port %u\n", (unsigned)cfg.ntgirecovery_recovery_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("lseg-ntgirecovery");
        auto finished = [&] {
            return to_ntgirecovery.finished(true);
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_ntgirecovery.read([&](std::string_view message) { ntgirecovery.on_message(message.data(), message.size()); }) || worked;
            worked = ntgirecovery_server.poll([&](int fd, std::string_view bytes) {
                ntgirecovery.on_bytes(ntgirecovery_sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = ntgirecovery_sessions.find(fd); gone != ntgirecovery_sessions.end()) {
                    ntgirecovery.disconnect(gone->second);
                    ntgirecovery_sessions.erase(gone);
                }
            }, [&](int fd) { ntgirecovery_sessions.emplace(fd, ntgirecovery.connect([&server = ntgirecovery_server, fd](const char* b, std::size_t n) { server.send(fd, b, n); })); }) || worked;
            ntgirecovery.tick();
            // A session the chart has ended - logged out, gone silent, or done after its report - is closed here.
            for (auto session = ntgirecovery_sessions.begin(); session != ntgirecovery_sessions.end(); ) {
                if (!ntgirecovery.ended(session->second)) { ++session; continue; }
                ntgirecovery_server.close(session->first);
                ntgirecovery.disconnect(session->second);
                session = ntgirecovery_sessions.erase(session);
                worked = true;
            }
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_ntgirecovery.gaps() > 0) std::printf("lseg-ntgirecovery: %llu gap(s) on ordercache -> ntgirecovery — messages were lost\n", (unsigned long long)to_ntgirecovery.gaps());
        std::printf("lseg-ntgirecovery: stopped — %zu messages kept\n", ntgirecovery.kept());

        return 0;
    }
};

}  // namespace program
