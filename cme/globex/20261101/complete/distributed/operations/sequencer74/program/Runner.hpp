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
        sim::IpcSocket to_sequencer74_gateway74("gateway74 -> sequencer74", sim::IpcSocket::End::Reads, cfg.to_sequencer74_gateway74_link.host, cfg.to_sequencer74_gateway74_link.port);
        sim::IpcSocket to_sequencer74_gatewayconvenience("gatewayconvenience -> sequencer74", sim::IpcSocket::End::Reads, cfg.to_sequencer74_gatewayconvenience_link.host, cfg.to_sequencer74_gatewayconvenience_link.port);
        sim::IpcSocket from_day74("scheduler -> sequencer74", sim::IpcSocket::End::Reads, cfg.from_day74_link.host, cfg.from_day74_link.port);
        sim::IpcSocket sequenced74("sequencer74 -> board74", sim::IpcSocket::End::Writes, cfg.sequenced74_link.host, cfg.sequenced74_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenced74, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("cme-sequencer74: sequencing, 3 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("cme-sequencer74");
        auto finished = [&] {
            return to_sequencer74_gateway74.finished(false)
                && to_sequencer74_gatewayconvenience.finished(false)
                && from_day74.finished(true)
                && sequenced74.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(to_sequencer74_gateway74, to_sequencer74_gatewayconvenience, from_day74);
            sequenced74.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_sequencer74_gateway74.gaps() > 0) std::printf("cme-sequencer74: %llu gap(s) on gateway74 -> sequencer74 — messages were lost\n", (unsigned long long)to_sequencer74_gateway74.gaps());
        if (to_sequencer74_gatewayconvenience.gaps() > 0) std::printf("cme-sequencer74: %llu gap(s) on gatewayconvenience -> sequencer74 — messages were lost\n", (unsigned long long)to_sequencer74_gatewayconvenience.gaps());
        if (from_day74.gaps() > 0) std::printf("cme-sequencer74: %llu gap(s) on scheduler -> sequencer74 — messages were lost\n", (unsigned long long)from_day74.gaps());
        std::printf("cme-sequencer74: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());

        return 0;
    }
};

}  // namespace program
