#pragma once

// Generated London Stock Exchange Open matching engine — one component, one process.
// 
// The book and the orders it matches are the same ones the single binary runs; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "engine/Engine.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <thread>

#include "Settings.hpp"

namespace program {

// Interrupted by the launcher stopping the venue; the handler only asks.
inline std::atomic<bool> running{true};
inline void on_interrupt(int) { running.store(false, std::memory_order_release); }

// Called by main.cpp before anything else: a signal only asks the run to stop.
inline void stop_on_signals() {
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The engine's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket sequenced("sequencer -> engine", sim::IpcSocket::End::Reads, cfg.sequenced_link.host, cfg.sequenced_link.port);
        sim::IpcSocket to_clients_ordercache("engine -> ordercache", sim::IpcSocket::End::Writes, cfg.to_clients_ordercache_link.host, cfg.to_clients_ordercache_link.port);
        sim::IpcSocket to_gtp("engine -> gtp", sim::IpcSocket::End::Writes, cfg.to_gtp_link.host, cfg.to_gtp_link.port);

        std::atomic<std::uint64_t> trades{0}, events{0};
        std::uint64_t wrote_gtp = 0;   // how many messages it wrote to gtp, as the route carries them

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::matching_engine_order_cache>(to_clients_ordercache, bytes, length);
            if (sim::routes::carry<sim::routes::matching_engine_gtp_feed>(to_gtp, bytes, length)) ++wrote_gtp;
        };

        sim::components::Engine<decltype(emit), sim::instruments> engine(emit, trades);
        engine.rule(cfg);   // its trading rules, as the venue's settings give them

        std::printf("lseg-engine: matching, 1 in, 2 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("lseg-engine");
        auto finished = [&] {
            return sequenced.finished(false)
                && to_clients_ordercache.flushed()
                && to_gtp.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced) || worked;
            to_clients_ordercache.deliver();
            to_gtp.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (sequenced.gaps() > 0) std::printf("lseg-engine: %llu gap(s) on sequencer -> engine — messages were lost\n", (unsigned long long)sequenced.gaps());
        std::printf("lseg-engine: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());
        std::printf("lseg-engine: wrote to gtp — %llu messages\n", (unsigned long long)wrote_gtp);

        return 0;
    }
};

}  // namespace program
