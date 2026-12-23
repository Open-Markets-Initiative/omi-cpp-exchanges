#pragma once

// Generated Cme Globex Complete trader MakerBasic64 — one component, one process.
// 
// It speaks the venue's own order entry, as a client session like any other; its bytes
// reach the gateway over a link of its own rather than order entry.

#include "traders/Orders.hpp"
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
        sim::MessageSocket to_makerbasic64("gateway64 -> makerbasic64", sim::MessageSocket::End::Reads, cfg.to_makerbasic64_link.host, cfg.to_makerbasic64_link.port);
        sim::MessageSocket from_makerbasic64("makerbasic64 -> gateway64", sim::MessageSocket::End::Writes, cfg.from_makerbasic64_link.host, cfg.from_makerbasic64_link.port);

        auto makerbasic64_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic64, b, n); };
        sim::traders::Trader<decltype(makerbasic64_send)> makerbasic64("MakerBasic64", "M64", "MAKER", makerbasic64_send);
        makerbasic64.orders().trade(sim::instruments[0]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic64.orders())>> makerbasic64_strategy(/*mid*/761400000000000, /*spread*/50000000000, /*size*/10, /*levels*/3, /*tick*/25000000000);
        int makerbasic64_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic64_paced{};   // when a served trader next orders
        makerbasic64.login();

        std::printf("cme-makerbasic64: trading as %s\n", makerbasic64.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("cme-makerbasic64");
        auto finished = [&] {
            return to_makerbasic64.finished(false)
                && from_makerbasic64.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_makerbasic64.read([&](std::string_view bytes) { makerbasic64.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_makerbasic64.deliver();
            makerbasic64.tick();   // its session's heartbeats, and the venue gone silent
            if (makerbasic64.logged_in() && sim::clock::paced() >= paced) {
                makerbasic64_strategy.step(makerbasic64.orders());
                ++makerbasic64_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_makerbasic64.gaps() > 0) std::printf("cme-makerbasic64: %llu gap(s) on gateway64 -> makerbasic64 — messages were lost\n", (unsigned long long)to_makerbasic64.gaps());
        std::printf("cme-makerbasic64: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)makerbasic64.entered(), (unsigned long long)makerbasic64.canceled(), makerbasic64_ticks);

        return 0;
    }
};

}  // namespace program
