#pragma once

// Generated Nasdaq Stock Market Production trader MakerBasic — one component, one process.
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
        sim::MessageSocket to_makerbasic("gatewaymakerbasic -> makerbasic", sim::MessageSocket::End::Reads, cfg.to_makerbasic_link.host, cfg.to_makerbasic_link.port);
        sim::MessageSocket from_makerbasic("makerbasic -> gatewaymakerbasic", sim::MessageSocket::End::Writes, cfg.from_makerbasic_link.host, cfg.from_makerbasic_link.port);

        auto makerbasic_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makerbasic, b, n); };
        sim::traders::Trader<decltype(makerbasic_send)> makerbasic("MakerBasic", "MAKER1", "maker10000", makerbasic_send);
        makerbasic.orders().trade(sim::instruments[0]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makerbasic.orders())>> makerbasic_strategy(/*mid*/10000, /*spread*/10, /*size*/100, /*levels*/3, /*tick*/1);
        int makerbasic_ticks = 0;
        std::chrono::steady_clock::time_point makerbasic_paced{};   // when a served trader next orders
        makerbasic.login();

        std::printf("nasdaq-makerbasic: trading as %s\n", makerbasic.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("nasdaq-makerbasic");
        auto finished = [&] {
            return to_makerbasic.finished(false)
                && from_makerbasic.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_makerbasic.read([&](std::string_view bytes) { makerbasic.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_makerbasic.deliver();
            makerbasic.tick();   // its session's heartbeats, and the venue gone silent
            if (makerbasic.logged_in() && sim::clock::paced() >= paced) {
                makerbasic_strategy.step(makerbasic.orders());
                ++makerbasic_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_makerbasic.gaps() > 0) std::printf("nasdaq-makerbasic: %llu gap(s) on gatewaymakerbasic -> makerbasic — messages were lost\n", (unsigned long long)to_makerbasic.gaps());
        std::printf("nasdaq-makerbasic: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)makerbasic.entered(), (unsigned long long)makerbasic.canceled(), makerbasic_ticks);
        if (makerbasic.silences() > 0)
            std::printf("nasdaq-makerbasic: the venue went silent on it %llu time(s); %s\n",
                        (unsigned long long)makerbasic.silences(), makerbasic.logged_in() ? "logged in again" : "not logged in again");

        return 0;
    }
};

}  // namespace program
