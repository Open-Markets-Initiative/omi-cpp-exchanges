#pragma once

// Generated Investors Exchange Equities Production listing market — one component, one process.
// 
// It says the trading actions of a security the venue trades and does not list, which the venue takes
// as changes of phase put in order with the orders, over a link of its own.

#include "listing/Listing.hpp"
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

// The listing market's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        // The operator's port, the clock, and where its links go when they are sockets.
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket from_listing("listing -> sequencer", sim::IpcSocket::End::Writes, cfg.from_listing_link.host, cfg.from_listing_link.port);

        // What the venue makes of each trading action, written to every engine's sequencer.
        auto emit = [&](const char* b, std::size_t n) { sim::write_blocking(from_listing, b, n); };
        sim::components::Listing<decltype(emit)> listing(emit);
        listing.listen(cfg.listing_port);   // an operator's trading actions, where the settings give a port
        std::printf("iex-listing: saying the listing market's trading actions\n");

        // A pass with nothing said waits a moment rather than spin.
        sim::Stopping stopping("iex-listing");
        auto finished = [&] {
            return from_listing.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        listing.serve(true);   // its timeline on its own clock, which it starts now
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = listing.step();
            from_listing.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        std::printf("iex-listing: stopped — asked %zu, refused %zu\n", listing.asked(), listing.refused());

        return 0;
    }
};

}  // namespace program
