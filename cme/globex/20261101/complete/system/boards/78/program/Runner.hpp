#pragma once

// Generated Cme Globex Complete market segment 78, the exchange's matching engine for its market — one component, one process.
// 
// The book and the orders it matches are the same ones the single binary runs; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "engine/Engine.hpp"
#include "run/SharedRing.hpp"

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
        // The links, attached the way their names say.
        sim::IpcRing sequenced78("sequencer78 -> board78", sim::IpcRing::End::Reads);
        sim::IpcRing to_clients78_gateway78("board78 -> gateway78", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients78_gatewayconvenience("board78 -> gatewayconvenience", sim::IpcRing::End::Writes);
        sim::IpcRing to_nymexnatgasandothernoncrudeenergyfutures("board78 -> nymexnatgasandothernoncrudeenergyfutures", sim::IpcRing::End::Writes);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients78_gateway78, bytes, length);
            sim::write_blocking(to_clients78_gatewayconvenience, bytes, length);
            sim::write_blocking(to_nymexnatgasandothernoncrudeenergyfutures, bytes, length);
        };

        sim::components::Engine<decltype(emit), sim::segment78_instruments> engine(emit, trades);

        std::printf("cme-board78: matching, 1 in, 3 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-board78");
        auto finished = [&] {
            return sequenced78.finished(false)
                && to_clients78_gateway78.flushed()
                && to_clients78_gatewayconvenience.flushed()
                && to_nymexnatgasandothernoncrudeenergyfutures.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced78) || worked;
            to_clients78_gateway78.deliver();
            to_clients78_gatewayconvenience.deliver();
            to_nymexnatgasandothernoncrudeenergyfutures.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("cme-board78: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());

        return 0;
    }
};

}  // namespace program
