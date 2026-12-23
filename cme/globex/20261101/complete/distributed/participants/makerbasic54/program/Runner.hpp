#pragma once

// Generated Cme Globex Complete trader MakerBasic54 — one component, one process.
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
        sim::MessageSocket to_makerbasic54("gateway54 -> makerbasic54", sim::MessageSocket::End::Reads, cfg.to_makerbasic54_link.host, cfg.to_makerbasic54_link.port);
        sim::MessageSocket from_makerbasic54("makerbasic54 -> gateway54", sim::MessageSocket::End::Writes, cfg.from_makerbasic54_link.host, cfg.from_makerbasic54_link.port);

        auto makerbasic54_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic54, b, n); };
        sim::traders::Trader<decltype(makerbasic54_send)> makerbasic54("MakerBasic54", "M54", "MAKER", makerbasic54_send);
        makerbasic54.orders().trade(sim::instruments[1]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic54.orders())>> makerbasic54_strategy(/*mid*/18000000000000, /*spread*/100000000000, /*size*/10, /*levels*/3, /*tick*/50000000000);
        int makerbasic54_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic54_paced{};   // when a served trader next orders
        makerbasic54.login();

        std::printf("cme-makerbasic54: trading as %s\n", makerbasic54.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("cme-makerbasic54");
        auto finished = [&] {
            return to_makerbasic54.finished(false)
                && from_makerbasic54.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_makerbasic54.read([&](std::string_view bytes) { makerbasic54.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_makerbasic54.deliver();
            makerbasic54.tick();   // its session's heartbeats, and the venue gone silent
            if (makerbasic54.logged_in() && sim::clock::paced() >= paced) {
                makerbasic54_strategy.step(makerbasic54.orders());
                ++makerbasic54_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_makerbasic54.gaps() > 0) std::printf("cme-makerbasic54: %llu gap(s) on gateway54 -> makerbasic54 — messages were lost\n", (unsigned long long)to_makerbasic54.gaps());
        std::printf("cme-makerbasic54: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)makerbasic54.entered(), (unsigned long long)makerbasic54.canceled(), makerbasic54_ticks);

        return 0;
    }
};

}  // namespace program
