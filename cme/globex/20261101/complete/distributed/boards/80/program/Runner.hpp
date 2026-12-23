#pragma once

// Generated Cme Globex Complete market segment 80, the exchange's matching engine for its market — one component, one process.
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
        sim::IpcSocket sequenced80("sequencer80 -> board80", sim::IpcSocket::End::Reads, cfg.sequenced80_link.host, cfg.sequenced80_link.port);
        sim::IpcSocket to_clients80_gateway80("board80 -> gateway80", sim::IpcSocket::End::Writes, cfg.to_clients80_gateway80_link.host, cfg.to_clients80_gateway80_link.port);
        sim::IpcSocket to_clients80_gatewayconvenience("board80 -> gatewayconvenience", sim::IpcSocket::End::Writes, cfg.to_clients80_gatewayconvenience_link.host, cfg.to_clients80_gatewayconvenience_link.port);
        sim::IpcSocket to_nymexcrudeandcruderefinedfutures("board80 -> nymexcrudeandcruderefinedfutures", sim::IpcSocket::End::Writes, cfg.to_nymexcrudeandcruderefinedfutures_link.host, cfg.to_nymexcrudeandcruderefinedfutures_link.port);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients80_gateway80, bytes, length);
            sim::write_blocking(to_clients80_gatewayconvenience, bytes, length);
            sim::write_blocking(to_nymexcrudeandcruderefinedfutures, bytes, length);
        };

        sim::components::Engine<decltype(emit), sim::segment80_instruments> engine(emit, trades);

        std::printf("cme-board80: matching, 1 in, 3 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-board80");
        auto finished = [&] {
            return sequenced80.finished(false)
                && to_clients80_gateway80.flushed()
                && to_clients80_gatewayconvenience.flushed()
                && to_nymexcrudeandcruderefinedfutures.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced80) || worked;
            to_clients80_gateway80.deliver();
            to_clients80_gatewayconvenience.deliver();
            to_nymexcrudeandcruderefinedfutures.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (sequenced80.gaps() > 0) std::printf("cme-board80: %llu gap(s) on sequencer80 -> board80 — messages were lost\n", (unsigned long long)sequenced80.gaps());
        std::printf("cme-board80: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());

        return 0;
    }
};

}  // namespace program
