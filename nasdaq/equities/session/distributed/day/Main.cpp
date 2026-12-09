// Generated Nasdaq Stock Market Session trading day — one component, one process.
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
#include <exception>
#include <thread>

namespace {
// Interrupted by the launcher stopping the venue; the handler only asks.
std::atomic<bool> running{true};
void on_interrupt(int) { running.store(false, std::memory_order_release); }
}

int main(int argc, char** argv) {
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);

    try {
        // The day's times, and where its link goes when that is a socket.
        sim::RuntimeConfig cfg = sim::load_config(argc, argv);

        // The link, attached the way its name says.
        sim::IpcSocket from_daya("day -> sequencera", sim::IpcSocket::End::Writes, cfg.from_daya_link.host, cfg.from_daya_link.port);
        sim::IpcSocket from_dayb("day -> sequencerb", sim::IpcSocket::End::Writes, cfg.from_dayb_link.host, cfg.from_dayb_link.port);
        sim::IpcSocket from_day_outbound("day -> outbound", sim::IpcSocket::End::Writes, cfg.from_day_outbound_link.host, cfg.from_day_outbound_link.port);

        auto emit = [&](const char* b, std::size_t n) { if (n > 2 && b[2] == sim::IpcType::BreakTrade) { sim::write_blocking(from_day_outbound, b, n); return; } sim::write_blocking(from_daya, b, n); sim::write_blocking(from_dayb, b, n); };
        sim::components::Day<decltype(emit)> day(emit);
        day.books(cfg.book_every == "phase");   // whether it asks for the engine's book after each change of phase
        { char* rest = nullptr; const long long each = std::strtoll(cfg.book_every.c_str(), &rest, 10); if (rest != cfg.book_every.c_str() && *rest == '\0') day.books_each(each); }   // or every so many milliseconds
        day.every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        day.off(cfg.day_off);   // the changes the settings turn off for the run
        day.serve(cfg.day_at);
        day.supervise(cfg.supervisor_port);   // a supervisor's requests, where the settings give a port
        std::printf("nasdaq-day: serving the day, %zu change(s)\n", day.due());

        // A pass with nothing due is a pass the day had nothing to ask; it waits a moment rather than spin.
        sim::Stopping stopping("nasdaq-day");
        auto finished = [&] {
            return from_daya.flushed()
                && from_dayb.flushed()
                && from_day_outbound.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = day.step();
            from_daya.deliver();
            from_dayb.deliver();
            from_day_outbound.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        std::printf("nasdaq-day: stopped — asked %zu of %zu change(s)\n", day.asked(), day.due());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-day: %s\n", problem.what());
        return 1;
    }

    return 0;
}
