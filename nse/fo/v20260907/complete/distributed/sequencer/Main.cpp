// Generated Nse Futures and Options Complete sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "sequencer/Sequencer.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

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

int main(int argc, char** argv) {
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);

    try {
        sim::RuntimeConfig cfg = sim::load_config(argc, argv);

        // The links, attached the way their names say.
        sim::IpcSocket to_sequencer("gateway -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_link.host, cfg.to_sequencer_link.port);
        sim::IpcSocket to_sequencer_gatewaynnfdirect("gatewaynnfdirect -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaynnfdirect_link.host, cfg.to_sequencer_gatewaynnfdirect_link.port);
        sim::IpcSocket from_day("day -> sequencer", sim::IpcSocket::End::Reads, cfg.from_day_link.host, cfg.from_day_link.port);
        sim::IpcSocket sequenced("sequencer -> engine", sim::IpcSocket::End::Writes, cfg.sequenced_link.host, cfg.sequenced_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);
        // It keeps everything it hands the engine, and carries on the day a journal already there
        // holds, handed to the engine on its first pass.
        sequencer.keep(cfg.restart_journal);

        std::printf("nse-sequencer: sequencing, 3 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nse-sequencer");
        auto finished = [&] {
            return to_sequencer.finished(false)
                && to_sequencer_gatewaynnfdirect.finished(false)
                && from_day.finished(true)
                && sequenced.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(to_sequencer, to_sequencer_gatewaynnfdirect, from_day);
            sequenced.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_sequencer.gaps() > 0) std::printf("nse-sequencer: %llu gap(s) on gateway -> sequencer — messages were lost\n", (unsigned long long)to_sequencer.gaps());
        if (to_sequencer_gatewaynnfdirect.gaps() > 0) std::printf("nse-sequencer: %llu gap(s) on gatewaynnfdirect -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaynnfdirect.gaps());
        if (from_day.gaps() > 0) std::printf("nse-sequencer: %llu gap(s) on day -> sequencer — messages were lost\n", (unsigned long long)from_day.gaps());
        std::printf("nse-sequencer: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nse-sequencer: %s\n", problem.what());
        return 1;
    }

    return 0;
}
