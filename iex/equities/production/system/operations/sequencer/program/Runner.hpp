#pragma once

// Generated Investors Exchange Equities Production sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are rings in shared memory that the venue's launcher created.

#include "sequencer/Sequencer.hpp"
#include "run/SharedRing.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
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

// The sequencer's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcRing from_store("store -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing from_exchangestate("exchangestate -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing from_operations("operations -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing from_listing("listing -> sequencer", sim::IpcRing::End::Reads);
        sim::IpcRing sequenced("sequencer -> engine", sim::IpcRing::End::Writes);
        sim::IpcRing to_exchangestate_sequencer("sequencer -> exchangestate", sim::IpcRing::End::Writes);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);
        // It asks the exchange state for the day before, there being no day of the venue's own to ask: the
        // business date served, and the day before it. The exchange state says the day once, however many ask.
        struct ExchangeStateAsk { decltype(to_exchangestate_sequencer)* link; void operator()(const char* b, std::size_t n) const { sim::write_blocking(*link, b, n); } };
        ExchangeStateAsk exchange_state_ask{ &to_exchangestate_sequencer };
        const auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
        sim::exchange_state::emit_asked(exchange_state_ask, sim::exchange_state::dated(today), 0);
        // The venue's schedule, put in order among what it reads: each change on the clock, at the seconds
        // its simulator.ini [schedule] gives, from when every instrument is in order.
        sequencer.schedule().books(cfg.book_every == "phase");   // whether it asks for the engine's book after each change of phase
        { char* rest = nullptr; const long long each = std::strtoll(cfg.book_every.c_str(), &rest, 10); if (rest != cfg.book_every.c_str() && *rest == '\0') sequencer.schedule().books_each(each); }   // or every so many milliseconds
        sequencer.schedule().every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        sequencer.schedule().off(cfg.day_off);   // the changes the settings turn off for a served day
        sequencer.serve(cfg.day_at);
        std::printf("iex-sequencer: serving the schedule once every instrument is in order\n");

        std::printf("iex-sequencer: sequencing, 6 in, 2 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("iex-sequencer");
        auto finished = [&] {
            return from_store.finished(true)
                && from_exchangestate.finished(false)
                && to_sequencer_gatewaymakerbasic.finished(false)
                && to_sequencer_gatewaytakerbasic.finished(false)
                && from_operations.finished(true)
                && from_listing.finished(true)
                && sequenced.flushed()
                && to_exchangestate_sequencer.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_store, from_exchangestate, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, from_operations, from_listing);
            sequenced.deliver();
            to_exchangestate_sequencer.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        std::printf("iex-sequencer: stopped — %llu sequenced, %zu of %zu scheduled change(s)\n", (unsigned long long)sequencer.sequenced(), sequencer.schedule().asked(), sequencer.schedule().due());

        return 0;
    }
};

}  // namespace program
