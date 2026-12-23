#pragma once

// Generated Cme Globex Complete market segment 70, the exchange's matching engine for its market — one component, one process.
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
        sim::IpcRing sequenced70("sequencer70 -> board70", sim::IpcRing::End::Reads);
        sim::IpcRing to_clients70_gateway70("board70 -> gateway70", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients70_gatewayconvenience("board70 -> gatewayconvenience", sim::IpcRing::End::Writes);
        sim::IpcRing to_commodityfutures("board70 -> commodityfutures", sim::IpcRing::End::Writes);
        sim::IpcRing to_cbotcommodityfutures("board70 -> cbotcommodityfutures", sim::IpcRing::End::Writes);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients70_gateway70, bytes, length);
            sim::write_blocking(to_clients70_gatewayconvenience, bytes, length);
            sim::write_blocking(to_commodityfutures, bytes, length);
            sim::write_blocking(to_cbotcommodityfutures, bytes, length);
        };

        sim::components::Engine<decltype(emit), sim::segment70_instruments> engine(emit, trades);

        std::printf("cme-board70: matching, 1 in, 4 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-board70");
        auto finished = [&] {
            return sequenced70.finished(false)
                && to_clients70_gateway70.flushed()
                && to_clients70_gatewayconvenience.flushed()
                && to_commodityfutures.flushed()
                && to_cbotcommodityfutures.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced70) || worked;
            to_clients70_gateway70.deliver();
            to_clients70_gatewayconvenience.deliver();
            to_commodityfutures.deliver();
            to_cbotcommodityfutures.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("cme-board70: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());

        return 0;
    }
};

}  // namespace program
