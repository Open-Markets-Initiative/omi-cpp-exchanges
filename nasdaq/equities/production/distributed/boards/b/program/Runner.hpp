#pragma once

// Generated Nasdaq Stock Market Production board B, the exchange's matching engine for its market — one component, one process.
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
        sim::IpcSocket sequencedb("sequencerb -> boardb", sim::IpcSocket::End::Reads, cfg.sequencedb_link.host, cfg.sequencedb_link.port);
        sim::IpcSocket to_outboundb("boardb -> outbound", sim::IpcSocket::End::Writes, cfg.to_outboundb_link.host, cfg.to_outboundb_link.port);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::complete_matching_engine_outbound_sequencer>(to_outboundb, bytes, length);
        };

        matching::engine_place = 2;   // its place among the venue's engines, in each id it makes
        sim::components::Engine<decltype(emit), sim::boardb_instruments> engine(emit, trades);
        engine.rule(cfg);   // its trading rules, as the venue's settings give them
        engine.dump(cfg.book_dump.empty() ? cfg.book_dump : cfg.book_dump + ".boardb");   // its own book, also written out where the settings name a file: this engine's own

        std::printf("nasdaq-boardb: matching, 1 in, 1 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-boardb");
        auto finished = [&] {
            return sequencedb.finished(false)
                && to_outboundb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequencedb) || worked;
            to_outboundb.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (sequencedb.gaps() > 0) std::printf("nasdaq-boardb: %llu gap(s) on sequencerb -> boardb — messages were lost\n", (unsigned long long)sequencedb.gaps());
        std::printf("nasdaq-boardb: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());

        return 0;
    }
};

}  // namespace program
