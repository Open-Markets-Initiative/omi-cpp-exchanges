#pragma once

#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace net {

// Non-blocking Tcp connections to one server, one for each client of the component that dials it. dial() opens a
// client's connection and returns what writes to it, nothing where it cannot be opened; hang() closes it. poll()
// hands on each client's bytes, and says when its connection has gone.
class TcpDialler {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    TcpDialler(std::string host, const std::uint16_t port) : host_(std::move(host)), port_(port) {}
    ~TcpDialler() { for (const auto& line : lines_) ::close(line.second.fd); }

    TcpDialler(const TcpDialler&)            = delete;
    TcpDialler& operator=(const TcpDialler&) = delete;

    // The connection may still be under way when this returns: what is written before it is up is kept, in order.
    Send dial(const std::size_t client) {
        hang(client);
        addrinfo wanted{};
        wanted.ai_family   = AF_INET;
        wanted.ai_socktype = SOCK_STREAM;
        addrinfo* found = nullptr;
        if (::getaddrinfo(host_.c_str(), std::to_string(port_).c_str(), &wanted, &found) != 0 || found == nullptr) return {};

        const int fd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) { ::freeaddrinfo(found); return {}; }
        ::fcntl(fd, F_SETFL, ::fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
        const int one = 1;
        ::setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);   // each message as written, as the server sends its own
        const bool refused = ::connect(fd, found->ai_addr, found->ai_addrlen) < 0 && errno != EINPROGRESS;
        ::freeaddrinfo(found);
        if (refused) { ::close(fd); return {}; }

        const auto line = ++dialled_;
        lines_.emplace(client, Line{ fd, line, {} });
        return [this, client, line](const char* data, const std::size_t length) {
            const auto open = lines_.find(client);
            if (open == lines_.end() || open->second.number != line) return;   // hung up since
            open->second.waiting.append(data, length);
            (void)flush(open->second);
        };
    }

    // What is still kept is offered its socket once more first: a session's last word goes before its connection does.
    void hang(const std::size_t client) {
        const auto open = lines_.find(client);
        if (open == lines_.end()) return;
        (void)flush(open->second);
        ::close(open->second.fd);
        lines_.erase(open);
    }

    // Hands `router` what the server sent each client (answered), and tells it of one whose connection has gone
    // (lost). It may hang a client up, or dial it again, as it is told either.
    template <typename Router>
    bool poll(Router& router) {
        bool worked = false;
        std::vector<std::pair<std::size_t, std::uint64_t>> open;
        for (const auto& line : lines_) open.emplace_back(line.first, line.second.number);

        char buffer[4096];
        for (const auto& [client, number] : open) {
            const auto line = lines_.find(client);
            if (line == lines_.end() || line->second.number != number) continue;   // hung up as another was told
            worked = flush(line->second) || worked;
            const auto took = ::recv(line->second.fd, buffer, sizeof buffer, MSG_DONTWAIT);
            if (took > 0) {
                router.answered(client, buffer, static_cast<std::size_t>(took));
                worked = true;
            } else if (took == 0 || (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)) {
                hang(client);
                router.lost(client);
                worked = true;
            }
        }
        return worked;
    }

private:
    struct Line { int fd; std::uint64_t number; std::string waiting; };   // a connection, which it is, and what its socket has not taken yet

    static bool flush(Line& line) {
        if (line.waiting.empty()) return false;
        const auto sent = ::send(line.fd, line.waiting.data(), line.waiting.size(), MSG_NOSIGNAL | MSG_DONTWAIT);
        if (sent <= 0) return false;   // not up yet, full, or gone: the poll's receive says which
        line.waiting.erase(0, static_cast<std::size_t>(sent));
        return true;
    }

    std::string                 host_;
    std::uint16_t               port_;
    std::map<std::size_t, Line> lines_;
    std::uint64_t               dialled_ = 0;
};

}