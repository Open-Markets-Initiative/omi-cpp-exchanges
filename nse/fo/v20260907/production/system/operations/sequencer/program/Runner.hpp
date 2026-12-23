#pragma once

// Generated Nse Futures and Options Production sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "sequencer/Sequencer.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SharedRing.hpp"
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

// The sequencer's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcRing to_sequencer("gateway -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaynnfdirect("gatewaynnfdirect -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing from_day("scheduler -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing from_operations("operations -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing sequenced("sequencer -> engine", sim::IpcRing::End::Writes);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::routes::carry<sim::routes::inbound_sequencer_matching_engine>(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);
        // It keeps everything it hands the engine, and carries on the day a journal already there
        // holds, handed to the engine on its first pass.
        sequencer.keep(cfg.restart_journal);

        std::printf("nse-sequencer: sequencing, 4 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nse-sequencer");
        auto finished = [&] {
            return to_sequencer.finished(false)
                && to_sequencer_gatewaynnfdirect.finished(false)
                && from_day.finished(true)
                && from_operations.finished(true)
                && sequenced.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(to_sequencer, to_sequencer_gatewaynnfdirect, from_day, from_operations);
            sequenced.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("nse-sequencer: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());

        return 0;
    }
};

}  // namespace program
