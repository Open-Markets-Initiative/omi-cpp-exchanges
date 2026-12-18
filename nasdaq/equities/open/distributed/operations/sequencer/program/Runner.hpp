#pragma once

// Generated Nasdaq Stock Market Open sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "sequencer/Sequencer.hpp"
#include "protocols/ipc/Routes.hpp"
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
        sim::IpcSocket from_store("store -> sequencer", sim::IpcSocket::End::Reads, cfg.from_store_link.host, cfg.from_store_link.port);
        sim::IpcSocket to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaymakerbasic_link.host, cfg.to_sequencer_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaytakerbasic_link.host, cfg.to_sequencer_gatewaytakerbasic_link.port);
        sim::IpcSocket to_sequencer_gatewayreplay("gatewayreplay -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewayreplay_link.host, cfg.to_sequencer_gatewayreplay_link.port);
        sim::IpcSocket to_sequencer_gatewayrequests("gatewayrequests -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewayrequests_link.host, cfg.to_sequencer_gatewayrequests_link.port);
        sim::IpcSocket sequenced("sequencer -> engine", sim::IpcSocket::End::Writes, cfg.sequenced_link.host, cfg.sequenced_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::routes::carry<sim::routes::open_inbound_sequencer_matching_engine>(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencer: sequencing, 5 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencer");
        auto finished = [&] {
            return from_store.finished(true)
                && to_sequencer_gatewaymakerbasic.finished(false)
                && to_sequencer_gatewaytakerbasic.finished(false)
                && to_sequencer_gatewayreplay.finished(false)
                && to_sequencer_gatewayrequests.finished(false)
                && sequenced.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_store, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, to_sequencer_gatewayreplay, to_sequencer_gatewayrequests);
            sequenced.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_store.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on store -> sequencer — messages were lost\n", (unsigned long long)from_store.gaps());
        if (to_sequencer_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewaymakerbasic -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaymakerbasic.gaps());
        if (to_sequencer_gatewaytakerbasic.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewaytakerbasic -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaytakerbasic.gaps());
        if (to_sequencer_gatewayreplay.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewayreplay -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewayreplay.gaps());
        if (to_sequencer_gatewayrequests.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewayrequests -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewayrequests.gaps());
        std::printf("nasdaq-sequencer: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());

        return 0;
    }
};

}  // namespace program
