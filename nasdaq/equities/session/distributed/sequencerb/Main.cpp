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
        sim::IpcSocket from_storeb("store -> sequencerb", sim::IpcSocket::End::Reads, cfg.from_storeb_link.host, cfg.from_storeb_link.port);
        sim::IpcSocket to_sequencerb_gatewaymakerbasic("gatewaymakerbasic -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaymakerbasic_link.host, cfg.to_sequencerb_gatewaymakerbasic_link.port);
        sim::IpcSocket to_sequencerb_gatewaytakerbasic("gatewaytakerbasic -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaytakerbasic_link.host, cfg.to_sequencerb_gatewaytakerbasic_link.port);
        sim::IpcSocket to_sequencerb_gatewayreplay("gatewayreplay -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayreplay_link.host, cfg.to_sequencerb_gatewayreplay_link.port);
        sim::IpcSocket to_sequencerb_gatewayrequests("gatewayrequests -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayrequests_link.host, cfg.to_sequencerb_gatewayrequests_link.port);
        sim::IpcSocket to_sequencerb_gatewaymakersecond("gatewaymakersecond -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaymakersecond_link.host, cfg.to_sequencerb_gatewaymakersecond_link.port);
        sim::IpcSocket to_sequencerb_gatewaytakersecond("gatewaytakersecond -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewaytakersecond_link.host, cfg.to_sequencerb_gatewaytakersecond_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixmaker("gatewayfixmaker -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayfixmaker_link.host, cfg.to_sequencerb_gatewayfixmaker_link.port);
        sim::IpcSocket to_sequencerb_gatewayfixtaker("gatewayfixtaker -> sequencerb", sim::IpcSocket::End::Reads, cfg.to_sequencerb_gatewayfixtaker_link.host, cfg.to_sequencerb_gatewayfixtaker_link.port);
        sim::IpcSocket from_dayb("day -> sequencerb", sim::IpcSocket::End::Reads, cfg.from_dayb_link.host, cfg.from_dayb_link.port);
        sim::IpcSocket from_outboundb("outbound -> sequencerb", sim::IpcSocket::End::Reads, cfg.from_outboundb_link.host, cfg.from_outboundb_link.port);
        sim::IpcSocket sequencedb("sequencerb -> engineb", sim::IpcSocket::End::Writes, cfg.sequencedb_link.host, cfg.sequencedb_link.port);

        // What it puts in order goes to its engine.
        auto emit = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(sequencedb, bytes, length);
        };

        sim::components::Sequencer<decltype(emit)> sequencer(emit);

        std::printf("nasdaq-sequencerb: sequencing, 11 in, 1 out\n");

        // A message off each producer in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-sequencerb");
        auto finished = [&] {
            return from_storeb.finished(true)
                && to_sequencerb_gatewaymakerbasic.finished(false)
                && to_sequencerb_gatewaytakerbasic.finished(false)
                && to_sequencerb_gatewayreplay.finished(false)
                && to_sequencerb_gatewayrequests.finished(false)
                && to_sequencerb_gatewaymakersecond.finished(false)
                && to_sequencerb_gatewaytakersecond.finished(false)
                && to_sequencerb_gatewayfixmaker.finished(false)
                && to_sequencerb_gatewayfixtaker.finished(false)
                && from_dayb.finished(true)
                && from_outboundb.finished(false)
                && sequencedb.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            const bool worked = sequencer.step(from_storeb, to_sequencerb_gatewaymakerbasic, to_sequencerb_gatewaytakerbasic, to_sequencerb_gatewayreplay, to_sequencerb_gatewayrequests, to_sequencerb_gatewaymakersecond, to_sequencerb_gatewaytakersecond, to_sequencerb_gatewayfixmaker, to_sequencerb_gatewayfixtaker, from_dayb, from_outboundb);
            sequencedb.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_storeb.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on store -> sequencerb — messages were lost\n", (unsigned long long)from_storeb.gaps());
        if (to_sequencerb_gatewaymakerbasic.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaymakerbasic -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaymakerbasic.gaps());
        if (to_sequencerb_gatewaytakerbasic.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaytakerbasic -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaytakerbasic.gaps());
        if (to_sequencerb_gatewayreplay.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayreplay -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayreplay.gaps());
        if (to_sequencerb_gatewayrequests.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayrequests -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayrequests.gaps());
        if (to_sequencerb_gatewaymakersecond.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaymakersecond -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaymakersecond.gaps());
        if (to_sequencerb_gatewaytakersecond.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewaytakersecond -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewaytakersecond.gaps());
        if (to_sequencerb_gatewayfixmaker.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayfixmaker -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayfixmaker.gaps());
        if (to_sequencerb_gatewayfixtaker.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on gatewayfixtaker -> sequencerb — messages were lost\n", (unsigned long long)to_sequencerb_gatewayfixtaker.gaps());
        if (from_dayb.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on day -> sequencerb — messages were lost\n", (unsigned long long)from_dayb.gaps());
        if (from_outboundb.gaps() > 0) std::printf("nasdaq-sequencerb: %llu gap(s) on outbound -> sequencerb — messages were lost\n", (unsigned long long)from_outboundb.gaps());
        std::printf("nasdaq-sequencerb: stopped — %llu sequenced\n", (unsigned long long)sequencer.sequenced());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-sequencerb: %s\n", problem.what());
        return 1;
    }

    return 0;
}
