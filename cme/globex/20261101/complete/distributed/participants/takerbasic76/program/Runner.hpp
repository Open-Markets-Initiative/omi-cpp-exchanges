#pragma once

// Generated Cme Globex Complete trader TakerBasic76 — one component, one process.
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
        sim::MessageSocket to_takerbasic76("gateway76 -> takerbasic76", sim::MessageSocket::End::Reads, cfg.to_takerbasic76_link.host, cfg.to_takerbasic76_link.port);
        sim::MessageSocket from_takerbasic76("takerbasic76 -> gateway76", sim::MessageSocket::End::Writes, cfg.from_takerbasic76_link.host, cfg.from_takerbasic76_link.port);

        auto takerbasic76_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic76, b, n); };
        sim::traders::Trader<decltype(takerbasic76_send)> takerbasic76("TakerBasic76", "T76", "TAKER", takerbasic76_send);
        takerbasic76.orders().trade(sim::instruments[25]);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic76.orders())>> takerbasic76_strategy(/*mid*/43000000000, /*cross*/2000000000, /*size*/5, /*period*/3);
        int takerbasic76_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic76_paced{};   // when a served trader next orders
        takerbasic76.login();

        std::printf("cme-takerbasic76: trading as %s\n", takerbasic76.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("cme-takerbasic76");
        auto finished = [&] {
            return to_takerbasic76.finished(false)
                && from_takerbasic76.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_takerbasic76.read([&](std::string_view bytes) { takerbasic76.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_takerbasic76.deliver();
            takerbasic76.tick();   // its session's heartbeats, and the venue gone silent
            if (takerbasic76.logged_in() && sim::clock::paced() >= paced) {
                takerbasic76_strategy.step(takerbasic76.orders());
                ++takerbasic76_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_takerbasic76.gaps() > 0) std::printf("cme-takerbasic76: %llu gap(s) on gateway76 -> takerbasic76 — messages were lost\n", (unsigned long long)to_takerbasic76.gaps());
        std::printf("cme-takerbasic76: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)takerbasic76.entered(), (unsigned long long)takerbasic76.canceled(), takerbasic76_ticks);

        return 0;
    }
};

}  // namespace program
