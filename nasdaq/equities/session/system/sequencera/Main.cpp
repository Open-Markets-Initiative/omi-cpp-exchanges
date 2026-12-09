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
        sim::IpcRing from_storea("store -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewaymakerbasic("gatewaymakerbasic -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewaytakerbasic("gatewaytakerbasic -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewayreplay("gatewayreplay -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewayrequests("gatewayrequests -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewaymakersecond("gatewaymakersecond -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewaytakersecond("gatewaytakersecond -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewayfixmaker("gatewayfixmaker -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencera_gatewayfixtaker("gatewayfixtaker -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing from_daya("day -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing from_outbounda("outbound -> sequencera", sim::IpcRing::End::Reads);
        sim::IpcRing sequenceda("sequencera -> enginea", sim::IpcRing::End::Writes);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenceda, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencera: sequencing, 11 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencera");
        auto finished = [&] {
            return from_storea.finished(true)
                && to_sequencera_gatewaymakerbasic.finished(false)
                && to_sequencera_gatewaytakerbasic.finished(false)
                && to_sequencera_gatewayreplay.finished(false)
                && to_sequencera_gatewayrequests.finished(false)
                && to_sequencera_gatewaymakersecond.finished(false)
                && to_sequencera_gatewaytakersecond.finished(false)
                && to_sequencera_gatewayfixmaker.finished(false)
                && to_sequencera_gatewayfixtaker.finished(false)
                && from_daya.finished(true)
                && from_outbounda.finished(false)
                && sequenceda.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_storea, to_sequencera_gatewaymakerbasic, to_sequencera_gatewaytakerbasic, to_sequencera_gatewayreplay, to_sequencera_gatewayrequests, to_sequencera_gatewaymakersecond, to_sequencera_gatewaytakersecond, to_sequencera_gatewayfixmaker, to_sequencera_gatewayfixtaker, from_daya, from_outbounda);
            sequenceda.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("nasdaq-sequencera: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-sequencera: %s\n", problem.what());
        return 1;
    }

    return 0;
}
