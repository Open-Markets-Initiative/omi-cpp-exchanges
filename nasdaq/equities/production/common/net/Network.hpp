#pragma once

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace net {

// UDP multicast publisher — sendto() one datagram per published segment. Satisfies the
// FeedServer Publisher concept (callable(const char*, std::size_t)).
class UdpMulticastPublisher {
public:
    UdpMulticastPublisher(const std::string& group, std::uint16_t port) {
        fd_ = ::socket(AF_INET, SOCK_DGRAM, 0);
        unsigned char ttl = 8;
        ::setsockopt(fd_, IPPROTO_IP, IP_MULTICAST_TTL, &ttl, sizeof ttl);
        std::memset(&addr_, 0, sizeof addr_);
        addr_.sin_family = AF_INET;
        addr_.sin_port   = htons(port);
        ::inet_pton(AF_INET, group.c_str(), &addr_.sin_addr);
    }
    ~UdpMulticastPublisher() { if (fd_ >= 0) ::close(fd_); }

    UdpMulticastPublisher(UdpMulticastPublisher&& o) noexcept : fd_(o.fd_), addr_(o.addr_) { o.fd_ = -1; }
    UdpMulticastPublisher(const UdpMulticastPublisher&)            = delete;
    UdpMulticastPublisher& operator=(const UdpMulticastPublisher&) = delete;

    void operator()(const char* data, std::size_t len) {
        if (fd_ >= 0) ::sendto(fd_, data, len, 0, reinterpret_cast<const sockaddr*>(&addr_), sizeof addr_);
    }

private:
    int         fd_ = -1;
    sockaddr_in addr_{};
};

// Non-blocking TCP server — accepts connections and buffers per-connection receive data.
// poll() drains readable sockets and invokes a handler(int fd, std::string_view chunk)
// with whatever bytes arrived; the handler frames/parses. send() writes to one client.
class TcpServer {
public:
    TcpServer(const std::string& host, std::uint16_t port) {
        fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
        int one = 1;
        ::setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port   = htons(port);
        ::inet_pton(AF_INET, host.c_str(), &addr.sin_addr);
        if (::bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof addr) < 0) { ::close(fd_); fd_ = -1; return; }
        ::listen(fd_, 16);
        set_nonblocking(fd_);
    }
    ~TcpServer() { if (fd_ >= 0) ::close(fd_); for (int c : clients_) ::close(c); }

    TcpServer(const TcpServer&)            = delete;
    TcpServer& operator=(const TcpServer&) = delete;

    bool listening() const { return fd_ >= 0; }

    // The port it listens on: the one asked for, or the one the system gave where it was asked for any (0).
    // None (0) where it is not listening.
    std::uint16_t port() const {
        if (fd_ < 0) return 0;
        sockaddr_in bound{};
        socklen_t length = sizeof bound;
        if (::getsockname(fd_, reinterpret_cast<sockaddr*>(&bound), &length) < 0) return 0;
        return ntohs(bound.sin_port);
    }

    // Accept any pending connections, then read from each client and dispatch. Returns
    // whether anything happened, so a component thread knows when it may back off.
    //
    // `gone` is told about a client that hung up. It has to be: a descriptor is a number the
    // kernel hands out again, so whoever keeps state per connection - a session, a parse buffer -
    // must forget it before that number comes round. A session inherited by the next client
    // reads its first bytes as the end of whatever the last one left half-said.
    //
    // `opened` is told about a client as it is accepted, before it has said anything. A session
    // that times its client from the start - a SoupBin server lets go of a client that never logs
    // in - has to exist from the connection, not from its first bytes, or a silent client is never
    // timed at all.
    template <typename Handler, typename Gone, typename Opened>
    bool poll(Handler handler, Gone gone, Opened opened) {
        if (fd_ < 0) return false;

        bool worked = flush();
        for (const int client : std::set<int>(slow_)) {   // too slow to keep up: let go, as a venue lets a slow consumer go
            for (std::size_t i = 0; i < clients_.size(); ++i) {
                if (clients_[i] != client) continue;
                ::close(client);
                clients_.erase(clients_.begin() + static_cast<long>(i));
                break;
            }
            pending_.erase(client);
            slow_.erase(client);
            gone(client);
            worked = true;
        }
        for (int client; (client = ::accept(fd_, nullptr, nullptr)) >= 0; ) {
            set_nonblocking(client);
            // A connection sends each message as written: Nagle's batching would hold a reply behind the client's delayed acknowledgement (JUDGEMENT: no venue states its gateways' socket options).
            int yes = 1;
            ::setsockopt(client, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof yes);
            clients_.push_back(client);
            opened(client);
            worked = true;
        }

        char buffer[4096];
        for (std::size_t i = 0; i < clients_.size(); ) {
            int  client = clients_[i];
            auto n      = ::recv(client, buffer, sizeof buffer, 0);
            if (n > 0) {
                handler(client, std::string_view(buffer, static_cast<std::size_t>(n)));
                worked = true;
                ++i;
            } else if (n == 0) {
                ::close(client);
                clients_.erase(clients_.begin() + static_cast<long>(i));   // client hung up
                pending_.erase(client);
                slow_.erase(client);
                gone(client);
                worked = true;
            } else {
                ++i;   // EWOULDBLOCK: nothing pending right now
            }
        }
        return worked;
    }

    // For a caller that starts nothing as a client connects.
    template <typename Handler, typename Gone>
    bool poll(Handler handler, Gone gone) { return poll(handler, gone, [](int) {}); }

    // Close one client from this side: its session has ended - it went silent past what the
    // session allows. The caller forgets the session itself, as `gone` would have it do.
    // Close a client from this side. What is still kept for it is offered its socket once more first:
    // a session that ends with a last word - SoupBinTCP's Login Reject, a Terminate - says it before
    // the connection goes, where the socket will take it.
    void close(int client) {
        for (std::size_t i = 0; i < clients_.size(); ++i) {
            if (clients_[i] != client) continue;
            if (const auto kept = pending_.find(client); kept != pending_.end())
                (void)::send(client, kept->second.bytes.data() + kept->second.at, kept->second.bytes.size() - kept->second.at, MSG_NOSIGNAL | MSG_DONTWAIT);
            ::close(client);
            clients_.erase(clients_.begin() + static_cast<long>(i));
            pending_.erase(client);
            slow_.erase(client);
            return;
        }
    }

    // Has everything sent to a client gone to its socket? A caller ending a session it has served
    // closes the connection only then, so nothing it served is cut short.
    bool drained(int client) const { return pending_.find(client) == pending_.end(); }

    // For a caller that keeps nothing per connection.
    template <typename Handler>
    bool poll(Handler handler) { return poll(handler, [](int) {}); }

    // Send to a client: what its socket takes now, and the rest - a frame cut short included - kept, in
    // order, for the polls that follow to send as the socket takes it. Nothing is dropped. A client
    // whose kept bytes pass `most` is too slow to keep up, and the next poll lets it go.
    void send(int client, const char* data, std::size_t len) {
        if (const auto kept = pending_.find(client); kept != pending_.end()) {
            kept->second.bytes.append(data, len);
            if (kept->second.bytes.size() - kept->second.at > most) slow_.insert(client);
            return;
        }
        const auto sent = ::send(client, data, len, MSG_NOSIGNAL | MSG_DONTWAIT);   // never SIGPIPE us if the client hung up
        if (sent == static_cast<ssize_t>(len)) return;
        if (sent < 0 && errno != EAGAIN && errno != EWOULDBLOCK) return;   // gone: the next poll sees it hang up
        const auto took = sent > 0 ? static_cast<std::size_t>(sent) : 0;
        pending_[client].bytes.assign(data + took, len - took);
    }

    // Has a client more kept for it than a producer should add to? One that sends a stream - TIP's
    // basic data, a replay - waits for it to drain rather than piling more on.
    bool backed_up(int client) const {
        const auto kept = pending_.find(client);
        return kept != pending_.end() && kept->second.bytes.size() - kept->second.at >= backlog;
    }

    // What a client's socket would not take yet, and how much of it has gone since.
    struct Pending { std::string bytes; std::size_t at = 0; };

    static constexpr std::size_t backlog = std::size_t{ 1 } << 20;   // 1 MiB: a producer waits
    static constexpr std::size_t most    = std::size_t{ 64 } << 20;  // 64 MiB: the client is let go

private:
    // Send what was kept for each client, as far as its socket takes it.
    bool flush() {
        bool worked = false;
        for (auto kept = pending_.begin(); kept != pending_.end(); ) {
            auto& waiting = kept->second;
            const auto sent = ::send(kept->first, waiting.bytes.data() + waiting.at, waiting.bytes.size() - waiting.at, MSG_NOSIGNAL | MSG_DONTWAIT);
            if (sent > 0) {
                waiting.at += static_cast<std::size_t>(sent);
                worked = true;
            } else if (sent < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
                waiting.at = waiting.bytes.size();   // gone: the poll sees it hang up
            }
            if (waiting.at == waiting.bytes.size()) {
                kept = pending_.erase(kept);
            } else {
                if (waiting.at > (std::size_t{ 1 } << 16) && waiting.at * 2 > waiting.bytes.size()) {
                    waiting.bytes.erase(0, waiting.at);   // what has gone, given back now and then rather than each time
                    waiting.at = 0;
                }
                ++kept;
            }
        }
        return worked;
    }

    std::map<int, Pending> pending_;   // what each client's socket has not taken yet
    std::set<int>          slow_;      // clients past `most`, let go at the next poll

    static void set_nonblocking(int fd) {
        ::fcntl(fd, F_SETFL, ::fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
    }

    int              fd_ = -1;
    std::vector<int> clients_;
};

// A Udp server for a service a datagram asks of, answered by datagrams sent back to the source that asked. Each source - an
// address and a port - it hears from is known by a number of its own, as a TcpServer knows a connection, so a caller keeps a
// session for each; each datagram is handed on whole, and what is sent goes back to its source alone. A source never hangs
// up: close() forgets it, nothing sent, and its next datagram opens a session anew.
class UdpServer {
public:
    UdpServer(const std::string& host, std::uint16_t port) {
        fd_ = ::socket(AF_INET, SOCK_DGRAM, 0);
        int one = 1;
        ::setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port   = htons(port);
        ::inet_pton(AF_INET, host.c_str(), &addr.sin_addr);
        if (::bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof addr) < 0) { ::close(fd_); fd_ = -1; return; }
        ::fcntl(fd_, F_SETFL, ::fcntl(fd_, F_GETFL, 0) | O_NONBLOCK);
    }
    ~UdpServer() { if (fd_ >= 0) ::close(fd_); }

    UdpServer(const UdpServer&)            = delete;
    UdpServer& operator=(const UdpServer&) = delete;

    bool listening() const { return fd_ >= 0; }

    // The port it listens on: the one asked for, or the one the system gave where it was asked for any (0).
    std::uint16_t port() const {
        if (fd_ < 0) return 0;
        sockaddr_in bound{};
        socklen_t length = sizeof bound;
        if (::getsockname(fd_, reinterpret_cast<sockaddr*>(&bound), &length) < 0) return 0;
        return ntohs(bound.sin_port);
    }

    // Read the datagrams waiting, a turn's worth: a source heard from for the first time is `opened`, then each datagram
    // is handed to `handler` whole. `gone` is never told: a source does not hang up. Returns whether anything arrived.
    template <typename Handler, typename Gone, typename Opened>
    bool poll(Handler handler, Gone gone, Opened opened) {
        (void)gone;
        if (fd_ < 0) return false;
        bool worked = false;
        for (int turn = 0; turn < 64; ++turn) {
            sockaddr_in from{};
            socklen_t length = sizeof from;
            const auto n = ::recvfrom(fd_, buffer_, sizeof buffer_, 0, reinterpret_cast<sockaddr*>(&from), &length);
            if (n < 0) break;   // EWOULDBLOCK: nothing waiting
            const std::uint64_t key = (std::uint64_t{ from.sin_addr.s_addr } << 16) | from.sin_port;
            auto known = sources_.find(key);
            if (known == sources_.end()) {
                const int source = next_++;
                known = sources_.emplace(key, source).first;
                addresses_.emplace(source, from);
                opened(source);
            }
            handler(known->second, std::string_view(buffer_, static_cast<std::size_t>(n)));
            worked = true;
        }
        return worked;
    }

    // For a caller that starts nothing as a source is first heard from.
    template <typename Handler, typename Gone>
    bool poll(Handler handler, Gone gone) { return poll(handler, gone, [](int) {}); }

    // Send one datagram to a source: as written, nothing kept.
    void send(int source, const char* data, std::size_t len) {
        const auto to = addresses_.find(source);
        if (fd_ < 0 || to == addresses_.end()) return;
        (void)::sendto(fd_, data, len, 0, reinterpret_cast<const sockaddr*>(&to->second), sizeof to->second);
    }

    // Nothing is ever kept for a source: each datagram goes as it is sent.
    bool drained(int) const { return true; }

    // Forget a source, nothing sent: its session is over, and its next datagram opens another.
    void close(int source) {
        const auto at = addresses_.find(source);
        if (at == addresses_.end()) return;
        sources_.erase((std::uint64_t{ at->second.sin_addr.s_addr } << 16) | at->second.sin_port);
        addresses_.erase(at);
    }

private:
    int                            fd_ = -1;
    int                            next_ = 0;    // the number the next source heard from is known by
    std::map<std::uint64_t, int>   sources_;     // each source's number, by its address and port
    std::map<int, sockaddr_in>     addresses_;   // where each source is, by its number
    char                           buffer_[65536];   // a datagram as it arrives
};
}