#pragma once

// Generated Nse Futures and Options Production trader DirectMaker — one component, one process.
// 
// It speaks the venue's own order entry, as a client session like any other; its bytes
// reach the gateway over a link of its own rather than order entry.

#include "traders/nnfdirect/Orders.hpp"
#include "traders/MakerBasic.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <thread>
#include <type_traits>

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

// The trader's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::MessageSocket to_directmaker("gatewaynnfdirect -> directmaker", sim::MessageSocket::End::Reads, cfg.to_directmaker_link.host, cfg.to_directmaker_link.port);
        sim::MessageSocket from_directmaker("directmaker -> gatewaynnfdirect", sim::MessageSocket::End::Writes, cfg.from_directmaker_link.host, cfg.from_directmaker_link.port);

        auto directmaker_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_directmaker, b, n); };
        sim::traders::nnfdirect::Trader<decltype(directmaker_send)> directmaker("DirectMaker", "10003", "direct01", directmaker_send);
        directmaker.through(1001u, "12345", "SESSKEY1", "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f", "a0a1a2a3a4a5a6a7", 1LL, "b0b1b2b3b4b5b6b7b8b9babb");
        directmaker.orders().trade(sim::instruments[0]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(directmaker.orders())>> directmaker_strategy(/*mid*/6350880, /*spread*/40, /*size*/300, /*levels*/3, /*tick*/20);
        int directmaker_ticks = 0;
        std::chrono::steady_clock::time_point directmaker_paced{};   // when a served trader next orders
        directmaker.login();

        std::printf("nse-directmaker: trading as %s\n", directmaker.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("nse-directmaker");
        auto finished = [&] {
            return to_directmaker.finished(false)
                && from_directmaker.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(directmaker.settled() && finished())) {
            bool worked = false;
            worked = to_directmaker.read([&](std::string_view bytes) { directmaker.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_directmaker.deliver();
            if (running.load(std::memory_order_acquire) && directmaker.logged_in() && sim::clock::paced() >= paced) {
                directmaker_strategy.step(directmaker.orders());
                ++directmaker_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_directmaker.gaps() > 0) std::printf("nse-directmaker: %llu gap(s) on gatewaynnfdirect -> directmaker — messages were lost\n", (unsigned long long)to_directmaker.gaps());
        std::printf("nse-directmaker: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)directmaker.entered(), (unsigned long long)directmaker.canceled(), directmaker_ticks);
        std::printf("nse-directmaker: cancels answered under the number each order was confirmed with — %llu of %llu: %llu confirmed, %llu refused\n",
                    (unsigned long long)(directmaker.cancels_confirmed() + directmaker.cancels_refused()), (unsigned long long)directmaker.canceled(),
                    (unsigned long long)directmaker.cancels_confirmed(), (unsigned long long)directmaker.cancels_refused());

        return 0;
    }
};

}  // namespace program
