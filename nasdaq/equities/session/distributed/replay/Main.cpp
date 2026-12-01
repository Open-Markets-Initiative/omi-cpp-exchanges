// Generated Nasdaq Stock Market Session trader Replay — one component, one process.
// 
// It speaks the venue's own order entry, as a client session like any other; its bytes
// reach the gateway over a link of its own rather than order entry.

#include "traders/Orders.hpp"
#include "traders/CaptureQuotes.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <string_view>
#include <thread>
#include <type_traits>

namespace {
// Interrupted by the launcher stopping the venue; the handler only asks.
std::atomic<bool> running{true};
void on_interrupt(int) { running.store(false, std::memory_order_release); }
}

int main(int argc, char** argv) {
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);

    try {
        sim::RuntimeConfig cfg = sim::load_config(argc, argv);

        // The links, attached the way their names say.
        sim::MessageSocket to_replay("gatewayreplay -> replay", sim::MessageSocket::End::Reads, cfg.to_replay_link.host, cfg.to_replay_link.port);
        sim::MessageSocket from_replay("replay -> gatewayreplay", sim::MessageSocket::End::Writes, cfg.from_replay_link.host, cfg.from_replay_link.port);

        auto replay_send = [&](const char* b, std::size_t n) { sim::write_blocking(from_replay, b, n); };
        sim::traders::Trader<decltype(replay_send)> replay("Replay", "REPLAY", "replay0000", replay_send);
        replay.orders().trade(sim::instruments[0]);
        // Replay takes its orders from a capture of Nasdaq.NsmEquities.TotalView.Itch.v5.0.2026: what that market showed,
        // posted here as this trader's own orders. A capture it cannot read leaves it quiet.
        sim::traders::Capture replay_capture("captures/TotalView.pcap");
        if (!replay_capture.ok())
            std::printf("nasdaq-simulator: trader Replay has no orders — captures/TotalView.pcap %s\n", replay_capture.error().c_str());
        sim::traders::CaptureQuotes replay_read(replay_capture);
        sim::traders::CaptureMaker<std::remove_reference_t<decltype(replay.orders())>> replay_strategy(replay_read.quotes(), /*quotes*/4);
        int replay_ticks = 0;
        std::chrono::steady_clock::time_point replay_paced{};   // when a served trader next orders
        replay.login();

        std::printf("nasdaq-replay: trading as %s\n", replay.name().c_str());

        // A step a trader does not take is a step it had nothing to do: it reads what the
        // venue said, and acts only once it is admitted.
        auto paced = std::chrono::steady_clock::now();   // when it next orders
        sim::Stopping stopping("nasdaq-replay");
        auto finished = [&] {
            return to_replay.finished(false)
                && from_replay.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_replay.read([&](std::string_view bytes) { replay.on_bytes(bytes.data(), bytes.size()); }) || worked;
            from_replay.deliver();
            replay.tick();   // its session's heartbeats, and the venue gone silent
            if (replay.logged_in() && std::chrono::steady_clock::now() >= paced) {
                replay_strategy.step(replay.orders());
                ++replay_ticks;
                paced = std::chrono::steady_clock::now() + std::chrono::milliseconds(50);
            } else if (!worked) {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }

        if (to_replay.gaps() > 0) std::printf("nasdaq-replay: %llu gap(s) on gatewayreplay -> replay — messages were lost\n", (unsigned long long)to_replay.gaps());
        std::printf("nasdaq-replay: stopped — entered %llu, canceled %llu over %d turn(s)\n",
                    (unsigned long long)replay.entered(), (unsigned long long)replay.canceled(), replay_ticks);
        if (replay.silences() > 0)
            std::printf("nasdaq-replay: the venue went silent on it %llu time(s); %s\n",
                        (unsigned long long)replay.silences(), replay.logged_in() ? "logged in again" : "not logged in again");
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-replay: %s\n", problem.what());
        return 1;
    }

    return 0;
}
