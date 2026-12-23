#pragma once

// Generated Nasdaq Stock Market Production sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "sequencer/Sequencer.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SocketLink.hpp"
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
        sim::IpcSocket from_storea("store -> sequencera", sim::IpcSocket::End::Reads, cfg.from_storea_link.host, cfg.from_storea_link.port);
        sim::IpcSocket from_exchangestatea("exchangestate -> sequencera", sim::IpcSocket::End::Reads, cfg.from_exchangestatea_link.host, cfg.from_exchangestatea_link.port);
        sim::IpcSocket to_sequencera_gatewaymakerbasic("gatewaymakerbasic -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaymakerbasic_link.host, cfg.to_sequencera_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencera_gatewaytakerbasic("gatewaytakerbasic -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaytakerbasic_link.host, cfg.to_sequencera_gatewaytakerbasic_link.port);
        sim::IpcSocket to_sequencera_gatewayreplay("gatewayreplay -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayreplay_link.host, cfg.to_sequencera_gatewayreplay_link.port);
        sim::IpcSocket to_sequencera_gatewayrequests("gatewayrequests -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayrequests_link.host, cfg.to_sequencera_gatewayrequests_link.port);
        sim::IpcSocket to_sequencera_gatewaymakersecond("gatewaymakersecond -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaymakersecond_link.host, cfg.to_sequencera_gatewaymakersecond_link.port);
        sim::IpcSocket to_sequencera_gatewaytakersecond("gatewaytakersecond -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaytakersecond_link.host, cfg.to_sequencera_gatewaytakersecond_link.port);
        sim::IpcSocket to_sequencera_gatewayfixmakerorders("gatewayfixmakerorders -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayfixmakerorders_link.host, cfg.to_sequencera_gatewayfixmakerorders_link.port);
        sim::IpcSocket to_sequencera_gatewayfixtakerorders("gatewayfixtakerorders -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayfixtakerorders_link.host, cfg.to_sequencera_gatewayfixtakerorders_link.port);
        sim::IpcSocket from_outbounda("outbound -> sequencera", sim::IpcSocket::End::Reads, cfg.from_outbounda_link.host, cfg.from_outbounda_link.port);
        sim::IpcSocket sequenceda("sequencera -> boarda", sim::IpcSocket::End::Writes, cfg.sequenceda_link.host, cfg.sequenceda_link.port);
        sim::IpcSocket sequenced_standbya("sequencera -> standbya", sim::IpcSocket::End::Writes, cfg.sequenced_standbya_link.host, cfg.sequenced_standbya_link.port);
        sim::IpcSocket to_exchangestate_sequencera("sequencera -> exchangestate", sim::IpcSocket::End::Writes, cfg.to_exchangestate_sequencera_link.host, cfg.to_exchangestate_sequencera_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(sequenceda, bytes, length);
            sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(sequenced_standbya, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);
        // It asks the exchange state for the day before, there being no day of the venue's own to ask: the
        // business date served, and the day before it. The exchange state says the day once, however many ask.
        struct ExchangeStateAsk { decltype(to_exchangestate_sequencera)* link; void operator()(const char* b, std::size_t n) const { sim::routes::carry<sim::routes::complete_inbound_sequencer_exchange_state>(*link, b, n); } };
        ExchangeStateAsk exchange_state_ask{ &to_exchangestate_sequencera };
        const auto today = std::chrono::floor<std::chrono::days>(sim::restart::day_started(cfg.restart_day));
        sim::exchange_state::emit_asked(exchange_state_ask, sim::exchange_state::dated(today), 0);
        // It keeps everything it hands the engine, and carries on the day a journal already there
        // holds, handed to the engine on its first pass.
        sequencer.keep(cfg.restart_journal + ".sequencera");
        // The venue's schedule, put in order among what it reads: each change on the clock, at the seconds
        // its simulator.ini [schedule] gives, from when every instrument is in order.
        sequencer.schedule().books(cfg.book_every == "phase");   // whether it asks for the engine's book after each change of phase
        { char* rest = nullptr; const long long each = std::strtoll(cfg.book_every.c_str(), &rest, 10); if (rest != cfg.book_every.c_str() && *rest == '\0') sequencer.schedule().books_each(each); }   // or every so many milliseconds
        sequencer.schedule().every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        sequencer.schedule().off(cfg.day_off);   // the changes the settings turn off for a served day
        // Served, from when its day started: kept the first time, so a venue started again carries
        // its day on rather than starting it over.
        sequencer.serve(cfg.day_at, sim::restart::day_started(cfg.restart_day));
        std::printf("nasdaq-sequencera: serving the schedule once every instrument is in order\n");

        std::printf("nasdaq-sequencera: sequencing, 11 in, 3 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencera");
        auto finished = [&] {
            return from_storea.finished(true)
                && from_exchangestatea.finished(false)
                && to_sequencera_gatewaymakerbasic.finished(false)
                && to_sequencera_gatewaytakerbasic.finished(false)
                && to_sequencera_gatewayreplay.finished(false)
                && to_sequencera_gatewayrequests.finished(false)
                && to_sequencera_gatewaymakersecond.finished(false)
                && to_sequencera_gatewaytakersecond.finished(false)
                && to_sequencera_gatewayfixmakerorders.finished(false)
                && to_sequencera_gatewayfixtakerorders.finished(false)
                && from_outbounda.finished(false)
                && sequenceda.flushed()
                && sequenced_standbya.flushed()
                && to_exchangestate_sequencera.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_storea, from_exchangestatea, to_sequencera_gatewaymakerbasic, to_sequencera_gatewaytakerbasic, to_sequencera_gatewayreplay, to_sequencera_gatewayrequests, to_sequencera_gatewaymakersecond, to_sequencera_gatewaytakersecond, to_sequencera_gatewayfixmakerorders, to_sequencera_gatewayfixtakerorders, from_outbounda);
            sequenceda.deliver();
            sequenced_standbya.deliver();
            to_exchangestate_sequencera.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_storea.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on store -> sequencera — messages were lost\n", (unsigned long long)from_storea.gaps());
        if (from_exchangestatea.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on exchangestate -> sequencera — messages were lost\n", (unsigned long long)from_exchangestatea.gaps());
        if (to_sequencera_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaymakerbasic -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaymakerbasic.gaps());
        if (to_sequencera_gatewaytakerbasic.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaytakerbasic -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaytakerbasic.gaps());
        if (to_sequencera_gatewayreplay.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayreplay -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayreplay.gaps());
        if (to_sequencera_gatewayrequests.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayrequests -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayrequests.gaps());
        if (to_sequencera_gatewaymakersecond.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaymakersecond -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaymakersecond.gaps());
        if (to_sequencera_gatewaytakersecond.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaytakersecond -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaytakersecond.gaps());
        if (to_sequencera_gatewayfixmakerorders.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayfixmakerorders -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayfixmakerorders.gaps());
        if (to_sequencera_gatewayfixtakerorders.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayfixtakerorders -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayfixtakerorders.gaps());
        if (from_outbounda.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on outbound -> sequencera — messages were lost\n", (unsigned long long)from_outbounda.gaps());
        std::printf("nasdaq-sequencera: stopped — %llu sequenced, %zu of %zu scheduled change(s)\n", (unsigned long long)sequencer.sequenced(), sequencer.schedule().asked(), sequencer.schedule().due());

        return 0;
    }
};

}  // namespace program
