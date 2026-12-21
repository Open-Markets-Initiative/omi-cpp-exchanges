#pragma once

#include "Components.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <string_view>

namespace sim {

// A router's connections to its gateway in the same process, one for each of its clients: what each end writes goes
// over a queue as [connection u64][kind u8][bytes], a connection's number never used again, so what was on its way as
// it was hung up is not taken for the next one's. The router's thread calls dial, hang and poll, as it would a
// net::TcpDialler's; the gateway's calls serve.
class Wire {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    Wire(const std::string& router, const std::string& gateway) : asked(router + " -> " + gateway), answered(gateway + " -> " + router) {}

    Wire(const Wire&)            = delete;
    Wire& operator=(const Wire&) = delete;

    MessageQueue asked;      // what the router writes
    MessageQueue answered;   // what the gateway writes

    Send dial(const std::size_t client) {
        hang(client);
        const auto line = ++dialled_;
        lines_[client] = line;
        clients_[line] = client;
        put(asked, line, Opened, nullptr, 0);
        return [this, line](const char* data, const std::size_t length) {
            if (clients_.contains(line)) put(asked, line, Bytes, data, length);
        };
    }

    void hang(const std::size_t client) {
        const auto open = lines_.find(client);
        if (open == lines_.end()) return;
        put(asked, open->second, Ended, nullptr, 0);
        clients_.erase(open->second);
        lines_.erase(open);
    }

    // Every connection hung up, as the system does of a router that has stopped.
    void hang() {
        while (!lines_.empty()) hang(lines_.begin()->first);
    }

    // Hands `router` one answer of its gateway's (answered), or tells it its connection has gone (lost).
    template <typename Router>
    bool poll(Router& router) {
        return answered.read([&](const std::string_view message) {
            const auto [line, kind, bytes] = taken(message);
            const auto open = clients_.find(line);
            if (open == clients_.end()) return;   // hung up since it was written
            const std::size_t client = open->second;
            if (kind == Bytes) { router.answered(client, bytes.data(), bytes.size()); return; }
            clients_.erase(open);
            lines_.erase(client);
            router.lost(client);
        });
    }

    // Serves the router's connections as `gateway`'s own clients, one message a call, and lets go of each it has ended.
    template <typename Gateway>
    bool serve(Gateway& gateway) {
        bool worked = asked.read([&](const std::string_view message) {
            const auto [line, kind, bytes] = taken(message);
            if (kind == Opened) {
                sessions_.emplace(line, gateway.connect([this, line](const char* data, const std::size_t length) { put(answered, line, Bytes, data, length); }));
                return;
            }
            const auto session = sessions_.find(line);
            if (session == sessions_.end()) return;   // the gateway had ended it
            if (kind == Bytes) { gateway.on_bytes(session->second, bytes.data(), bytes.size()); return; }
            gateway.disconnect(session->second);
            sessions_.erase(session);
        });
        if constexpr (requires { gateway.ended(std::size_t{}); }) {
            for (auto session = sessions_.begin(); session != sessions_.end(); ) {
                if (!gateway.ended(session->second)) { ++session; continue; }
                gateway.disconnect(session->second);
                put(answered, session->first, Ended, nullptr, 0);
                session = sessions_.erase(session);
                worked = true;
            }
        }
        return worked;
    }

private:
    enum Kind : char { Opened = 'O', Bytes = 'B', Ended = 'E' };

    static constexpr std::size_t header = sizeof(std::uint64_t) + 1;

    struct Taken { std::uint64_t line; char kind; std::string_view bytes; };

    static Taken taken(const std::string_view message) {
        std::uint64_t line = 0;
        std::memcpy(&line, message.data(), sizeof line);
        return { line, message[sizeof line], message.substr(header) };
    }

    // A stream's bytes, as many messages as they take.
    static void put(MessageQueue& queue, const std::uint64_t line, const char kind, const char* data, std::size_t length) {
        char message[MessageQueue::slot_bytes];
        std::memcpy(message, &line, sizeof line);
        message[sizeof line] = kind;
        do {
            const std::size_t part = std::min(length, sizeof message - header);
            if (part > 0) std::memcpy(message + header, data, part);
            write_blocking(queue, message, header + part);
            data += part;
            length -= part;
        } while (length > 0);
    }

    // the router's side
    std::map<std::size_t, std::uint64_t> lines_;
    std::map<std::uint64_t, std::size_t> clients_;
    std::uint64_t                        dialled_ = 0;
    // the gateway's side
    std::map<std::uint64_t, std::size_t> sessions_;
};

}