#pragma once

// Generated Cme Globex Complete trader MakerBasic68 — one component, one process.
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
        sim::MessageSocket to_makerbasic68("gateway68 -> makerbasic68", sim::MessageSocket::End::Reads, cfg.to_makerbasic68_link.host, cfg.to_makerbasic68_link.port);
        sim::MessageSocket from_makerbasic68("makerbasic68 -> gateway68", sim::MessageSocket::End::Writes, cfg.from_makerbasic68_link.host, cfg.from_makerbasic68_link.port);

        auto makerbasic68_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic68, b, n); };
        sim::traders::Trader<decltype(makerbasic68_send)> makerbasic68("MakerBasic68", "M68", "MAKER", makerbasic68_send);
        makerbasic68.orders().trade(sim::instruments[15]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic68.orders())>> makerbasic68_strategy(/*mid*/2853400000000000, /*spread*/50000000000, /*size*/10, /*levels*/3, /*tick*/25000000000);
        int makerbasic68_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic68_paced{};   // when a served trader next orders
        makerbasic68.login();

        std::printf("cme-makerbasic68: trading as %s\n", makerbasic68.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("cme-makerbasic68");
        auto finished = [&] {
            return to_makerbasic68.finished(false)
                && from_makerbasic68.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_makerbasic68.read([&](std::string_view bytes) { makerbasic68.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_makerbasic68.deliver();
            makerbasic68.tick();   // its session's heartbeats, and the venue gone silent
            if (makerbasic68.logged_in() && sim::clock::paced() >= paced) {
                makerbasic68_strategy.step(makerbasic68.orders());
                ++makerbasic68_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_makerbasic68.gaps() > 0) std::printf("cme-makerbasic68: %llu gap(s) on gateway68 -> makerbasic68 — messages were lost\n", (unsigned long long)to_makerbasic68.gaps());
        std::printf("cme-makerbasic68: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)makerbasic68.entered(), (unsigned long long)makerbasic68.canceled(), makerbasic68_ticks);

        return 0;
    }
};

}  // namespace program
