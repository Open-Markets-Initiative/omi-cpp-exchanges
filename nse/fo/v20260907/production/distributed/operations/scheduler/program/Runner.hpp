#pragma once

// Generated Nse Futures and Options Production trading day — one component, one process.
// 
// It asks the engine for each change of phase on the clock, and what the auction collecting
// would cross at, over a link of its own.

#include "day/Day.hpp"
#include "restart/Restart.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <thread>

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

// The trading day's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        // The day's times, and where its link goes when that is a socket.
        const sim::RuntimeConfig& cfg = options.config;

        // The link, attached the way its name says.
        sim::IpcSocket from_operations_day("operations -> scheduler", sim::IpcSocket::End::Reads, cfg.from_operations_day_link.host, cfg.from_operations_day_link.port);
        sim::IpcSocket from_day("scheduler -> sequencer", sim::IpcSocket::End::Writes, cfg.from_day_link.host, cfg.from_day_link.port);
        sim::IpcSocket from_day_operations("scheduler -> operations", sim::IpcSocket::End::Writes, cfg.from_day_operations_link.host, cfg.from_day_operations_link.port);

        auto emit = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::trading_day_inbound_sequencer>(from_day, b, n); };
        // Market operations, answered each decision on the market state it asked.
        auto answer = [&](const char* b, std::size_t n) { sim::routes::carry<sim::routes::trading_day_market_operations>(from_day_operations, b, n); };
        sim::components::Day<decltype(emit), decltype(answer)> day(emit, answer);
        day.within(cfg.day_within);   // the seconds each change may be asked for at random past its time
        day.off(cfg.day_off);   // the changes the settings turn off for the run
        // From when its day started: kept the first time, so a venue started again carries its day on
        // rather than starting it over.
        day.serve(cfg.day_at, sim::restart::day_started(cfg.restart_day));
        // The halts it decided before the venue stopped, read back from the sequenced stream its first engine's
        // sequencer journals, so a lift asked now finds the halt the boards still hold.
        const std::size_t read_back = sim::restart::read_journal(cfg.restart_journal, [&](std::string_view m) { day.recovered(m); });
        std::printf("nse-scheduler: read back %zu sequenced message(s), %zu halt(s) open\n", read_back, day.open());
        std::printf("nse-scheduler: serving the day, %zu change(s)\n", day.due());

        // A pass with nothing due is a pass the day had nothing to ask; it waits a moment rather than spin.
        sim::Stopping stopping("nse-scheduler");
        auto finished = [&] {
            return from_operations_day.finished(false)
                && from_day.flushed()
                && from_day_operations.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = day.step();
            worked = from_operations_day.read([&](std::string_view message) { day.heard(message); }) || worked;
            if (day.due() > 0 && day.asked() == day.due()) day.close();   // the halts still open lifted once its day has ended
            from_day.deliver();
            from_day_operations.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        if (from_operations_day.gaps() > 0) std::printf("nse-scheduler: %llu gap(s) on operations -> scheduler — messages were lost\n", (unsigned long long)from_operations_day.gaps());
        std::printf("nse-scheduler: stopped — asked %zu of %zu change(s)\n", day.asked(), day.due());
        std::printf("nse-scheduler: decided %llu, %zu halt(s) open\n", static_cast<unsigned long long>(day.decided()), day.open());

        return 0;
    }
};

}  // namespace program
