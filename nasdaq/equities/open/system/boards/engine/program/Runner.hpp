#pragma once

// Generated Nasdaq Stock Market Open matching engine — one component, one process.
// 
// The book and the orders it matches are the same ones the single binary runs; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "engine/Engine.hpp"
#include "protocols/ipc/Routes.hpp"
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
        sim::IpcRing to_clients_gatewayreplay("engine -> gatewayreplay", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewayrequests("engine -> gatewayrequests", sim::IpcRing::End::Writes);
        sim::IpcRing to_totalview("engine -> totalview", sim::IpcRing::End::Writes);

        std::atomic<std::uint64_t> trades{0}, events{0};
        std::uint64_t wrote_totalview = 0;   // how many messages it wrote to totalview, as the route carries them

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewaymakerbasic, bytes, length);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewaytakerbasic, bytes, length);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewayreplay, bytes, length);
            sim::routes::carry<sim::routes::open_matching_engine_ouch_gateway>(to_clients_gatewayrequests, bytes, length);
            if (sim::routes::carry<sim::routes::open_matching_engine_total_view_feed>(to_totalview, bytes, length)) ++wrote_totalview;
        };

        sim::components::Engine<decltype(emit)> engine(emit, trades);
        engine.dump(cfg.book_dump);   // its own book, also written out where the settings name a file

        std::printf("nasdaq-engine: matching, 1 in, 5 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-engine");
        auto finished = [&] {
            return sequenced.finished(false)
                && to_clients_gatewaymakerbasic.flushed()
                && to_clients_gatewaytakerbasic.flushed()
                && to_clients_gatewayreplay.flushed()
                && to_clients_gatewayrequests.flushed()
                && to_totalview.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequenced) || worked;
            to_clients_gatewaymakerbasic.deliver();
            to_clients_gatewaytakerbasic.deliver();
            to_clients_gatewayreplay.deliver();
            to_clients_gatewayrequests.deliver();
            to_totalview.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("nasdaq-engine: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());
        std::printf("nasdaq-engine: wrote to totalview — %llu messages\n", (unsigned long long)wrote_totalview);

        return 0;
    }
};

}  // namespace program
