#pragma once

// Generated Cme Globex Complete sequencer — one component, one process.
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
        sim::IpcSocket to_sequencer82_gateway82("gateway82 -> sequencer82", sim::IpcSocket::End::Reads, cfg.to_sequencer82_gateway82_link.host, cfg.to_sequencer82_gateway82_link.port);
        sim::IpcSocket to_sequencer82_gatewayconvenience("gatewayconvenience -> sequencer82", sim::IpcSocket::End::Reads, cfg.to_sequencer82_gatewayconvenience_link.host, cfg.to_sequencer82_gatewayconvenience_link.port);
        sim::IpcSocket from_day82("scheduler -> sequencer82", sim::IpcSocket::End::Reads, cfg.from_day82_link.host, cfg.from_day82_link.port);
        sim::IpcSocket sequenced82("sequencer82 -> board82", sim::IpcSocket::End::Writes, cfg.sequenced82_link.host, cfg.sequenced82_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenced82, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("cme-sequencer82: sequencing, 3 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("cme-sequencer82");
        auto finished = [&] {
            return to_sequencer82_gateway82.finished(false)
                && to_sequencer82_gatewayconvenience.finished(false)
                && from_day82.finished(true)
                && sequenced82.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(to_sequencer82_gateway82, to_sequencer82_gatewayconvenience, from_day82);
            sequenced82.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_sequencer82_gateway82.gaps() > 0) std::printf("cme-sequencer82: %llu gap(s) on gateway82 -> sequencer82 — messages were lost\n", (unsigned long long)to_sequencer82_gateway82.gaps());
        if (to_sequencer82_gatewayconvenience.gaps() > 0) std::printf("cme-sequencer82: %llu gap(s) on gatewayconvenience -> sequencer82 — messages were lost\n", (unsigned long long)to_sequencer82_gatewayconvenience.gaps());
        if (from_day82.gaps() > 0) std::printf("cme-sequencer82: %llu gap(s) on scheduler -> sequencer82 — messages were lost\n", (unsigned long long)from_day82.gaps());
        std::printf("cme-sequencer82: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());

        return 0;
    }
};

}  // namespace program
