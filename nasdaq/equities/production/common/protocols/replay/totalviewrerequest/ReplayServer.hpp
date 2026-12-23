#pragma once

#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include "../../../run/Clock.hpp"
#include "external/mold64rerequest-udp/v1.0/structs/RequestMessage.hpp"
#include "external/mold64rerequest-udp/v1.0/structs/PacketHeader.hpp"
#include "external/totalview-itch/v5.0.2026/structs/PacketHeader.hpp"

namespace sim::replay::totalviewrerequest {

namespace replay_ns = ::nasdaq::common::mold64rerequest::udp::v1_0;
namespace feed_ns = ::nasdaq::nsmequities::totalview::itch::v5_0_2026;

// What it serves is the TotalView feed's own packet: Nasdaq.Common.Mold64Rerequest.Udp.v1.0 frames it in its packet_header, laid out as the feed's packet_header.
static_assert(sizeof(replay_ns::packet_header) == sizeof(feed_ns::packet_header), "TotalViewRerequest: packet_header is not laid out as the TotalView feed's packet_header");

// The TotalViewRerequest service (Retransmission, generated from Nasdaq.Common.Mold64Rerequest.Udp.v1.0): a client asks by request_message, naming one run
// of the TotalView feed's messages, from sequence_number, requested_message_count of them; served, it is sent those messages again in the feed's
// own packets, as the feed numbered and offset them, one packet a request; refused, its session ends with nothing sent.
// Its session is MoldUdp64 Re-request's. Messages arrive from the TotalView feed in publish order, numbered from 1.
template <typename Send>
class Server {
public:
    // The stream it serves, as the feed's session names it; a request naming another is refused.
    explicit Server(std::string_view stream) : session_(stream) { std::from_chars(stream.data(), stream.data() + stream.size(), stream_); }

    // A new client connection, writing through `send`; returns the session's own number, handed out once.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        wait(*clients_.emplace(client, std::make_unique<Client>(std::move(send))).first->second);
        return client;
    }

    // A client that has gone: what it was still owed, it is owed no longer.
    void disconnect(std::size_t client) { clients_.erase(client); }

    // What a client sends: each datagram is one request, whole, and one of any other length is not one it serves.
    // A further request may follow while it is served, as the session allows; once its session is over, nothing is read.
    // Refused, the request is ignored and the session over: its owner closes it, nothing sent.
    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        const auto held = clients_.find(client);
        if (held == clients_.end()) return;
        auto& asking = *held->second;
        if (asking.state == State::ended) return;
        const bool served = length == sizeof(replay_ns::request_message) && judge(asking, data);
        asking.state = served ? State::serving : State::ended;
    }

    // One message the feed published, in publish order: kept, with where in the stream and when it was published.
    void on_message(const char* message, std::size_t length) {
        kept_.push_back(Stamp{ offset_, static_cast<std::uint64_t>(sim::clock::now_nanos()), bytes_.size(), length });
        bytes_.append(message, length);
        offset_ += length;
    }

    // What each client being served is owed, 64 packets a turn, so what the feed publishes meanwhile is read between turns.
    bool pump() {
        bool worked = false;
        for (auto& [number, client] : clients_) {
            if (client->state != State::serving) continue;
            serve(*client);
            worked = true;
        }
        return worked;
    }

    // The time: the loop calls it.
    void tick() {}   // nothing in the session waits on the clock

    // Is a client's session over, its connection the loop's to close once what it was sent has gone?
    bool ended(std::size_t client) const {
        const auto held = clients_.find(client);
        return held == clients_.end() || held->second->state == State::ended;
    }

    std::uint64_t stream() const { return stream_; }
    std::string_view session() const { return session_; }
    std::uint64_t seen() const { return kept_.size(); }
    std::size_t clients() const { return clients_.size(); }

