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
        sim::IpcSocket from_storea("store -> sequencera", sim::IpcSocket::End::Reads, cfg.from_storea_link.host, cfg.from_storea_link.port);
        sim::IpcSocket to_sequencera_gatewaymakerbasic("gatewaymakerbasic -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaymakerbasic_link.host, cfg.to_sequencera_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencera_gatewaytakerbasic("gatewaytakerbasic -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaytakerbasic_link.host, cfg.to_sequencera_gatewaytakerbasic_link.port);
        sim::IpcSocket to_sequencera_gatewayreplay("gatewayreplay -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayreplay_link.host, cfg.to_sequencera_gatewayreplay_link.port);
        sim::IpcSocket to_sequencera_gatewayrequests("gatewayrequests -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayrequests_link.host, cfg.to_sequencera_gatewayrequests_link.port);
        sim::IpcSocket to_sequencera_gatewaymakersecond("gatewaymakersecond -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaymakersecond_link.host, cfg.to_sequencera_gatewaymakersecond_link.port);
        sim::IpcSocket to_sequencera_gatewaytakersecond("gatewaytakersecond -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewaytakersecond_link.host, cfg.to_sequencera_gatewaytakersecond_link.port);
        sim::IpcSocket to_sequencera_gatewayfixmaker("gatewayfixmaker -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayfixmaker_link.host, cfg.to_sequencera_gatewayfixmaker_link.port);
        sim::IpcSocket to_sequencera_gatewayfixtaker("gatewayfixtaker -> sequencera", sim::IpcSocket::End::Reads, cfg.to_sequencera_gatewayfixtaker_link.host, cfg.to_sequencera_gatewayfixtaker_link.port);
        sim::IpcSocket from_daya("day -> sequencera", sim::IpcSocket::End::Reads, cfg.from_daya_link.host, cfg.from_daya_link.port);
        sim::IpcSocket from_outbounda("outbound -> sequencera", sim::IpcSocket::End::Reads, cfg.from_outbounda_link.host, cfg.from_outbounda_link.port);
        sim::IpcSocket sequenceda("sequencera -> enginea", sim::IpcSocket::End::Writes, cfg.sequenceda_link.host, cfg.sequenceda_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequenceda, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencera: sequencing, 11 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencera");
        auto finished = [&] {
            return from_storea.finished(true)
                && to_sequencera_gatewaymakerbasic.finished(false)
                && to_sequencera_gatewaytakerbasic.finished(false)
                && to_sequencera_gatewayreplay.finished(false)
                && to_sequencera_gatewayrequests.finished(false)
                && to_sequencera_gatewaymakersecond.finished(false)
                && to_sequencera_gatewaytakersecond.finished(false)
                && to_sequencera_gatewayfixmaker.finished(false)
                && to_sequencera_gatewayfixtaker.finished(false)
                && from_daya.finished(true)
                && from_outbounda.finished(false)
                && sequenceda.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_storea, to_sequencera_gatewaymakerbasic, to_sequencera_gatewaytakerbasic, to_sequencera_gatewayreplay, to_sequencera_gatewayrequests, to_sequencera_gatewaymakersecond, to_sequencera_gatewaytakersecond, to_sequencera_gatewayfixmaker, to_sequencera_gatewayfixtaker, from_daya, from_outbounda);
            sequenceda.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_storea.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on store -> sequencera — messages were lost\n", (unsigned long long)from_storea.gaps());
        if (to_sequencera_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaymakerbasic -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaymakerbasic.gaps());
        if (to_sequencera_gatewaytakerbasic.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaytakerbasic -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaytakerbasic.gaps());
        if (to_sequencera_gatewayreplay.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayreplay -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayreplay.gaps());
        if (to_sequencera_gatewayrequests.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayrequests -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayrequests.gaps());
        if (to_sequencera_gatewaymakersecond.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaymakersecond -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaymakersecond.gaps());
        if (to_sequencera_gatewaytakersecond.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewaytakersecond -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewaytakersecond.gaps());
        if (to_sequencera_gatewayfixmaker.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayfixmaker -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayfixmaker.gaps());
        if (to_sequencera_gatewayfixtaker.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on gatewayfixtaker -> sequencera — messages were lost\n", (unsigned long long)to_sequencera_gatewayfixtaker.gaps());
        if (from_daya.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on day -> sequencera — messages were lost\n", (unsigned long long)from_daya.gaps());
        if (from_outbounda.gaps() > 0) std::printf("nasdaq-sequencera: %llu gap(s) on outbound -> sequencera — messages were lost\n", (unsigned long long)from_outbounda.gaps());
        std::printf("nasdaq-sequencera: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-sequencera: %s\n", problem.what());
        return 1;
    }

    return 0;
}
