#pragma once

// Generated Cme Globex Complete order-entry gateway — one component, one process.
// 
// The sessions it serves and the orders it admits are the same ones the single binary
// serves; only its links differ, and those are sockets, dialled where the configuration says each component is.

#include "protocols/orderentry/Gateway.hpp"
#include "protocols/ipc/IpcBus.hpp"
#include "run/SocketLink.hpp"
#include "net/Network.hpp"
#include "SimulatorConfiguration.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <map>
#include <memory>
#include <string_view>
#include <thread>

#include "Settings.hpp"

namespace program {

// Interrupted by the launcher stopping the venue; the handler only asks.
inline std::atomic<bool> running{true};
inline void on_interrupt(int) { running.store(false, std::memory_order_release); }

// Called by main.cpp before anything else: a signal only asks the run to stop.
inline void stop_on_signals() {
    // A client hanging up must not kill the venue.
    std::signal(SIGPIPE, SIG_IGN);
    std::signal(SIGINT, on_interrupt);
    std::signal(SIGTERM, on_interrupt);
}

// The gateway's run, from its options: main.cpp says what it throws.
struct Runner {
    const Options options;

    int run() const {
        const sim::RuntimeConfig& cfg = options.config;

        // The links, attached the way their names say.
        sim::IpcSocket to_clients64_gatewayconvenience("board64 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients64_gatewayconvenience_link.host, cfg.to_clients64_gatewayconvenience_link.port);
        sim::IpcSocket to_clients54_gatewayconvenience("board54 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients54_gatewayconvenience_link.host, cfg.to_clients54_gatewayconvenience_link.port);
        sim::IpcSocket to_clients50_gatewayconvenience("board50 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients50_gatewayconvenience_link.host, cfg.to_clients50_gatewayconvenience_link.port);
        sim::IpcSocket to_clients82_gatewayconvenience("board82 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients82_gatewayconvenience_link.host, cfg.to_clients82_gatewayconvenience_link.port);
        sim::IpcSocket to_clients52_gatewayconvenience("board52 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients52_gatewayconvenience_link.host, cfg.to_clients52_gatewayconvenience_link.port);
        sim::IpcSocket to_clients56_gatewayconvenience("board56 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients56_gatewayconvenience_link.host, cfg.to_clients56_gatewayconvenience_link.port);
        sim::IpcSocket to_clients58_gatewayconvenience("board58 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients58_gatewayconvenience_link.host, cfg.to_clients58_gatewayconvenience_link.port);
        sim::IpcSocket to_clients60_gatewayconvenience("board60 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients60_gatewayconvenience_link.host, cfg.to_clients60_gatewayconvenience_link.port);
        sim::IpcSocket to_clients61_gatewayconvenience("board61 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients61_gatewayconvenience_link.host, cfg.to_clients61_gatewayconvenience_link.port);
        sim::IpcSocket to_clients62_gatewayconvenience("board62 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients62_gatewayconvenience_link.host, cfg.to_clients62_gatewayconvenience_link.port);
        sim::IpcSocket to_clients68_gatewayconvenience("board68 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients68_gatewayconvenience_link.host, cfg.to_clients68_gatewayconvenience_link.port);
        sim::IpcSocket to_clients70_gatewayconvenience("board70 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients70_gatewayconvenience_link.host, cfg.to_clients70_gatewayconvenience_link.port);
        sim::IpcSocket to_clients71_gatewayconvenience("board71 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients71_gatewayconvenience_link.host, cfg.to_clients71_gatewayconvenience_link.port);
        sim::IpcSocket to_clients72_gatewayconvenience("board72 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients72_gatewayconvenience_link.host, cfg.to_clients72_gatewayconvenience_link.port);
        sim::IpcSocket to_clients74_gatewayconvenience("board74 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients74_gatewayconvenience_link.host, cfg.to_clients74_gatewayconvenience_link.port);
        sim::IpcSocket to_clients76_gatewayconvenience("board76 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients76_gatewayconvenience_link.host, cfg.to_clients76_gatewayconvenience_link.port);
        sim::IpcSocket to_clients78_gatewayconvenience("board78 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients78_gatewayconvenience_link.host, cfg.to_clients78_gatewayconvenience_link.port);
        sim::IpcSocket to_clients80_gatewayconvenience("board80 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients80_gatewayconvenience_link.host, cfg.to_clients80_gatewayconvenience_link.port);
        sim::IpcSocket to_clients84_gatewayconvenience("board84 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients84_gatewayconvenience_link.host, cfg.to_clients84_gatewayconvenience_link.port);
        sim::IpcSocket to_clients88_gatewayconvenience("board88 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients88_gatewayconvenience_link.host, cfg.to_clients88_gatewayconvenience_link.port);
        sim::IpcSocket to_clients90_gatewayconvenience("board90 -> gatewayconvenience", sim::IpcSocket::End::Reads, cfg.to_clients90_gatewayconvenience_link.host, cfg.to_clients90_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer64_gatewayconvenience("gatewayconvenience -> sequencer64", sim::IpcSocket::End::Writes, cfg.to_sequencer64_gatewayconvenience_link.host, cfg.to_sequencer64_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer54_gatewayconvenience("gatewayconvenience -> sequencer54", sim::IpcSocket::End::Writes, cfg.to_sequencer54_gatewayconvenience_link.host, cfg.to_sequencer54_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer50_gatewayconvenience("gatewayconvenience -> sequencer50", sim::IpcSocket::End::Writes, cfg.to_sequencer50_gatewayconvenience_link.host, cfg.to_sequencer50_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer82_gatewayconvenience("gatewayconvenience -> sequencer82", sim::IpcSocket::End::Writes, cfg.to_sequencer82_gatewayconvenience_link.host, cfg.to_sequencer82_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer52_gatewayconvenience("gatewayconvenience -> sequencer52", sim::IpcSocket::End::Writes, cfg.to_sequencer52_gatewayconvenience_link.host, cfg.to_sequencer52_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer56_gatewayconvenience("gatewayconvenience -> sequencer56", sim::IpcSocket::End::Writes, cfg.to_sequencer56_gatewayconvenience_link.host, cfg.to_sequencer56_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer58_gatewayconvenience("gatewayconvenience -> sequencer58", sim::IpcSocket::End::Writes, cfg.to_sequencer58_gatewayconvenience_link.host, cfg.to_sequencer58_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer60_gatewayconvenience("gatewayconvenience -> sequencer60", sim::IpcSocket::End::Writes, cfg.to_sequencer60_gatewayconvenience_link.host, cfg.to_sequencer60_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer61_gatewayconvenience("gatewayconvenience -> sequencer61", sim::IpcSocket::End::Writes, cfg.to_sequencer61_gatewayconvenience_link.host, cfg.to_sequencer61_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer62_gatewayconvenience("gatewayconvenience -> sequencer62", sim::IpcSocket::End::Writes, cfg.to_sequencer62_gatewayconvenience_link.host, cfg.to_sequencer62_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer68_gatewayconvenience("gatewayconvenience -> sequencer68", sim::IpcSocket::End::Writes, cfg.to_sequencer68_gatewayconvenience_link.host, cfg.to_sequencer68_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer70_gatewayconvenience("gatewayconvenience -> sequencer70", sim::IpcSocket::End::Writes, cfg.to_sequencer70_gatewayconvenience_link.host, cfg.to_sequencer70_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer71_gatewayconvenience("gatewayconvenience -> sequencer71", sim::IpcSocket::End::Writes, cfg.to_sequencer71_gatewayconvenience_link.host, cfg.to_sequencer71_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer72_gatewayconvenience("gatewayconvenience -> sequencer72", sim::IpcSocket::End::Writes, cfg.to_sequencer72_gatewayconvenience_link.host, cfg.to_sequencer72_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer74_gatewayconvenience("gatewayconvenience -> sequencer74", sim::IpcSocket::End::Writes, cfg.to_sequencer74_gatewayconvenience_link.host, cfg.to_sequencer74_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer76_gatewayconvenience("gatewayconvenience -> sequencer76", sim::IpcSocket::End::Writes, cfg.to_sequencer76_gatewayconvenience_link.host, cfg.to_sequencer76_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer78_gatewayconvenience("gatewayconvenience -> sequencer78", sim::IpcSocket::End::Writes, cfg.to_sequencer78_gatewayconvenience_link.host, cfg.to_sequencer78_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer80_gatewayconvenience("gatewayconvenience -> sequencer80", sim::IpcSocket::End::Writes, cfg.to_sequencer80_gatewayconvenience_link.host, cfg.to_sequencer80_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer84_gatewayconvenience("gatewayconvenience -> sequencer84", sim::IpcSocket::End::Writes, cfg.to_sequencer84_gatewayconvenience_link.host, cfg.to_sequencer84_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer88_gatewayconvenience("gatewayconvenience -> sequencer88", sim::IpcSocket::End::Writes, cfg.to_sequencer88_gatewayconvenience_link.host, cfg.to_sequencer88_gatewayconvenience_link.port);
        sim::IpcSocket to_sequencer90_gatewayconvenience("gatewayconvenience -> sequencer90", sim::IpcSocket::End::Writes, cfg.to_sequencer90_gatewayconvenience_link.host, cfg.to_sequencer90_gatewayconvenience_link.port);

        std::atomic<std::uint64_t> ipc_msgs{0};

        // every engine's gateway: each client's session reaches the engine as framed Ipc messages.
        auto gatewayconvenience_emit = [&](const char* b, std::size_t n) {
            ipc_msgs.fetch_add(1, std::memory_order_relaxed);
            switch (sim::segment_of(std::string_view(b, n))) {
                case 0: sim::write_blocking(to_sequencer64_gatewayconvenience, b, n); break;
                case 1: sim::write_blocking(to_sequencer54_gatewayconvenience, b, n); break;
                case 2: sim::write_blocking(to_sequencer50_gatewayconvenience, b, n); break;
                case 3: sim::write_blocking(to_sequencer82_gatewayconvenience, b, n); break;
                case 4: sim::write_blocking(to_sequencer52_gatewayconvenience, b, n); break;
                case 5: sim::write_blocking(to_sequencer56_gatewayconvenience, b, n); break;
                case 6: sim::write_blocking(to_sequencer58_gatewayconvenience, b, n); break;
                case 7: sim::write_blocking(to_sequencer60_gatewayconvenience, b, n); break;
                case 8: sim::write_blocking(to_sequencer61_gatewayconvenience, b, n); break;
                case 9: sim::write_blocking(to_sequencer62_gatewayconvenience, b, n); break;
                case 10: sim::write_blocking(to_sequencer68_gatewayconvenience, b, n); break;
                case 11: sim::write_blocking(to_sequencer70_gatewayconvenience, b, n); break;
                case 12: sim::write_blocking(to_sequencer71_gatewayconvenience, b, n); break;
                case 13: sim::write_blocking(to_sequencer72_gatewayconvenience, b, n); break;
                case 14: sim::write_blocking(to_sequencer74_gatewayconvenience, b, n); break;
                case 15: sim::write_blocking(to_sequencer76_gatewayconvenience, b, n); break;
                case 16: sim::write_blocking(to_sequencer78_gatewayconvenience, b, n); break;
                case 17: sim::write_blocking(to_sequencer80_gatewayconvenience, b, n); break;
                case 18: sim::write_blocking(to_sequencer84_gatewayconvenience, b, n); break;
                case 19: sim::write_blocking(to_sequencer88_gatewayconvenience, b, n); break;
                case 20: sim::write_blocking(to_sequencer90_gatewayconvenience, b, n); break;
                default: std::printf("UNROUTED: an order for an instrument no segment trades\n"); break;
            }
        };
        sim::orderentry::Gateway<decltype(gatewayconvenience_emit)> gatewayconvenience(gatewayconvenience_emit, 22, 22);
        gatewayconvenience.allow("TST", "TESTR");

        // The engine events the gateway answers, on the gateway's own thread.
        sim::IpcEventServer gatewayconvenience_events(
            [&](const sim::ipc_ns::trade_message& t) { gatewayconvenience.on_event(t); },
            [](const sim::ipc_ns::order_rested_message&) {},
            [&](const sim::ipc_ns::order_canceled_message& c) { gatewayconvenience.on_event(c); },
            [&](const sim::ipc_ns::order_accepted_message& a) { gatewayconvenience.on_event(a); },
            [&](const sim::ipc_ns::order_eliminated_message& e) { gatewayconvenience.on_event(e); },
            [&](const sim::ipc_ns::order_refused_message& j) { gatewayconvenience.on_event(j); },
            [](const sim::ipc_ns::phase_announced_message&) {},
            [](const sim::ipc_ns::cross_completed_message&) {},
            [](const sim::ipc_ns::indicative_opening_message&) {});

        // Order entry over Tcp: a session per socket, opened as each client arrives.
        net::TcpServer order_entry(cfg.order_entry.host, cfg.gatewayconvenience_port);
        std::map<int, std::size_t> sessions;

        std::printf("cme-gatewayconvenience: order entry on %s:%u, 0 trader(s) on sockets\n",
                    cfg.order_entry.host.c_str(), (unsigned)cfg.gatewayconvenience_port);

        // Nothing to do means nothing to do: back off rather than spin a core.
        sim::Stopping stopping("cme-gatewayconvenience");
        auto finished = [&] {
            return to_clients64_gatewayconvenience.finished(false)
                && to_clients54_gatewayconvenience.finished(false)
                && to_clients50_gatewayconvenience.finished(false)
                && to_clients82_gatewayconvenience.finished(false)
                && to_clients52_gatewayconvenience.finished(false)
                && to_clients56_gatewayconvenience.finished(false)
                && to_clients58_gatewayconvenience.finished(false)
                && to_clients60_gatewayconvenience.finished(false)
                && to_clients61_gatewayconvenience.finished(false)
                && to_clients62_gatewayconvenience.finished(false)
                && to_clients68_gatewayconvenience.finished(false)
                && to_clients70_gatewayconvenience.finished(false)
                && to_clients71_gatewayconvenience.finished(false)
                && to_clients72_gatewayconvenience.finished(false)
                && to_clients74_gatewayconvenience.finished(false)
                && to_clients76_gatewayconvenience.finished(false)
                && to_clients78_gatewayconvenience.finished(false)
                && to_clients80_gatewayconvenience.finished(false)
                && to_clients84_gatewayconvenience.finished(false)
                && to_clients88_gatewayconvenience.finished(false)
                && to_clients90_gatewayconvenience.finished(false)
                && to_sequencer64_gatewayconvenience.flushed()
                && to_sequencer54_gatewayconvenience.flushed()
                && to_sequencer50_gatewayconvenience.flushed()
                && to_sequencer82_gatewayconvenience.flushed()
                && to_sequencer52_gatewayconvenience.flushed()
                && to_sequencer56_gatewayconvenience.flushed()
                && to_sequencer58_gatewayconvenience.flushed()
                && to_sequencer60_gatewayconvenience.flushed()
                && to_sequencer61_gatewayconvenience.flushed()
                && to_sequencer62_gatewayconvenience.flushed()
                && to_sequencer68_gatewayconvenience.flushed()
                && to_sequencer70_gatewayconvenience.flushed()
                && to_sequencer71_gatewayconvenience.flushed()
                && to_sequencer72_gatewayconvenience.flushed()
                && to_sequencer74_gatewayconvenience.flushed()
                && to_sequencer76_gatewayconvenience.flushed()
                && to_sequencer78_gatewayconvenience.flushed()
                && to_sequencer80_gatewayconvenience.flushed()
                && to_sequencer84_gatewayconvenience.flushed()
                && to_sequencer88_gatewayconvenience.flushed()
                && to_sequencer90_gatewayconvenience.flushed();
        };
        sim::reading();   // launch.sh starts the next component once this one reads its links
        while (running.load(std::memory_order_acquire) || stopping.owed(finished())) {
            bool worked = false;
            worked = to_clients64_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients54_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients50_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients82_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients52_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients56_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients58_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients60_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients61_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients62_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients68_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients70_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients71_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients72_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients74_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients76_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients78_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients80_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients84_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients88_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = to_clients90_gatewayconvenience.read([&](std::string_view message) { gatewayconvenience_events.on_message(message); }) || worked;
            worked = order_entry.poll([&](int fd, std::string_view bytes) {
                gatewayconvenience.on_bytes(sessions.at(fd), bytes.data(), bytes.size());
            }, [&](int fd) {
                if (const auto gone = sessions.find(fd); gone != sessions.end()) {
                    gatewayconvenience.disconnect(gone->second);
                    sessions.erase(gone);
                }
            }, [&](int fd) { sessions.emplace(fd, gatewayconvenience.connect([&order_entry, fd](const char* b, std::size_t n) { order_entry.send(fd, b, n); })); }) || worked;
            gatewayconvenience.tick();
            for (auto session = sessions.begin(); session != sessions.end(); ) {
                if (!gatewayconvenience.ended(session->second)) { ++session; continue; }
                order_entry.close(session->first);
                gatewayconvenience.disconnect(session->second);
                session = sessions.erase(session);
                worked = true;
            }
            to_sequencer64_gatewayconvenience.deliver();
            to_sequencer54_gatewayconvenience.deliver();
            to_sequencer50_gatewayconvenience.deliver();
            to_sequencer82_gatewayconvenience.deliver();
            to_sequencer52_gatewayconvenience.deliver();
            to_sequencer56_gatewayconvenience.deliver();
            to_sequencer58_gatewayconvenience.deliver();
            to_sequencer60_gatewayconvenience.deliver();
            to_sequencer61_gatewayconvenience.deliver();
            to_sequencer62_gatewayconvenience.deliver();
            to_sequencer68_gatewayconvenience.deliver();
            to_sequencer70_gatewayconvenience.deliver();
            to_sequencer71_gatewayconvenience.deliver();
            to_sequencer72_gatewayconvenience.deliver();
            to_sequencer74_gatewayconvenience.deliver();
            to_sequencer76_gatewayconvenience.deliver();
            to_sequencer78_gatewayconvenience.deliver();
            to_sequencer80_gatewayconvenience.deliver();
            to_sequencer84_gatewayconvenience.deliver();
            to_sequencer88_gatewayconvenience.deliver();
            to_sequencer90_gatewayconvenience.deliver();
            if (!worked) std::this_thread::sleep_for(std::chrono::microseconds(50));
        }

        if (to_clients64_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board64 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients64_gatewayconvenience.gaps());
        if (to_clients54_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board54 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients54_gatewayconvenience.gaps());
        if (to_clients50_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board50 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients50_gatewayconvenience.gaps());
        if (to_clients82_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board82 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients82_gatewayconvenience.gaps());
        if (to_clients52_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board52 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients52_gatewayconvenience.gaps());
        if (to_clients56_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board56 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients56_gatewayconvenience.gaps());
        if (to_clients58_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board58 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients58_gatewayconvenience.gaps());
        if (to_clients60_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board60 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients60_gatewayconvenience.gaps());
        if (to_clients61_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board61 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients61_gatewayconvenience.gaps());
        if (to_clients62_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board62 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients62_gatewayconvenience.gaps());
        if (to_clients68_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board68 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients68_gatewayconvenience.gaps());
        if (to_clients70_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board70 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients70_gatewayconvenience.gaps());
        if (to_clients71_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board71 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients71_gatewayconvenience.gaps());
        if (to_clients72_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board72 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients72_gatewayconvenience.gaps());
        if (to_clients74_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board74 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients74_gatewayconvenience.gaps());
        if (to_clients76_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board76 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients76_gatewayconvenience.gaps());
        if (to_clients78_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board78 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients78_gatewayconvenience.gaps());
        if (to_clients80_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board80 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients80_gatewayconvenience.gaps());
        if (to_clients84_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board84 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients84_gatewayconvenience.gaps());
        if (to_clients88_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board88 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients88_gatewayconvenience.gaps());
        if (to_clients90_gatewayconvenience.gaps() > 0) std::printf("cme-gatewayconvenience: %llu gap(s) on board90 -> gatewayconvenience — messages were lost\n", (unsigned long long)to_clients90_gatewayconvenience.gaps());
        std::printf("cme-gatewayconvenience: stopped — %llu to the engine, %zu open order(s)\n",
                    (unsigned long long)ipc_msgs.load(), gatewayconvenience.open_orders());

        return 0;
    }
};

}  // namespace program
