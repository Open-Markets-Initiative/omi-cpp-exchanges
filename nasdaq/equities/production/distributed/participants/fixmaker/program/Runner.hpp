#pragma once

// Generated Nasdaq Stock Market Production trader FixMaker — one component, one process.
// 
// It speaks the venue's own order entry, as a client session like any other; its bytes
// reach the gateway over a link of its own rather than order entry.

#include "traders/fix/Orders.hpp"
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
        sim::MessageSocket to_fixmaker("gatewayfixmaker -> fixmaker", sim::MessageSocket::End::Reads, cfg.to_fixmaker_link.host, cfg.to_fixmaker_link.port);
        sim::MessageSocket from_fixmaker("fixmaker -> gatewayfixmaker", sim::MessageSocket::End::Writes, cfg.from_fixmaker_link.host, cfg.from_fixmaker_link.port);

        auto fixmaker_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_fixmaker, b, n); };
        sim::traders::fix::Trader<decltype(fixmaker_send)> fixmaker("FixMaker", "FIXMKR", "fixmkr0000", fixmaker_send);
        fixmaker.orders().trade(sim::instruments[1]);
        sim::traders::MakerBasic<std::remove_reference_t<decltype(fixmaker.orders())>> fixmaker_strategy(/*mid*/10000, /*spread*/40, /*size*/100, /*levels*/3, /*tick*/1);
        int fixmaker_ticks = 0;
        std::chrono::steady_clock::time_point fixmaker_paced{};   // when a served trader next orders
        // Served, it keeps its session's numbers, and logs on where a trader started before it left off.
        fixmaker.keep(cfg.restart_traders + ".fixmaker");
        fixmaker.login();

        std::printf("nasdaq-fixmaker: trading as %s\n", fixmaker.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("nasdaq-fixmaker");
        auto finished = [&] {
            return to_fixmaker.finished(false)
                && from_fixmaker.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_fixmaker.read([&](std::string_view bytes) { fixmaker.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_fixmaker.deliver();
            fixmaker.tick();   // its session's heartbeats, and the venue gone silent
            if (fixmaker.logged_in() && sim::clock::paced() >= paced) {
                fixmaker_strategy.step(fixmaker.orders());
                ++fixmaker_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_fixmaker.gaps() > 0) std::printf("nasdaq-fixmaker: %llu gap(s) on gatewayfixmaker -> fixmaker — messages were lost\n", (unsigned long long)to_fixmaker.gaps());
        std::printf("nasdaq-fixmaker: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)fixmaker.entered(), (unsigned long long)fixmaker.canceled(), fixmaker_ticks);

        return 0;
    }
};

}  // namespace program
