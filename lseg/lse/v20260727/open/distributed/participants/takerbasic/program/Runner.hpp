#pragma once

// Generated London Stock Exchange Open trader TakerBasic — one component, one process.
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
        sim::MessageSocket to_takerbasic("gateway2 -> takerbasic", sim::MessageSocket::End::Reads, cfg.to_takerbasic_link.host, cfg.to_takerbasic_link.port);
        sim::MessageSocket from_takerbasic("takerbasic -> gateway2", sim::MessageSocket::End::Writes, cfg.from_takerbasic_link.host, cfg.from_takerbasic_link.port);

        auto takerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_takerbasic, b, n); };
        sim::traders::Trader<decltype(takerbasic_send)> takerbasic("TakerBasic", "TAKER1", "taker001", takerbasic_send);
        takerbasic.orders().trade(sim::instruments[0]);
        sim::traders::TakerBasic<std::remove_reference_t<decltype(takerbasic.orders())>> takerbasic_strategy(/*mid*/100000000000, /*cross*/2000000000, /*size*/50, /*period*/3);
        int takerbasic_ticks = 0;
        std::chrono::steady_clock::time_point takerbasic_paced{};   // when a served trader next orders
        // Served, it keeps the references it gives: started again with its venue, it gives none twice in the day.
        takerbasic.keep(cfg.restart_traders + ".takerbasic");
        takerbasic.login();

        std::printf("lseg-takerbasic: trading as %s\n", takerbasic.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("lseg-takerbasic");
        auto finished = [&] {
            return to_takerbasic.finished(false)
                && from_takerbasic.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_takerbasic.read([&](std::string_view bytes) { takerbasic.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_takerbasic.deliver();
            takerbasic.tick();   // its session's heartbeats, and the venue gone silent
            if (takerbasic.logged_in() && sim::clock::paced() >= paced) {
                takerbasic_strategy.step(takerbasic.orders());
                ++takerbasic_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_takerbasic.gaps() > 0) std::printf("lseg-takerbasic: %llu gap(s) on gateway2 -> takerbasic — messages were lost\n", (unsigned long long)to_takerbasic.gaps());
        std::printf("lseg-takerbasic: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)takerbasic.entered(), (unsigned long long)takerbasic.canceled(), takerbasic_ticks);

        return 0;
    }
};

}  // namespace program
