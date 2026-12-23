#pragma once

// The gateway router of the NnfDirect order entry (NseIndia.Nnf.Router): where a box asks, over
// Tls, which gateway it connects to, and is handed the session key it signs on with and the keys its connection there is
// sealed with. It answers from its gateway's boxes and names the gateway where the venue deploys it. Each connection asks
// once, is answered once, and is closed once the answer has gone out.

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

#include "../../../net/Tls.hpp"
#include "NnfRouterSession.hpp"

namespace sim::orderentry::nnfdirect {

template <typename Gateway>
class Router {
public:
    // Listens on host:listen over Tls, presenting the certificate and key the files name, or a certificate of its own
    // where they name none; a box it admits is told to connect to address:port, where its gateway is reached.
    Router(const Gateway& gateway, std::string address, std::uint16_t port, const std::string& host, std::uint16_t listen,
           const std::string& certificate = {}, const std::string& key = {})
        : gateway_(gateway), address_(std::move(address)), port_(port), server_(host, listen, certificate, key) {}

    bool listening() const { return server_.listening(); }

    // Accepts, reads and answers, and closes each connection whose answer has gone out. True where anything moved.
    bool poll() {
        bool worked = server_.poll(
            [&](int fd, std::string_view bytes) {
                if (const auto found = connections_.find(fd); found != connections_.end()) found->second->session.on_bytes(bytes.data(), bytes.size());
            },
            [&](int fd) { connections_.erase(fd); },
            [&](int fd) { connections_.emplace(fd, std::make_unique<Connection>(*this, fd)); });
        for (auto at = connections_.begin(); at != connections_.end(); ) {
            if (at->second->handler.answered && server_.drained(at->first)) {
                server_.close(at->first);
                at = connections_.erase(at);
                worked = true;
            } else {
                ++at;
            }
        }
        return worked;
    }

private:
    // What the router chart asks its owner: where a box connects, and the keys it is handed - its gateway's, with the
    // gateway's address and port - and that the session is over, answered either way.
    struct Handler {
        Router& router;
        bool answered = false;
        nnfrouter::RoutingAnswer route(auto box_id, auto broker_id) {
            auto answer = router.gateway_.route(box_id, broker_id);
            if (!answer.refused) {
                answer.address = router.address_;
                answer.port = router.port_;
            }
            return answer;
        }
        void logout() { answered = true; }
    };

    // Writes a connection's answer through the Tls server.
    struct Send {
        net::TlsServer* server;
        int fd;
        void operator()(const char* data, std::size_t length) const { server->send(fd, data, length); }
    };

    // One box's connection: its handler, then its session, which holds the handler.
    struct Connection {
        Connection(Router& router, int fd) : handler{router}, session(Send{&router.server_, fd}, handler) {}
        Handler handler;
        nnfrouter::Session<Send, Handler> session;
    };

    const Gateway& gateway_;
    std::string address_;
    std::uint16_t port_;
    net::TlsServer server_;
    std::map<int, std::unique_ptr<Connection>> connections_;
};

}  // namespace sim::orderentry::nnfdirect
