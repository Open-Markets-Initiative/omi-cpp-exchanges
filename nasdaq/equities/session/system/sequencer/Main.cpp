// Generated Nasdaq Stock Market Session sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "sequencer/Sequencer.hpp"
#include "run/SharedRing.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <thread>

namespace {
// Interrupted by the launcher stopping the venue; the handler only asks.
std::atomic<bool> running{true};
void on_interrupt(int) { running.store(false, std::memory_order_release); }
}

int main() {
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);

    try {
        // The links, attached the way their names say.
        sim::IpcRing from_store("store -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewayreplay("gatewayreplay -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewayrequests("gatewayrequests -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaymakersecond("gatewaymakersecond -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaytakersecond("gatewaytakersecond -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewayfixmaker("gatewayfixmaker -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewayfixtaker("gatewayfixtaker -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing from_day("day -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing sequenced("sequencer -> engine", sim::IpcRing::End::Writes);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencer: sequencing, 10 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencer");
        auto finished = [&] {
            return from_store.finished(true)
                && to_sequencer_gatewaymakerbasic.finished(false)
                && to_sequencer_gatewaytakerbasic.finished(false)
                && to_sequencer_gatewayreplay.finished(false)
                && to_sequencer_gatewayrequests.finished(false)
                && to_sequencer_gatewaymakersecond.finished(false)
                && to_sequencer_gatewaytakersecond.finished(false)
                && to_sequencer_gatewayfixmaker.finished(false)
                && to_sequencer_gatewayfixtaker.finished(false)
                && from_day.finished(true)
                && sequenced.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_store, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, to_sequencer_gatewayreplay, to_sequencer_gatewayrequests, to_sequencer_gatewaymakersecond, to_sequencer_gatewaytakersecond, to_sequencer_gatewayfixmaker, to_sequencer_gatewayfixtaker, from_day);
            sequenced.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("nasdaq-sequencer: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-sequencer: %s\n", problem.what());
        return 1;
    }

    return 0;
}
