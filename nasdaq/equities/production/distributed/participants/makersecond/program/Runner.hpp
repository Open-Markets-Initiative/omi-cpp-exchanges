#pragma once

// Generated Nasdaq Stock Market Production trader MakerSecond — one component, one process.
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
        sim::MessageSocket to_makersecond("gatewaymakersecond -> makersecond", sim::MessageSocket::End::Reads, cfg.to_makersecond_link.host, cfg.to_makersecond_link.port);
        sim::MessageSocket from_makersecond("makersecond -> gatewaymakersecond", sim::MessageSocket::End::Writes, cfg.from_makersecond_link.host, cfg.from_makersecond_link.port);

        auto makersecond_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_makersecond, b, n); };
        sim::traders::Trader<decltype(makersecond_send)> makersecond("MakerSecond", "MAKER2", "maker20000", makersecond_send);
        makersecond.orders().trade(sim::instruments[1]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(makersecond.orders())>> makersecond_strategy(/*mid*/10000, /*spread*/10, /*size*/100, /*levels*/3, /*tick*/1);
        int makersecond_ticks = 0;
        std::chrono::steady_clock::time_point makersecond_paced{};   // when a served trader next orders
        makersecond.login();

        std::printf("nasdaq-makersecond: trading as %s\n", makersecond.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("nasdaq-makersecond");
        auto finished = [&] {
            return to_makersecond.finished(false)
                && from_makersecond.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_makersecond.read([&](std::string_view bytes) { makersecond.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_makersecond.deliver();
            makersecond.tick();   // its session's heartbeats, and the venue gone silent
            if (makersecond.logged_in() && sim::clock::paced() >= paced) {
                makersecond_strategy.step(makersecond.orders());
                ++makersecond_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_makersecond.gaps() > 0) std::printf("nasdaq-makersecond: %llu gap(s) on gatewaymakersecond -> makersecond — messages were lost\n", (unsigned long long)to_makersecond.gaps());
        std::printf("nasdaq-makersecond: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)makersecond.entered(), (unsigned long long)makersecond.canceled(), makersecond_ticks);
        if (makersecond.silences() > 0)
            std::printf("nasdaq-makersecond: the venue went silent on it %llu time(s); %s\n",
                        (unsigned long long)makersecond.silences(), makersecond.logged_in() ? "logged in again" : "not logged in again");

        return 0;
    }
};

}  // namespace program
