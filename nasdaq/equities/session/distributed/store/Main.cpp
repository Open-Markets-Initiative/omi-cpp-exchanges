// Generated Nasdaq Stock Market Session instrument store — one component, one process.
// 
// It says each instrument the venue lists, once, to the sequencer of the engine that trades it, as the
// single binary's does; only the links differ, and those are sockets, dialled where the configuration says each component is.

#include "store/Store.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstddef>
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
        sim::IpcSocket from_storea("store -> sequencera", sim::IpcSocket::End::Writes, cfg.from_storea_link.host, cfg.from_storea_link.port);
        sim::IpcSocket from_storeb("store -> sequencerb", sim::IpcSocket::End::Writes, cfg.from_storeb_link.host, cfg.from_storeb_link.port);

        auto emit = [&](std::size_t, const char* b, std::size_t n) { sim::write_blocking(from_storea, b, n); sim::write_blocking(from_storeb, b, n); };
        sim::components::Store<decltype(emit)> store(emit, sim::components::listed_or_stop(cfg.instruments_file, cfg.instruments_select));
        std::printf("nasdaq-store: listing %zu instrument(s)\n", store.listed());

        // Everything said on the first pass; after it, only what a link still owes its reader is handed on.
        sim::Stopping stopping("nasdaq-store");
        auto finished = [&] {
            return from_storea.flushed()
                && from_storeb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = store.step();
            from_storea.deliver();
            from_storeb.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        std::printf("nasdaq-store: stopped — said %zu of %zu instrument(s)\n", store.said(), store.listed());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-store: %s\n", problem.what());
        return 1;
    }

    return 0;
}
