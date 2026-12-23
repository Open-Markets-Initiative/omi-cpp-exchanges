#pragma once

// Generated Cme Globex Complete trading day — one component, one process.
// 
// It asks the engine for each change of phase on the clock, and what the auction collecting
// would cross at, over a link of its own.

#include "day/Day.hpp"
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
        sim::IpcSocket from_day64("scheduler -> sequencer64", sim::IpcSocket::End::Writes, cfg.from_day64_link.host, cfg.from_day64_link.port);
        sim::IpcSocket from_day54("scheduler -> sequencer54", sim::IpcSocket::End::Writes, cfg.from_day54_link.host, cfg.from_day54_link.port);
        sim::IpcSocket from_day50("scheduler -> sequencer50", sim::IpcSocket::End::Writes, cfg.from_day50_link.host, cfg.from_day50_link.port);
        sim::IpcSocket from_day82("scheduler -> sequencer82", sim::IpcSocket::End::Writes, cfg.from_day82_link.host, cfg.from_day82_link.port);
        sim::IpcSocket from_day52("scheduler -> sequencer52", sim::IpcSocket::End::Writes, cfg.from_day52_link.host, cfg.from_day52_link.port);
        sim::IpcSocket from_day56("scheduler -> sequencer56", sim::IpcSocket::End::Writes, cfg.from_day56_link.host, cfg.from_day56_link.port);
        sim::IpcSocket from_day58("scheduler -> sequencer58", sim::IpcSocket::End::Writes, cfg.from_day58_link.host, cfg.from_day58_link.port);
        sim::IpcSocket from_day60("scheduler -> sequencer60", sim::IpcSocket::End::Writes, cfg.from_day60_link.host, cfg.from_day60_link.port);
        sim::IpcSocket from_day61("scheduler -> sequencer61", sim::IpcSocket::End::Writes, cfg.from_day61_link.host, cfg.from_day61_link.port);
        sim::IpcSocket from_day62("scheduler -> sequencer62", sim::IpcSocket::End::Writes, cfg.from_day62_link.host, cfg.from_day62_link.port);
        sim::IpcSocket from_day68("scheduler -> sequencer68", sim::IpcSocket::End::Writes, cfg.from_day68_link.host, cfg.from_day68_link.port);
        sim::IpcSocket from_day70("scheduler -> sequencer70", sim::IpcSocket::End::Writes, cfg.from_day70_link.host, cfg.from_day70_link.port);
        sim::IpcSocket from_day71("scheduler -> sequencer71", sim::IpcSocket::End::Writes, cfg.from_day71_link.host, cfg.from_day71_link.port);
        sim::IpcSocket from_day72("scheduler -> sequencer72", sim::IpcSocket::End::Writes, cfg.from_day72_link.host, cfg.from_day72_link.port);
        sim::IpcSocket from_day74("scheduler -> sequencer74", sim::IpcSocket::End::Writes, cfg.from_day74_link.host, cfg.from_day74_link.port);
        sim::IpcSocket from_day76("scheduler -> sequencer76", sim::IpcSocket::End::Writes, cfg.from_day76_link.host, cfg.from_day76_link.port);
        sim::IpcSocket from_day78("scheduler -> sequencer78", sim::IpcSocket::End::Writes, cfg.from_day78_link.host, cfg.from_day78_link.port);
        sim::IpcSocket from_day80("scheduler -> sequencer80", sim::IpcSocket::End::Writes, cfg.from_day80_link.host, cfg.from_day80_link.port);
        sim::IpcSocket from_day84("scheduler -> sequencer84", sim::IpcSocket::End::Writes, cfg.from_day84_link.host, cfg.from_day84_link.port);
        sim::IpcSocket from_day88("scheduler -> sequencer88", sim::IpcSocket::End::Writes, cfg.from_day88_link.host, cfg.from_day88_link.port);
        sim::IpcSocket from_day90("scheduler -> sequencer90", sim::IpcSocket::End::Writes, cfg.from_day90_link.host, cfg.from_day90_link.port);

        auto emit = [&](const char* b, std::size_t n) { sim::write_blocking(from_day64, b, n); sim::write_blocking(from_day54, b, n); sim::write_blocking(from_day50, b, n); sim::write_blocking(from_day82, b, n); sim::write_blocking(from_day52, b, n); sim::write_blocking(from_day56, b, n); sim::write_blocking(from_day58, b, n); sim::write_blocking(from_day60, b, n); sim::write_blocking(from_day61, b, n); sim::write_blocking(from_day62, b, n); sim::write_blocking(from_day68, b, n); sim::write_blocking(from_day70, b, n); sim::write_blocking(from_day71, b, n); sim::write_blocking(from_day72, b, n); sim::write_blocking(from_day74, b, n); sim::write_blocking(from_day76, b, n); sim::write_blocking(from_day78, b, n); sim::write_blocking(from_day80, b, n); sim::write_blocking(from_day84, b, n); sim::write_blocking(from_day88, b, n); sim::write_blocking(from_day90, b, n); };
        sim::components::Day<decltype(emit)> day(emit);
        day.off(cfg.day_off);   // the changes the settings turn off for the run
        day.serve(cfg.day_at);
        std::printf("cme-scheduler: serving the day, %zu change(s)\n", day.due());

        // A pass with nothing due is a pass the day had nothing to ask; it waits a moment rather than spin.
        sim::Stopping stopping("cme-scheduler");
        auto finished = [&] {
            return from_day64.flushed()
                && from_day54.flushed()
                && from_day50.flushed()
                && from_day82.flushed()
                && from_day52.flushed()
                && from_day56.flushed()
                && from_day58.flushed()
                && from_day60.flushed()
                && from_day61.flushed()
                && from_day62.flushed()
                && from_day68.flushed()
                && from_day70.flushed()
                && from_day71.flushed()
                && from_day72.flushed()
                && from_day74.flushed()
                && from_day76.flushed()
                && from_day78.flushed()
                && from_day80.flushed()
                && from_day84.flushed()
                && from_day88.flushed()
                && from_day90.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = day.step();
            from_day64.deliver();
            from_day54.deliver();
            from_day50.deliver();
            from_day82.deliver();
            from_day52.deliver();
            from_day56.deliver();
            from_day58.deliver();
            from_day60.deliver();
            from_day61.deliver();
            from_day62.deliver();
            from_day68.deliver();
            from_day70.deliver();
            from_day71.deliver();
            from_day72.deliver();
            from_day74.deliver();
            from_day76.deliver();
            from_day78.deliver();
            from_day80.deliver();
            from_day84.deliver();
            from_day88.deliver();
            from_day90.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        std::printf("cme-scheduler: stopped — asked %zu of %zu change(s)\n", day.asked(), day.due());

        return 0;
    }
};

}  // namespace program
