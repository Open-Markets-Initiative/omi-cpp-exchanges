#pragma once

// Generated Investors Exchange Equities Production matching engine — one component, one process.
// 
// The book and the orders it matches are the same ones the single binary runs; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "engine/Engine.hpp"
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

// The engine's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcRing sequenced("sequencer -> engine", sim::IpcRing::End::Reads);
        sim::IpcRing to_clients_gatewaymakerbasic("engine -> gatewaymakerbasic", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewaytakerbasic("engine -> gatewaytakerbasic", sim::IpcRing::End::Writes);
        sim::IpcRing to_deep("engine -> deep", sim::IpcRing::End::Writes);
        sim::IpcRing to_tops("engine -> tops", sim::IpcRing::End::Writes);
        sim::IpcRing to_deepplus("engine -> deepplus", sim::IpcRing::End::Writes);
        sim::IpcRing to_exchangestate_engine("engine -> exchangestate", sim::IpcRing::End::Writes);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients_gatewaymakerbasic, bytes, length);
            sim::write_blocking(to_clients_gatewaytakerbasic, bytes, length);
            sim::write_blocking(to_deep, bytes, length);
            sim::write_blocking(to_tops, bytes, length);
            sim::write_blocking(to_deepplus, bytes, length);
            if (sim::exchange_state::is_exchange_state(std::string_view(bytes, length))) sim::write_blocking(to_exchangestate_engine, bytes, length);   // the exchange state hears only what is carried
        };

        sim::components::Engine<decltype(emit), sim::instruments> engine(emit, trades);
        engine.rule(cfg);   // its trading rules, as the venue's settings give them
        engine.dump(cfg.book_dump);   // its own book, also written out where the settings name a file

        std::printf("iex-engine: matching, 1 in, 6 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("iex-engine");
        auto finished = [&] {
            return sequenced.finished(false)
                && to_clients_gatewaymakerbasic.flushed()
                && to_clients_gatewaytakerbasic.flushed()
                && to_deep.flushed()
                && to_tops.flushed()
                && to_deepplus.flushed()
                && to_exchangestate_engine.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced) || worked;
            to_clients_gatewaymakerbasic.deliver();
            to_clients_gatewaytakerbasic.deliver();
            to_deep.deliver();
            to_tops.deliver();
            to_deepplus.deliver();
            to_exchangestate_engine.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("iex-engine: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());

        return 0;
    }
};

}  // namespace program
