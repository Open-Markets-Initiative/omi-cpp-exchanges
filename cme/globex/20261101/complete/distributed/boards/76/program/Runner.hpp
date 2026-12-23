#pragma once

// Generated Cme Globex Complete market segment 76, the exchange's matching engine for its market — one component, one process.
// 
// The book and the orders it matches are the same ones the single binary runs; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "engine/Engine.hpp"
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

// The engine's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket sequenced76("sequencer76 -> board76", sim::IpcSocket::End::Reads, cfg.sequenced76_link.host, cfg.sequenced76_link.port);
        sim::IpcSocket to_clients76_gateway76("board76 -> gateway76", sim::IpcSocket::End::Writes, cfg.to_clients76_gateway76_link.host, cfg.to_clients76_gateway76_link.port);
        sim::IpcSocket to_clients76_gatewayconvenience("board76 -> gatewayconvenience", sim::IpcSocket::End::Writes, cfg.to_clients76_gatewayconvenience_link.host, cfg.to_clients76_gatewayconvenience_link.port);
        sim::IpcSocket to_comexoptions("board76 -> comexoptions", sim::IpcSocket::End::Writes, cfg.to_comexoptions_link.host, cfg.to_comexoptions_link.port);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients76_gateway76, bytes, length);
            sim::write_blocking(to_clients76_gatewayconvenience, bytes, length);
            sim::write_blocking(to_comexoptions, bytes, length);
        };

        sim::components::Engine<decltype(emit), sim::segment76_instruments> engine(emit, trades);

        std::printf("cme-board76: matching, 1 in, 3 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-board76");
        auto finished = [&] {
            return sequenced76.finished(false)
                && to_clients76_gateway76.flushed()
                && to_clients76_gatewayconvenience.flushed()
                && to_comexoptions.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced76) || worked;
            to_clients76_gateway76.deliver();
            to_clients76_gatewayconvenience.deliver();
            to_comexoptions.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (sequenced76.gaps() > 0) std::printf("cme-board76: %llu gap(s) on sequencer76 -> board76 — messages were lost\n", (unsigned long long)sequenced76.gaps());
        std::printf("cme-board76: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());

        return 0;
    }
};

}  // namespace program
