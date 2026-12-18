#pragma once

// Generated Nasdaq Stock Market Production market operations — one component, one process.
// 
// It takes the venue's supervisor's requests and puts each in order with the orders bound for the
// engines, over a link of its own.

#include "operations/Operations.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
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

// Market operations' run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        // The supervisor's port, and where its links go when they are sockets.
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket from_operations_outbound("operations -> outbound", sim::IpcSocket::End::Writes, cfg.from_operations_outbound_link.host, cfg.from_operations_outbound_link.port);

        // What the supervisor asks, written to each link: the outbound sequencer's, or every engine's sequencer's.
        auto emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::complete_market_operations_outbound_sequencer>(from_operations_outbound, b, n); };
        sim::components::Operations<decltype(emit)> operations(emit);
        operations.supervise(cfg.supervisor_port);   // the supervisor's requests, where the settings give a port
        std::printf("nasdaq-operations: taking the supervisor's requests\n");

        // A pass with nothing asked waits a moment rather than spin.
        sim::Stopping stopping("nasdaq-operations");
        auto finished = [&] {
            return from_operations_outbound.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = operations.step();
            from_operations_outbound.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        std::printf("nasdaq-operations: stopped — asked %zu, refused %zu\n", operations.asked(), operations.refused());

        return 0;
    }
};

}  // namespace program
