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
#include "../../replay/deepgapfill/structs/GapFillRequestMessage.hpp"
#include "../../replay/deepgapfill/structs/RequestRangeBlock.hpp"
#include "../../replay/deepgapfill/structs/IextpHeader.hpp"
#include "../../marketdata/deepplus/structs/IextpHeader.hpp"

namespace sim::replay::deepplusgapfill {

namespace replay_ns = ::iex::iexequities::iextpgapfill::tcp::v1_26;
namespace feed_ns = ::iex::iexequities::deepplus::iextp::v1_05;

// What it serves is the DeepPlus feed's own packet: Iex.IexEquities.IexTpGapFill.Tcp.v1.26 frames it in its iextp_header, laid out as the feed's iextp_header.
static_assert(sizeof(replay_ns::iextp_header) == sizeof(feed_ns::iextp_header), "DeepPlusGapFill: iextp_header is not laid out as the DeepPlus feed's iextp_header");

// The DeepPlusGapFill service (Retransmission, generated from Iex.IexEquities.IexTpGapFill.Tcp.v1.26): a client connects and asks by gap_fill_request_message,
// its request_range_count saying how many request_range_blocks follow, each naming a run of the DeepPlus feed's messages, first_message_sequence_number
// to last_message_sequence_number; served, it is sent those messages again in the feed's own packets, as the feed numbered and offset them;
// refused, its session ends with nothing sent. Its session is Iex Gap Fill's. Messages arrive from the DeepPlus
// feed in publish order, numbered from 1.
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

    // What a client sends: each whole request is judged, its runs added to what it is owed or its session ended. A
    // further request may follow while it is served, as the session allows; once its session is over, nothing is read.
    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        const auto held = clients_.find(client);
        if (held == clients_.end()) return;
        auto& asking = *held->second;
        if (asking.state == State::ended) return;
        asking.received.append(data, length);
        while (asking.state != State::ended && asking.received.size() >= sizeof(replay_ns::gap_fill_request_message)) {
            const auto blocks = static_cast<std::uint64_t>(whole(replay_ns::gap_fill_request_message::parse(reinterpret_cast<const std::byte*>(asking.received.data()))->request_range_count));
            const std::size_t request = sizeof(replay_ns::gap_fill_request_message) + blocks * sizeof(replay_ns::request_range_block);
            if (asking.received.size() < request) return;
            const bool served = judge(asking, asking.received.data(), blocks);
            asking.received.erase(0, request);
            // Refused, the request is ignored and the session over: its owner closes the connection, nothing sent.
            asking.state = served ? State::serving : State::ended;
        }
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
    // A connection that has asked nothing 1 second(s) after it opened is let go, sent nothing.
    void tick() {
        const auto now = std::chrono::steady_clock::now();
        for (auto& [number, client] : clients_) if (client->state == State::waiting && now >= client->due) client->state = State::ended;
    }

    // Is a client's session over, its connection the loop's to close once what it was sent has gone?
    bool ended(std::size_t client) const {
        const auto held = clients_.find(client);
        return held == clients_.end() || held->second->state == State::ended;
    }

    std::uint64_t stream() const { return stream_; }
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
        std::chrono::steady_clock::time_point due{};   // when it is let go if it has not asked
    };

    // Where and when a message was published, and where its bytes are kept.
    struct Stamp { std::uint64_t offset = 0, time = 0; std::size_t at = 0, length = 0; };

    // Waiting to ask.
    void wait(Client& client) {
        client.state = State::waiting;
        client.due = std::chrono::steady_clock::now() + std::chrono::seconds(1);
    }

    // Is the request one this service serves? Where it is, its runs are owed after any asked before; where it is not,
    // nothing of it is.
    bool judge(Client& client, const char* bytes, std::uint64_t blocks) {
        const auto& m = *replay_ns::gap_fill_request_message::parse(reinterpret_cast<const std::byte*>(bytes));
        if (whole(m.session_id) != static_cast<long long>(stream_)) return false;   // another stream
        if (whole(m.version) != 1) return false;   // not as the DeepPlus feed's header holds it
        if (whole(m.message_protocol_id) != 32773) return false;   // not as the DeepPlus feed's header holds it
        if (whole(m.channel_id) != 1) return false;   // not as the DeepPlus feed's header holds it
        if (whole(m.request_type) != 1) return false;   // runs named some other way than by sequence number
        // A request naming no run asks for nothing to be served.
        if (blocks == 0) return false;
        // Each run begins at 1 or after, ends no earlier than it begins, and begins past every run asked for before it on
        // the connection, so runs neither overlap nor go back.
        std::uint64_t asked = client.asked;
        std::vector<Run> runs;
        for (std::uint64_t at = 0; at < blocks; ++at) {
            const auto& block = *replay_ns::request_range_block::parse(reinterpret_cast<const std::byte*>(bytes + sizeof(replay_ns::gap_fill_request_message) + at * sizeof(replay_ns::request_range_block)));
            const long long from = whole(block.first_message_sequence_number);
            const long long to = whole(block.last_message_sequence_number);
            if (from < 1 || to < from || static_cast<std::uint64_t>(from) <= asked) return false;
            runs.push_back(Run{ static_cast<std::uint64_t>(from), static_cast<std::uint64_t>(to) });
            asked = static_cast<std::uint64_t>(to);
        }
        client.asked = asked;
        client.owed.insert(client.owed.end(), runs.begin(), runs.end());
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

    // One packet of a run, from its first message not yet sent: the feed's iextp_header as its publisher fills one, numbered,
    // placed and stamped as its first message was published, then as many of the run's messages as the feed packs in one.
    void segment(Client& client, Run& run) {
        const std::uint64_t first = run.from;
        const Stamp& stamp = kept_[first - 1];
        packet_.assign(sizeof(feed_ns::iextp_header), '\0');
        std::uint16_t count = 0;
        while (run.from <= run.to && run.from <= kept_.size()) {
            const Stamp& next = kept_[run.from - 1];
            if (count > 0 && packet_.size() + next.length > kMtu) break;
            packet_.append(bytes_, next.at, next.length);
            ++count;
            ++run.from;
        }
        [[maybe_unused]] const std::size_t packet = packet_.size();   // the header and all that follows it
        auto* header = feed_ns::iextp_header::parse(reinterpret_cast<std::byte*>(packet_.data()));
        header->version.set(1);
        // reserved: reserved, left zero as assigned
        header->message_protocol_id.set(32773);
        header->channel_id.set(1);
        header->session_id.set(static_cast<decltype(header->session_id)::result_type::value_type>(stream_));
        header->payload_length.set(static_cast<std::uint16_t>(packet - sizeof(*header) + 0));
        header->message_count.set(count);
        header->stream_offset.set(stamp.offset);
        header->first_message_sequence_number.set(first);
        header->send_time.set(stamp.time);
        client.send(packet_.data(), packet_.size());
    }

    // Served, the session is over, and its owner closes the connection once what it sent has gone.
    void end(Client& client) { client.state = State::ended; }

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
