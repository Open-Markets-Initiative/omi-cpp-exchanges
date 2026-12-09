// Generated Nasdaq Stock Market Session outbound sequencer — one component, one process.
// 
// Every engine's events pass through it to the gateways and the feeds, the venue's matches numbered
// once in the order it passes them on. Its links are sockets, dialled where the configuration says each component is.

#include "outbound/Outbound.hpp"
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
        sim::IpcSocket from_day_outbound("day -> outbound", sim::IpcSocket::End::Reads, cfg.from_day_outbound_link.host, cfg.from_day_outbound_link.port);
        sim::IpcSocket to_outbounda("enginea -> outbound", sim::IpcSocket::End::Reads, cfg.to_outbounda_link.host, cfg.to_outbounda_link.port);
        sim::IpcSocket to_outboundb("engineb -> outbound", sim::IpcSocket::End::Reads, cfg.to_outboundb_link.host, cfg.to_outboundb_link.port);
        sim::IpcSocket from_outbounda("outbound -> sequencera", sim::IpcSocket::End::Writes, cfg.from_outbounda_link.host, cfg.from_outbounda_link.port);
        sim::IpcSocket from_outboundb("outbound -> sequencerb", sim::IpcSocket::End::Writes, cfg.from_outboundb_link.host, cfg.from_outboundb_link.port);
        sim::IpcSocket to_clients_gatewaymakerbasic("outbound -> gatewaymakerbasic", sim::IpcSocket::End::Writes, cfg.to_clients_gatewaymakerbasic_link.host, cfg.to_clients_gatewaymakerbasic_link.port);
        sim::IpcSocket to_clients_gatewaytakerbasic("outbound -> gatewaytakerbasic", sim::IpcSocket::End::Writes, cfg.to_clients_gatewaytakerbasic_link.host, cfg.to_clients_gatewaytakerbasic_link.port);
        sim::IpcSocket to_clients_gatewayreplay("outbound -> gatewayreplay", sim::IpcSocket::End::Writes, cfg.to_clients_gatewayreplay_link.host, cfg.to_clients_gatewayreplay_link.port);
        sim::IpcSocket to_clients_gatewayrequests("outbound -> gatewayrequests", sim::IpcSocket::End::Writes, cfg.to_clients_gatewayrequests_link.host, cfg.to_clients_gatewayrequests_link.port);
        sim::IpcSocket to_clients_gatewaymakersecond("outbound -> gatewaymakersecond", sim::IpcSocket::End::Writes, cfg.to_clients_gatewaymakersecond_link.host, cfg.to_clients_gatewaymakersecond_link.port);
        sim::IpcSocket to_clients_gatewaytakersecond("outbound -> gatewaytakersecond", sim::IpcSocket::End::Writes, cfg.to_clients_gatewaytakersecond_link.host, cfg.to_clients_gatewaytakersecond_link.port);
        sim::IpcSocket to_clients_gatewayfixmaker("outbound -> gatewayfixmaker", sim::IpcSocket::End::Writes, cfg.to_clients_gatewayfixmaker_link.host, cfg.to_clients_gatewayfixmaker_link.port);
        sim::IpcSocket to_clients_gatewayfixtaker("outbound -> gatewayfixtaker", sim::IpcSocket::End::Writes, cfg.to_clients_gatewayfixtaker_link.host, cfg.to_clients_gatewayfixtaker_link.port);
        sim::IpcSocket to_totalview("outbound -> totalview", sim::IpcSocket::End::Writes, cfg.to_totalview_link.host, cfg.to_totalview_link.port);

        // Everything it passes on goes to every gateway and feed; an engine is asked to break a match on its sequencer's link.
        auto tell = [&](const char* bytes, std::size_t length) {
            sim::write_blocking(to_clients_gatewaymakerbasic, bytes, length);
            sim::write_blocking(to_clients_gatewaytakerbasic, bytes, length);
            sim::write_blocking(to_clients_gatewayreplay, bytes, length);
            sim::write_blocking(to_clients_gatewayrequests, bytes, length);
            sim::write_blocking(to_clients_gatewaymakersecond, bytes, length);
            sim::write_blocking(to_clients_gatewaytakersecond, bytes, length);
            sim::write_blocking(to_clients_gatewayfixmaker, bytes, length);
            sim::write_blocking(to_clients_gatewayfixtaker, bytes, length);
            sim::write_blocking(to_totalview, bytes, length);
        };
        auto broke = [&](std::size_t engine, const char* bytes, std::size_t length) { switch (engine) { case 1: sim::write_blocking(from_outbounda, bytes, length); break; case 2: sim::write_blocking(from_outboundb, bytes, length); break; default: break; } };
        sim::components::Outbound<decltype(tell), decltype(broke)> outbound(tell, broke);

        std::printf("nasdaq-outbound: passing on, 3 in, 11 out\n");

        // A message off each engine in turn; nothing to do means back off rather than spin a core.
        sim::Stopping stopping("nasdaq-outbound");
        auto finished = [&] {
            return from_day_outbound.finished(true)
                && to_outbounda.finished(false)
                && to_outboundb.finished(false)
                && from_outbounda.flushed()
                && from_outboundb.flushed()
                && to_clients_gatewaymakerbasic.flushed()
                && to_clients_gatewaytakerbasic.flushed()
                && to_clients_gatewayreplay.flushed()
                && to_clients_gatewayrequests.flushed()
                && to_clients_gatewaymakersecond.flushed()
                && to_clients_gatewaytakersecond.flushed()
                && to_clients_gatewayfixmaker.flushed()
                && to_clients_gatewayfixtaker.flushed()
                && to_totalview.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = from_day_outbound.read([&](std::string_view message) { outbound.asked(message); }) || worked;
            worked = to_outbounda.read([&](std::string_view message) { outbound.heard(1, message); }) || worked;
            worked = to_outboundb.read([&](std::string_view message) { outbound.heard(2, message); }) || worked;
            from_outbounda.deliver();
            from_outboundb.deliver();
            to_clients_gatewaymakerbasic.deliver();
            to_clients_gatewaytakerbasic.deliver();
            to_clients_gatewayreplay.deliver();
            to_clients_gatewayrequests.deliver();
            to_clients_gatewaymakersecond.deliver();
            to_clients_gatewaytakersecond.deliver();
            to_clients_gatewayfixmaker.deliver();
            to_clients_gatewayfixtaker.deliver();
            to_totalview.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (from_day_outbound.gaps() > 0) std::printf("nasdaq-outbound: %llu gap(s) on day -> outbound — messages were lost\n", (unsigned long long)from_day_outbound.gaps());
        if (to_outbounda.gaps() > 0) std::printf("nasdaq-outbound: %llu gap(s) on enginea -> outbound — messages were lost\n", (unsigned long long)to_outbounda.gaps());
        if (to_outboundb.gaps() > 0) std::printf("nasdaq-outbound: %llu gap(s) on engineb -> outbound — messages were lost\n", (unsigned long long)to_outboundb.gaps());
        outbound.report();   // an engine still held at a venue-wide moment, said loudly
        std::printf("nasdaq-outbound: stopped — %llu passed on, %llu told\n", (unsigned long long)outbound.passed(), (unsigned long long)outbound.told());
    } catch (const std::exception& problem) {
        std::fprintf(stderr, "nasdaq-outbound: %s\n", problem.what());
        return 1;
    }

    return 0;
}
