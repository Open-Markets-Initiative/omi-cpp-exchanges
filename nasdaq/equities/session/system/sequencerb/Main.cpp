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
        sim::IpcRing from_storeb("store -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewaymakerbasic("gatewaymakerbasic -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewaytakerbasic("gatewaytakerbasic -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewayreplay("gatewayreplay -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewayrequests("gatewayrequests -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewaymakersecond("gatewaymakersecond -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewaytakersecond("gatewaytakersecond -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewayfixmaker("gatewayfixmaker -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencerb_gatewayfixtaker("gatewayfixtaker -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing from_dayb("day -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing from_outboundb("outbound -> sequencerb", sim::IpcRing::End::Reads);
        sim::IpcRing sequencedb("sequencerb -> engineb", sim::IpcRing::End::Writes);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequencedb, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencerb: sequencing, 11 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencerb");
        auto finished = [&] {
            return from_storeb.finished(true)
                && to_sequencerb_gatewaymakerbasic.finished(false)
                && to_sequencerb_gatewaytakerbasic.finished(false)
                && to_sequencerb_gatewayreplay.finished(false)
                && to_sequencerb_gatewayrequests.finished(false)
                && to_sequencerb_gatewaymakersecond.finished(false)
                && to_sequencerb_gatewaytakersecond.finished(false)
                && to_sequencerb_gatewayfixmaker.finished(false)
                && to_sequencerb_gatewayfixtaker.finished(false)
                && from_dayb.finished(true)
                && from_outboundb.finished(false)
                && sequencedb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_storeb, to_sequencerb_gatewaymakerbasic, to_sequencerb_gatewaytakerbasic, to_sequencerb_gatewayreplay, to_sequencerb_gatewayrequests, to_sequencerb_gatewaymakersecond, to_sequencerb_gatewaytakersecond, to_sequencerb_gatewayfixmaker, to_sequencerb_gatewayfixtaker, from_dayb, from_outboundb);
            sequencedb.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("nasdaq-sequencerb: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-sequencerb: %s\n", problem.what());
        return 1;
    }

    return 0;
}
