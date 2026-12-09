// Generated Nasdaq Stock Market Session matching engine — one component, one process.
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
        sim::IpcSocket sequencedb("sequencerb -> engineb", sim::IpcSocket::End::Reads, cfg.sequencedb_link.host, cfg.sequencedb_link.port);
        sim::IpcSocket to_outboundb("engineb -> outbound", sim::IpcSocket::End::Writes, cfg.to_outboundb_link.host, cfg.to_outboundb_link.port);

        std::atomic<std::uint64_t> trades{0}, events{0};

        // Every event goes to each consumer, as it does in the single binary.
        auto emit = [&](const char* bytes, std::size_t length) {
            events.fetch_add(1, std::memory_order_relaxed);
            sim::write_blocking(to_outboundb, bytes, length);
        };

        matching::engine_place = 2;   // its place among the venue's engines, in each id it makes
        sim::components::Engine<decltype(emit), sim::engineb_instruments> engine(emit, trades);
        engine.dump(cfg.book_dump.empty() ? cfg.book_dump : cfg.book_dump + ".engineb");   // its own book, also written out where the settings name a file: this engine's own

        std::printf("nasdaq-engineb: matching, 1 in, 1 out\n");

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("nasdaq-engineb");
        auto finished = [&] {
            return sequencedb.finished(false)
                && to_outboundb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = engine.step(sequencedb) || worked;
            to_outboundb.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (sequencedb.gaps() > 0) std::printf("nasdaq-engineb: %llu gap(s) on sequencerb -> engineb — messages were lost\n", (unsigned long long)sequencedb.gaps());
        std::printf("nasdaq-engineb: stopped — %llu trades, %llu events\n",
                    (unsigned long long)trades.load(), (unsigned long long)events.load());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-engineb: %s\n", problem.what());
        return 1;
    }

    return 0;
}
