// Generated Nse Futures and Options Session matching engine — one component, one process.
// 
// The book and the orders it matches are the same ones the single binary runs; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "engine/Engine.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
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
        sim::RuntimeConfig cfg = sim::load_config(argc, argv);

        // The links, attached the way their names say.
        sim::IpcSocket to_engine("gateway -> engine", sim::IpcSocket::End::Reads, cfg.to_engine_link.host, cfg.to_engine_link.port);
        sim::IpcSocket to_engine_gatewaynnfdirect("gatewaynnfdirect -> engine", sim::IpcSocket::End::Reads, cfg.to_engine_gatewaynnfdirect_link.host, cfg.to_engine_gatewaynnfdirect_link.port);
        sim::IpcSocket from_day("day -> engine", sim::IpcSocket::End::Reads, cfg.from_day_link.host, cfg.from_day_link.port);
        sim::IpcSocket to_clients("engine -> gateway", sim::IpcSocket::End::Writes, cfg.to_clients_link.host, cfg.to_clients_link.port);
        sim::IpcSocket to_clients_gatewaynnfdirect("engine -> gatewaynnfdirect", sim::IpcSocket::End::Writes, cfg.to_clients_gatewaynnfdirect_link.host, cfg.to_clients_gatewaynnfdirect_link.port);
        sim::IpcSocket to_mtbt("engine -> mtbt", sim::IpcSocket::End::Writes, cfg.to_mtbt_link.host, cfg.to_mtbt_link.port);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_clients, bytes, length);
            sim::write_blocking(to_clients_gatewaynnfdirect, bytes, length);
            sim::write_blocking(to_mtbt, bytes, length);
        };

        sim::components::Engine<decltype(emit)> engine(emit, trades);

        std::printf("nse-engine: matching, 3 in, 3 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nse-engine");
        auto finished = [&] {
            return to_engine.finished(false)
                && to_engine_gatewaynnfdirect.finished(false)
                && from_day.finished(true)
                && to_clients.flushed()
                && to_clients_gatewaynnfdirect.flushed()
                && to_mtbt.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(to_engine) || worked;
            worked = engine.step(to_engine_gatewaynnfdirect) || worked;
            worked = engine.step(from_day) || worked;
            to_clients.deliver();
            to_clients_gatewaynnfdirect.deliver();
            to_mtbt.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_engine.gaps() > 0) std::printf("nse-engine: %llu gap(s) on gateway -> engine — messages were lost\n", (unsigned long long)to_engine.gaps());
        if (to_engine_gatewaynnfdirect.gaps() > 0) std::printf("nse-engine: %llu gap(s) on gatewaynnfdirect -> engine — messages were lost\n", (unsigned long long)to_engine_gatewaynnfdirect.gaps());
        if (from_day.gaps() > 0) std::printf("nse-engine: %llu gap(s) on day -> engine — messages were lost\n", (unsigned long long)from_day.gaps());
        std::printf("nse-engine: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nse-engine: %s\n", problem.what());
        return 1;
    }

    return 0;
}
