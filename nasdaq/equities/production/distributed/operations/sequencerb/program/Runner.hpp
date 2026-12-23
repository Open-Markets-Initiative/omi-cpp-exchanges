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
        sim::IpcSocket from_storeb("store -> sequencerb", sim::IpcSocket::End::Reads, cfg.from_storeb_link.host, cfg.from_storeb_link.port);
        sim::IpcSocket from_exchangestateb("exchangestate -> sequencerb", sim::IpcSocket::End::Reads, cfg.from_exchangestateb_link.host, cfg.from_exchangestateb_link.port);
        sim::IpcSocket to_sequencerb_gatewaymakerbasic("gatewaymakerbasic -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaymakerbasic_link.host, cfg.to_sequencerb_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencerb_gatewaytakerbasic("gatewaytakerbasic -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaytakerbasic_link.host, cfg.to_sequencerb_gatewaytakerbasic_link.port);
        sim::IpcSocket to_sequencerb_gatewayreplay("gatewayreplay -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayreplay_link.host, cfg.to_sequencerb_gatewayreplay_link.port);
        sim::IpcSocket to_sequencerb_gatewayrequests("gatewayrequests -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayrequests_link.host, cfg.to_sequencerb_gatewayrequests_link.port);
        sim::IpcSocket to_sequencerb_gatewaymakersecond("gatewaymakersecond -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaymakersecond_link.host, cfg.to_sequencerb_gatewaymakersecond_link.port);
        sim::IpcSocket to_sequencerb_gatewaytakersecond("gatewaytakersecond -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaytakersecond_link.host, cfg.to_sequencerb_gatewaytakersecond_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixmakerorders("gatewayfixmakerorders -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayfixmakerorders_link.host, cfg.to_sequencerb_gatewayfixmakerorders_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixtakerorders("gatewayfixtakerorders -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayfixtakerorders_link.host, cfg.to_sequencerb_gatewayfixtakerorders_link.port);
        sim::IpcSocket from_outboundb("outbound -> sequencerb", sim::IpcSocket::End::Reads, cfg.from_outboundb_link.host, cfg.from_outboundb_link.port);
        sim::IpcSocket sequencedb("sequencerb -> boardb", sim::IpcSocket::End::Writes, cfg.sequencedb_link.host, cfg.sequencedb_link.port);
        sim::IpcSocket sequenced_standbyb("sequencerb -> standbyb", sim::IpcSocket::End::Writes, cfg.sequenced_standbyb_link.host, cfg.sequenced_standbyb_link.port);
        sim::IpcSocket to_exchangestate_sequencerb("sequencerb -> exchangestate", sim::IpcSocket::End::Writes, cfg.to_exchangestate_sequencerb_link.host, cfg.to_exchangestate_sequencerb_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(sequencedb, bytes, length);
            sim::routes::carry<sim::routes::complete_inbound_sequencer_matching_engine>(sequenced_standbyb, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);
        // It asks the exchange state for the day before, there being no day of the venue's own to ask: the
        // business date served, and the day before it. The exchange state says the day once, however many ask.
        struct ExchangeStateAsk { decltype(to_exchangestate_sequencerb)* link; void operator()(const char* b, std::size_t n) const { sim::routes::carry<sim::routes::complete_inbound_sequencer_exchange_state>(*link, b, n); } };
        ExchangeStateAsk exchange_state_ask{ &to_exchangestate_sequencerb };
        const auto today = std::chrono::floor<std::chrono::days>(sim::restart::day_started(cfg.restart_day));
        sim::exchange_state::emit_asked(exchange_state_ask, sim::exchange_state::dated(today), 0);
        // It keeps everything it hands the engine, and carries on the day a journal already there
        // holds, handed to the engine on its first pass.
        sequencer.keep(cfg.restart_journal + ".sequencerb");
        // The venue's schedule, put in order among what it reads: each change on the clock, at the seconds
        // its simulator.ini [schedule] gives, from when every instrument is in order.
        sequencer.schedule().books(cfg.book_every == "phase");   // whether it asks for the engine's book after each change of phase
        { char* rest = nullptr; const long long each = std::strtoll(cfg.book_every.c_str(), &rest, 10); if (rest != cfg.book_every.c_str() && *rest == '\0') sequencer.schedule().books_each(each); }   // or every so many milliseconds
        sequencer.schedule().every(cfg.clock_tick_milliseconds);   // how often the venue's time is sent its engine
        sequencer.schedule().off(cfg.day_off);   // the changes the settings turn off for a served day
        // Served, from when its day started: kept the first time, so a venue started again carries
        // its day on rather than starting it over.
        sequencer.serve(cfg.day_at, sim::restart::day_started(cfg.restart_day));
        std::printf("nasdaq-sequencerb: serving the schedule once every instrument is in order\n");

        std::printf("nasdaq-sequencerb: sequencing, 11 in, 3 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencerb");
        auto finished = [&] {
            return from_storeb.finished(true)
                && from_exchangestateb.finished(false)
                && to_sequencerb_gatewaymakerbasic.finished(false)
                && to_sequencerb_gatewaytakerbasic.finished(false)
                && to_sequencerb_gatewayreplay.finished(false)
                && to_sequencerb_gatewayrequests.finished(false)
                && to_sequencerb_gatewaymakersecond.finished(false)
                && to_sequencerb_gatewaytakersecond.finished(false)
                && to_sequencerb_gatewayfixmakerorders.finished(false)
                && to_sequencerb_gatewayfixtakerorders.finished(false)
                && from_outboundb.finished(false)
                && sequencedb.flushed()
                && sequenced_standbyb.flushed()
                && to_exchangestate_sequencerb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_storeb, from_exchangestateb, to_sequencerb_gatewaymakerbasic, to_sequencerb_gatewaytakerbasic, to_sequencerb_gatewayreplay, to_sequencerb_gatewayrequests, to_sequencerb_gatewaymakersecond, to_sequencerb_gatewaytakersecond, to_sequencerb_gatewayfixmakerorders, to_sequencerb_gatewayfixtakerorders, from_outboundb);
            sequencedb.deliver();
            sequenced_standbyb.deliver();
            to_exchangestate_sequencerb.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_storeb.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on store -> sequencerb — messages were lost\n", (unsigned long long)from_storeb.gaps());
        if (from_exchangestateb.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on exchangestate -> sequencerb — messages were lost\n", (unsigned long long)from_exchangestateb.gaps());
        if (to_sequencerb_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaymakerbasic -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaymakerbasic.gaps());
        if (to_sequencerb_gatewaytakerbasic.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaytakerbasic -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaytakerbasic.gaps());
        if (to_sequencerb_gatewayreplay.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayreplay -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayreplay.gaps());
        if (to_sequencerb_gatewayrequests.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayrequests -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayrequests.gaps());
        if (to_sequencerb_gatewaymakersecond.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaymakersecond -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaymakersecond.gaps());
        if (to_sequencerb_gatewaytakersecond.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaytakersecond -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaytakersecond.gaps());
        if (to_sequencerb_gatewayfixmakerorders.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayfixmakerorders -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayfixmakerorders.gaps());
        if (to_sequencerb_gatewayfixtakerorders.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayfixtakerorders -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayfixtakerorders.gaps());
        if (from_outboundb.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on outbound -> sequencerb — messages were lost\n", (unsigned long long)from_outboundb.gaps());
        std::printf("nasdaq-sequencerb: stopped — %llu sequenced, %zu of %zu scheduled change(s)\n", (unsigned long long)sequencer.sequenced(), sequencer.schedule().asked(), sequencer.schedule().due());

        return 0;
    }
};

}  // namespace program