private:
    // Where a connection stands in its session: waiting to ask, being served, or over - over and let go by its
    // owner, once what it was sent has gone.
    enum class State { waiting, serving, ended };

    // A run of sequence numbers owed, its first not yet sent and its last, both included.
    struct Run { std::uint64_t from = 0, to = 0; };

    struct Client {
        explicit Client(Send writer) : send(std::move(writer)) {}
        Send send;
        State state = State::waiting;
        std::string received;   // what it has sent, as far as a request has arrived
        std::deque<Run> owed;   // the runs it asked for, in order, less what it has been sent
        std::uint64_t asked = 0;   // the last sequence number any run it asked for ends at: the next must begin past it
    };

    // Where and when a message was published, and where its bytes are kept.
    struct Stamp { std::uint64_t offset = 0, time = 0; std::size_t at = 0, length = 0; };

    // Waiting to ask.
    void wait(Client& client) {
        client.state = State::waiting;
    }

    // Is the request one this service serves? Where it is, its run is owed after any asked before; where it is not, nothing
    // of it is.
    bool judge(Client& client, const char* bytes) {
        const auto& m = *replay_ns::request_message::parse(reinterpret_cast<const std::byte*>(bytes));
        if (m.session.get_trimmed().value() != session_) return false;   // another session
        const long long from = whole(m.sequence_number);
        const long long many = whole(m.requested_message_count);
        // A run begins at 1 or after, and asks for one message at least.
        if (from < 1 || many < 1) return false;
        // Served one packet a request, a run beginning past what the feed has published has nothing yet to send again.
        if (static_cast<std::uint64_t>(from) > kept_.size()) return false;
        const auto to = static_cast<std::uint64_t>(from) + static_cast<std::uint64_t>(many) - 1;
        client.asked = to;
        client.owed.push_back(Run{ static_cast<std::uint64_t>(from), to });
        return true;
    }

    // A few packets of what a client is owed; the session over once every run is served, or once the next message owed
    // has not yet been published - retransmission caught up with the feed.
    void serve(Client& client) {
        for (int turn = 0; turn < 64; ++turn) {
            while (!client.owed.empty() && client.owed.front().from > client.owed.front().to) client.owed.pop_front();
            if (client.owed.empty() || client.owed.front().from > kept_.size()) {
                end(client);
                return;
            }
            segment(client, client.owed.front());
        }
    }

    // One packet of a run, from its first message not yet sent: the feed's packet_header as its publisher fills one, numbered,
    // placed and stamped as its first message was published, then as many of the run's messages as the feed packs in one.
    void segment(Client& client, Run& run) {
        const std::uint64_t first = run.from;
        const Stamp& stamp = kept_[first - 1];
        packet_.assign(sizeof(feed_ns::packet_header), '\0');
        std::uint16_t count = 0;
        while (run.from <= run.to && run.from <= kept_.size()) {
            const Stamp& next = kept_[run.from - 1];
            if (count > 0 && packet_.size() + next.length > kMtu) break;
            packet_.append(bytes_, next.at, next.length);
            ++count;
            ++run.from;
        }
        // One packet a request: what did not fit is asked for again.
        run.from = run.to + 1;
        [[maybe_unused]] const std::size_t packet = packet_.size();   // the header and all that follows it
        auto* header = feed_ns::packet_header::parse(reinterpret_cast<std::byte*>(packet_.data()));
        header->session.set(session_);
        header->sequence_number.set(first);
        header->message_count.set(count);
        client.send(packet_.data(), packet_.size());
    }

    // Served, the connection may ask again.
    void end(Client& client) { wait(client); }

    // A field read as the whole number it holds.
    template <typename Field>
    static long long whole(const Field& field) { return static_cast<long long>(field.get().value()); }

    static constexpr std::size_t kMtu = 1400;   // the most bytes the feed's publisher packs in a packet, its header included
    std::string session_;
    std::uint64_t stream_ = 0;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::vector<Stamp> kept_;   // every message published, by its sequence number less 1
    std::string bytes_;   // every message published, as it was, one after another
    std::uint64_t offset_ = 0;   // the bytes of every message published, where the next one is in the stream
    std::string packet_;   // the packet being sent, built whole
};

}
