#pragma once

// Generated Nasdaq Stock Market Open sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "sequencer/Sequencer.hpp"
#include "protocols/ipc/Routes.hpp"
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

// The sequencer's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        // The links, attached the way their names say.
        sim::IpcRing from_store("store -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewayreplay("gatewayreplay -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewayrequests("gatewayrequests -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing sequenced("sequencer -> engine", sim::IpcRing::End::Writes);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::routes::carry<sim::routes::open_inbound_sequencer_matching_engine>(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencer: sequencing, 5 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencer");
        auto finished = [&] {
            return from_store.finished(true)
                && to_sequencer_gatewaymakerbasic.finished(false)
                && to_sequencer_gatewaytakerbasic.finished(false)
                && to_sequencer_gatewayreplay.finished(false)
                && to_sequencer_gatewayrequests.finished(false)
                && sequenced.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_store, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, to_sequencer_gatewayreplay, to_sequencer_gatewayrequests);
            sequenced.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("nasdaq-sequencer: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());

        return 0;
    }
};

}  // namespace program
