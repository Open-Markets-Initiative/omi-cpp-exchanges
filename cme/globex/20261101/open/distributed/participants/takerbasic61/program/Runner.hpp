#pragma once

// Generated Cme Globex Open trader TakerBasic61 — one component, one process.
// 
// It speaks the venue's own order entry, as a client session like any other; its bytes
// reach the gateway over a link of its own rather than order entry.

#include "traders/Orders.hpp"
#include "traders/TakerBasic.hpp"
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
        sim::MessageSocket to_takerbasic61("gateway61 -> takerbasic61", sim::MessageSocket::End::Reads, cfg.to_takerbasic61_link.host, cfg.to_takerbasic61_link.port);
        sim::MessageSocket from_takerbasic61("takerbasic61 -> gateway61", sim::MessageSocket::End::Writes, cfg.from_takerbasic61_link.host, cfg.from_takerbasic61_link.port);

        auto takerbasic61_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic61, b, n); };
        sim::traders::Trader<decltype(takerbasic61_send)> takerbasic61("TakerBasic61", "T61", "TAKER", takerbasic61_send);
        takerbasic61.orders().trade(sim::instruments[11]);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic61.orders())>> takerbasic61_strategy(/*mid*/8025000000000, /*cross*/50000000000, /*size*/5, /*period*/3);
        int takerbasic61_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic61_paced{};   // when a served trader next orders
        takerbasic61.login();

        std::printf("cme-takerbasic61: trading as %s\n", takerbasic61.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("cme-takerbasic61");
        auto finished = [&] {
            return to_takerbasic61.finished(false)
                && from_takerbasic61.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_takerbasic61.read([&](std::string_view bytes) { takerbasic61.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_takerbasic61.deliver();
            takerbasic61.tick();   // its session's heartbeats, and the venue gone silent
            if (takerbasic61.logged_in() && sim::clock::paced() >= paced) {
                takerbasic61_strategy.step(takerbasic61.orders());
                ++takerbasic61_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_takerbasic61.gaps() > 0) std::printf("cme-takerbasic61: %llu gap(s) on gateway61 -> takerbasic61 — messages were lost\n", (unsigned long long)to_takerbasic61.gaps());
        std::printf("cme-takerbasic61: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)takerbasic61.entered(), (unsigned long long)takerbasic61.canceled(), takerbasic61_ticks);

        return 0;
    }
};

}  // namespace program
