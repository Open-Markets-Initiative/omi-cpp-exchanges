#pragma once

// Generated Cme Globex Complete trader TakerBasic80 — one component, one process.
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
        sim::MessageSocket to_takerbasic80("gateway80 -> takerbasic80", sim::MessageSocket::End::Reads, cfg.to_takerbasic80_link.host, cfg.to_takerbasic80_link.port);
        sim::MessageSocket from_takerbasic80("takerbasic80 -> gateway80", sim::MessageSocket::End::Writes, cfg.from_takerbasic80_link.host, cfg.from_takerbasic80_link.port);

        auto takerbasic80_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic80, b, n); };
        sim::traders::Trader<decltype(takerbasic80_send)> takerbasic80("TakerBasic80", "T80", "TAKER", takerbasic80_send);
        takerbasic80.orders().trade(sim::instruments[29]);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic80.orders())>> takerbasic80_strategy(/*mid*/10412000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic80_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic80_paced{};   // when a served trader next orders
        takerbasic80.login();

        std::printf("cme-takerbasic80: trading as %s\n", takerbasic80.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("cme-takerbasic80");
        auto finished = [&] {
            return to_takerbasic80.finished(false)
                && from_takerbasic80.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_takerbasic80.read([&](std::string_view bytes) { takerbasic80.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_takerbasic80.deliver();
            takerbasic80.tick();   // its session's heartbeats, and the venue gone silent
            if (takerbasic80.logged_in() && sim::clock::paced() >= paced) {
                takerbasic80_strategy.step(takerbasic80.orders());
                ++takerbasic80_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_takerbasic80.gaps() > 0) std::printf("cme-takerbasic80: %llu gap(s) on gateway80 -> takerbasic80 — messages were lost\n", (unsigned long long)to_takerbasic80.gaps());
        std::printf("cme-takerbasic80: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)takerbasic80.entered(), (unsigned long long)takerbasic80.canceled(), takerbasic80_ticks);

        return 0;
    }
};

}  // namespace program
