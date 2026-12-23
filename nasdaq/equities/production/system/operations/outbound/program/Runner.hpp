#pragma once

// Generated Nasdaq Stock Market Production outbound sequencer — one component, one process.
// 
// Every engine's events pass through it to the gateways and the feeds, the venue's matches numbered
// once in the order it passes them on. Its links are rings in shared memory that the venue's launcher created.

#include "outbound/Outbound.hpp"
#include "protocols/ipc/Routes.hpp"
#include "run/SharedRing.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <thread>
#include <stdexcept>
#include <string>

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

// The outbound sequencer's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcRing from_operations_outbound("operations -> outbound", sim::IpcRing::End::Reads);
        sim::IpcRing to_outbounda("boarda -> outbound", sim::IpcRing::End::Reads);
        sim::IpcRing to_outboundb("boardb -> outbound", sim::IpcRing::End::Reads);
        sim::IpcRing from_outbounda("outbound -> sequencera", sim::IpcRing::End::Writes);
        sim::IpcRing from_outboundb("outbound -> sequencerb", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewaymakerbasic("outbound -> gatewaymakerbasic", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewaytakerbasic("outbound -> gatewaytakerbasic", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewayreplay("outbound -> gatewayreplay", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewayrequests("outbound -> gatewayrequests", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewaymakersecond("outbound -> gatewaymakersecond", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewaytakersecond("outbound -> gatewaytakersecond", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewayfixmakerorders("outbound -> gatewayfixmakerorders", sim::IpcRing::End::Writes);
        sim::IpcRing to_clients_gatewayfixtakerorders("outbound -> gatewayfixtakerorders", sim::IpcRing::End::Writes);
        sim::IpcRing to_totalview("outbound -> totalview", sim::IpcRing::End::Writes);
        sim::IpcRing to_exchangestate_outbound("outbound -> exchangestate", sim::IpcRing::End::Writes);

        // Everything it tells, kept as it tells it: what a reference replay of the day's journals is held to.
        const std::string kept_told = cfg.restart_told;
        std::FILE* told_file = std::fopen(kept_told.c_str(), "ab");
        if (told_file == nullptr) throw std::runtime_error("cannot write " + kept_told);

        std::uint64_t wrote_totalview = 0;   // how many messages it wrote to totalview, as the route carries them
        // Everything it passes on goes to every gateway and feed; an engine is asked to break a match on its sequencer's link.
        auto tell = [&](const char* bytes, std::size_t length) {
            std::fwrite(bytes, 1, length, told_file);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewaymakerbasic, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewaytakerbasic, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewayreplay, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewayrequests, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewaymakersecond, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewaytakersecond, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewayfixmakerorders, bytes, length);
            sim::routes::carry<sim::routes::complete_outbound_sequencer_ouch_gateway>(to_clients_gatewayfixtakerorders, bytes, length);
            if (sim::routes::carry<sim::routes::complete_outbound_sequencer_total_view_feed>(to_totalview, bytes, length)) ++wrote_totalview;
            if (sim::exchange_state::is_exchange_state(std::string_view(bytes, length))) sim::routes::carry<sim::routes::complete_outbound_sequencer_exchange_state>(to_exchangestate_outbound, bytes, length);   // the exchange state hears only what is carried
        };
        auto broke = [&](std::size_t engine, const char* bytes, std::size_t length) { switch (engine) { case 1: sim::routes::carry<sim::routes::complete_outbound_sequencer_inbound_sequencer>(from_outbounda, bytes, length); break; case 2: sim::routes::carry<sim::routes::complete_outbound_sequencer_inbound_sequencer>(from_outboundb, bytes, length); break; default: break; } };
        sim::components::Outbound<decltype(tell), decltype(broke)> outbound(tell, broke);
        // It keeps the order it passes on in, and carries on the day a journal already there holds, as the
        // engines make it again from their sequencers' journals.
        outbound.keep(cfg.restart_outbound);

        std::printf("nasdaq-outbound: passing on, 3 in, 12 out\n");

        // A message off each engine in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-outbound");
        auto finished = [&] {
            return from_operations_outbound.finished(true)
                && to_outbounda.finished(false)
                && to_outboundb.finished(false)
                && from_outbounda.flushed()
                && from_outboundb.flushed()
                && to_clients_gatewaymakerbasic.flushed()
                && to_clients_gatewaytakerbasic.flushed()
                && to_clients_gatewayreplay.flushed()
                && to_clients_gatewayrequests.flushed()
                && to_clients_gatewaymakersecond.flushed()
                && to_clients_gatewaytakersecond.flushed()
                && to_clients_gatewayfixmakerorders.flushed()
                && to_clients_gatewayfixtakerorders.flushed()
                && to_totalview.flushed()
                && to_exchangestate_outbound.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = from_operations_outbound.read([&](std::string_view message) { outbound.asked(message); }) || worked;
            worked = to_outbounda.read([&](std::string_view message) { outbound.heard(1, 0, message); }) || worked;
            worked = to_outboundb.read([&](std::string_view message) { outbound.heard(2, 0, message); }) || worked;
            outbound.release();   // the order it passed on in this pass kept, and then what it passed on told
            from_outbounda.deliver();
            from_outboundb.deliver();
            to_clients_gatewaymakerbasic.deliver();
            to_clients_gatewaytakerbasic.deliver();
            to_clients_gatewayreplay.deliver();
            to_clients_gatewayrequests.deliver();
            to_clients_gatewaymakersecond.deliver();
            to_clients_gatewaytakersecond.deliver();
            to_clients_gatewayfixmakerorders.deliver();
            to_clients_gatewayfixtakerorders.deliver();
            to_totalview.deliver();
            to_exchangestate_outbound.deliver();
            if (worked) std::fflush(told_file);   // and what it told
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        outbound.report();   // an engine still held at a venue-wide moment, said loudly
        std::fclose(told_file);
        std::printf("nasdaq-outbound: stopped — %llu passed on, %llu told\n", (unsigned long long)outbound.passed(), (unsigned long long)outbound.told());
        std::printf("nasdaq-outbound: wrote to totalview — %llu messages\n", (unsigned long long)wrote_totalview);

        return 0;
    }
};

}  // namespace program
