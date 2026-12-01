// Generated Nasdaq Stock Market Session sequencer — one component, one process.
// 
// It puts what is bound for its engine in one order, as the single binary's does; only
// the links differ, and those are sockets, dialled where the configuration says each component is.

#include "sequencer/Sequencer.hpp"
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
        sim::IpcSocket from_store("store -> sequencer", sim::IpcSocket::End::Reads, cfg.from_store_link.host, cfg.from_store_link.port);
        sim::IpcSocket to_sequencer_gatewaymakerbasic("gatewaymakerbasic -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaymakerbasic_link.host, cfg.to_sequencer_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencer_gatewaytakerbasic("gatewaytakerbasic -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaytakerbasic_link.host, cfg.to_sequencer_gatewaytakerbasic_link.port);
        sim::IpcSocket to_sequencer_gatewayreplay("gatewayreplay -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewayreplay_link.host, cfg.to_sequencer_gatewayreplay_link.port);
        sim::IpcSocket to_sequencer_gatewayrequests("gatewayrequests -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewayrequests_link.host, cfg.to_sequencer_gatewayrequests_link.port);
        sim::IpcSocket to_sequencer_gatewaymakersecond("gatewaymakersecond -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaymakersecond_link.host, cfg.to_sequencer_gatewaymakersecond_link.port);
        sim::IpcSocket to_sequencer_gatewaytakersecond("gatewaytakersecond -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewaytakersecond_link.host, cfg.to_sequencer_gatewaytakersecond_link.port);
        sim::IpcSocket to_sequencer_gatewayfixmaker("gatewayfixmaker -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewayfixmaker_link.host, cfg.to_sequencer_gatewayfixmaker_link.port);
        sim::IpcSocket to_sequencer_gatewayfixtaker("gatewayfixtaker -> sequencer", sim::IpcSocket::End::Reads, cfg.to_sequencer_gatewayfixtaker_link.host, cfg.to_sequencer_gatewayfixtaker_link.port);
        sim::IpcSocket from_day("day -> sequencer", sim::IpcSocket::End::Reads, cfg.from_day_link.host, cfg.from_day_link.port);
        sim::IpcSocket sequenced("sequencer -> engine", sim::IpcSocket::End::Writes, cfg.sequenced_link.host, cfg.sequenced_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenced, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencer: sequencing, 10 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencer");
        auto finished = [&] {
            return from_store.finished(true)
                && to_sequencer_gatewaymakerbasic.finished(false)
                && to_sequencer_gatewaytakerbasic.finished(false)
                && to_sequencer_gatewayreplay.finished(false)
                && to_sequencer_gatewayrequests.finished(false)
                && to_sequencer_gatewaymakersecond.finished(false)
                && to_sequencer_gatewaytakersecond.finished(false)
                && to_sequencer_gatewayfixmaker.finished(false)
                && to_sequencer_gatewayfixtaker.finished(false)
                && from_day.finished(true)
                && sequenced.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_store, to_sequencer_gatewaymakerbasic, to_sequencer_gatewaytakerbasic, to_sequencer_gatewayreplay, to_sequencer_gatewayrequests, to_sequencer_gatewaymakersecond, to_sequencer_gatewaytakersecond, to_sequencer_gatewayfixmaker, to_sequencer_gatewayfixtaker, from_day);
            sequenced.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_store.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on store -> sequencer — messages were lost\n", (unsigned long long)from_store.gaps());
        if (to_sequencer_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewaymakerbasic -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaymakerbasic.gaps());
        if (to_sequencer_gatewaytakerbasic.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewaytakerbasic -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaytakerbasic.gaps());
        if (to_sequencer_gatewayreplay.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewayreplay -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewayreplay.gaps());
        if (to_sequencer_gatewayrequests.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewayrequests -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewayrequests.gaps());
        if (to_sequencer_gatewaymakersecond.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewaymakersecond -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaymakersecond.gaps());
        if (to_sequencer_gatewaytakersecond.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewaytakersecond -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewaytakersecond.gaps());
        if (to_sequencer_gatewayfixmaker.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewayfixmaker -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewayfixmaker.gaps());
        if (to_sequencer_gatewayfixtaker.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on gatewayfixtaker -> sequencer — messages were lost\n", (unsigned long long)to_sequencer_gatewayfixtaker.gaps());
        if (from_day.gaps() > 0) std::printf("nasdaq-sequencer: %llu gap(s) on day -> sequencer — messages were lost\n", (unsigned long long)from_day.gaps());
        std::printf("nasdaq-sequencer: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-sequencer: %s\n", problem.what());
        return 1;
    }

    return 0;
}
