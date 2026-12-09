// Generated Investors Exchange Equities Production market operations — one component, one process.
// 
// It takes the venue's supervisor's requests and puts each in order with the orders bound for the
// engines, over a link of its own.

#include "operations/Operations.hpp"
#include "run/SocketLink.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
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
        // The supervisor's port, and where its links go when they are sockets.
        sim::RuntimeConfig cfg = sim::load_config(argc, argv);

        // The links, attached the way their names say.
        sim::IpcSocket from_operations("operations -> sequencer", sim::IpcSocket::End::Writes, cfg.from_operations_link.host, cfg.from_operations_link.port);

        // What the supervisor asks, written to each link: the outbound sequencer's, or every engine's sequencer's.
        auto emit = [&](const char* b, std::size_t n) { sim::write_blocking(from_operations, b, n); };
        sim::components::Operations<decltype(emit)> operations(emit);
        operations.supervise(cfg.supervisor_port);   // the supervisor's requests, where the settings give a port
        std::printf("iex-operations: taking the supervisor's requests\n");

        // A pass with nothing asked waits a moment rather than spin.
        sim::Stopping stopping("iex-operations");
        auto finished = [&] {
            return from_operations.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = operations.step();
            from_operations.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        std::printf("iex-operations: stopped — asked %zu, refused %zu\n", operations.asked(), operations.refused());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "iex-operations: %s\n", problem.what());
        return 1;
    }

    return 0;
}
