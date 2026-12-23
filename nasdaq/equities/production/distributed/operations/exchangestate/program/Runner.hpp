#pragma once

// Generated Nasdaq Stock Market Production exchange state — one component, one process.
// 
// It keeps what each trading day leaves for the next, and says it back to each engine's sequencer as the
// next day starts, as the single binary's does; only the links differ, and those are sockets, dialled where the configuration says each component is.

#include "exchange_state/ExchangeState.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstddef>
#include <cstdio>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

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

// The exchange state's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket to_exchangestate_sequencera("sequencera -> exchangestate", sim::IpcSocket::End::Reads, cfg.to_exchangestate_sequencera_link.host, cfg.to_exchangestate_sequencera_link.port);
        sim::IpcSocket to_exchangestate_sequencerb("sequencerb -> exchangestate", sim::IpcSocket::End::Reads, cfg.to_exchangestate_sequencerb_link.host, cfg.to_exchangestate_sequencerb_link.port);
        sim::IpcSocket to_exchangestate_outbound("outbound -> exchangestate", sim::IpcSocket::End::Reads, cfg.to_exchangestate_outbound_link.host, cfg.to_exchangestate_outbound_link.port);
        sim::IpcSocket from_exchangestatea("exchangestate -> sequencera", sim::IpcSocket::End::Writes, cfg.from_exchangestatea_link.host, cfg.from_exchangestatea_link.port);
        sim::IpcSocket from_exchangestateb("exchangestate -> sequencerb", sim::IpcSocket::End::Writes, cfg.from_exchangestateb_link.host, cfg.from_exchangestateb_link.port);

        auto emit = [&](std::size_t engine, const char* b, std::size_t n) { switch (engine) { case 0: sim::write_blocking(from_exchangestatea, b, n); break; case 1: sim::write_blocking(from_exchangestateb, b, n); break; default: break; } };
        sim::components::ExchangeState<decltype(emit)> exchange_state(emit, cfg.exchange_state_directory, cfg.exchange_state_from, std::vector<std::string>{ "engine", "engine" }, std::vector<std::string>{  }, std::vector<sim::components::ExchangeStateTwin>{  });
        std::printf("nasdaq-exchangestate: keeping the day's exchange state in %s\n", cfg.exchange_state_directory.empty() ? "nothing" : cfg.exchange_state_directory.c_str());

        // Each link read in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-exchangestate");
        auto finished = [&] {
            return to_exchangestate_sequencera.finished(false)
                && to_exchangestate_sequencerb.finished(false)
                && to_exchangestate_outbound.finished(false)
                && from_exchangestatea.flushed()
                && from_exchangestateb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_exchangestate_sequencera.read([&](std::string_view message) { exchange_state.heard(message); }) || worked;
            worked = to_exchangestate_sequencerb.read([&](std::string_view message) { exchange_state.heard(message); }) || worked;
            worked = to_exchangestate_outbound.read([&](std::string_view message) { exchange_state.heard(message); }) || worked;
            from_exchangestatea.deliver();
            from_exchangestateb.deliver();
            if (!worked) { std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
        }

        if (to_exchangestate_sequencera.gaps() > 0) std::printf("nasdaq-exchangestate: %llu gap(s) on sequencera -> exchangestate — messages were lost\n", (unsigned long long)to_exchangestate_sequencera.gaps());
        if (to_exchangestate_sequencerb.gaps() > 0) std::printf("nasdaq-exchangestate: %llu gap(s) on sequencerb -> exchangestate — messages were lost\n", (unsigned long long)to_exchangestate_sequencerb.gaps());
        if (to_exchangestate_outbound.gaps() > 0) std::printf("nasdaq-exchangestate: %llu gap(s) on outbound -> exchangestate — messages were lost\n", (unsigned long long)to_exchangestate_outbound.gaps());
        std::printf("nasdaq-exchangestate: stopped — said %zu day(s) back, %zu order(s) the last\n", exchange_state.said(), exchange_state.carried());

        return 0;
    }
};

}  // namespace program
