#pragma once

// Generated Nasdaq Stock Market Production trader Requests — one component, one process.
// 
// It speaks the venue's own order entry, as a client session like any other; its bytes
// reach the gateway over a link of its own rather than order entry.

#include "traders/Orders.hpp"
#include "traders/CaptureRequests.hpp"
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
        sim::MessageSocket to_requests("gatewayrequests -> requests", sim::MessageSocket::End::Reads, cfg.to_requests_link.host, cfg.to_requests_link.port);
        sim::MessageSocket from_requests("requests -> gatewayrequests", sim::MessageSocket::End::Writes, cfg.from_requests_link.host, cfg.from_requests_link.port);

        auto requests_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_requests, b, n); };
        sim::traders::Trader<decltype(requests_send)> requests("Requests", "ASKER1", "asker10000", requests_send);
        requests.orders().trade(sim::instruments[0]);
        // Requests takes its orders from a capture of this venue's own order entry: the requests a
        // client sent, replayed here as this trader's own. A capture it cannot read leaves it quiet.
        sim::traders::Capture requests_capture("captures/Ouch.pcap", sim::traders::Capture::every_side{});
        if (!requests_capture.ok())
            std::printf("nasdaq-simulator: trader Requests has no orders — captures/Ouch.pcap %s\n", requests_capture.error().c_str());
        sim::traders::CaptureRequests requests_read(requests_capture);
        sim::traders::CaptureReplay<std::remove_reference_t<decltype(requests.orders())>> requests_strategy(requests_read.requests(), /*quotes*/3);
        int requests_ticks = 0;
        std::chrono::steady_clock::time_point requests_paced{};   // when a served trader next orders
        requests.login();

        std::printf("nasdaq-requests: trading as %s\n", requests.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = sim::clock::paced();   // when it next orders, on the venue's time
        sim::Stopping stopping("nasdaq-requests");
        auto finished = [&] {
            return to_requests.finished(false)
                && from_requests.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_requests.read([&](std::string_view bytes) { requests.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_requests.deliver();
            requests.tick();   // its session's heartbeats, and the venue gone silent
            if (requests.logged_in() && sim::clock::paced() >= paced) {
                requests_strategy.step(requests.orders());
                ++requests_ticks;
                paced = sim::clock::paced() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::microseconds(5000 / sim::clock::speed()));
            }
        }

        if (to_requests.gaps() > 0) std::printf("nasdaq-requests: %llu gap(s) on gatewayrequests -> requests — messages were lost\n", (unsigned long long)to_requests.gaps());
        std::printf("nasdaq-requests: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)requests.entered(), (unsigned long long)requests.canceled(), requests_ticks);
        if (requests.silences() > 0)
            std::printf("nasdaq-requests: the venue went silent on it %llu time(s); %s\n",
                        (unsigned long long)requests.silences(), requests.logged_in() ? "logged in again" : "not logged in again");

        return 0;
    }
};

}  // namespace program
