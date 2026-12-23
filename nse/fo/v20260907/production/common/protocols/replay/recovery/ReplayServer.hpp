#pragma once

#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include "../../../run/Clock.hpp"
#include "external/recovery-tbt/v7.1/structs/StreamHeader.hpp"
#include "external/recovery-tbt/v7.1/messages/application/TickDataRecoveryRequestMessage.hpp"
#include "external/recovery-tbt/v7.1/messages/application/TickDataRecoveryResponseMessage.hpp"

namespace sim::replay::recovery {

namespace replay_ns = ::nseindia::nsefo::recovery::tbt::v7_1;

// The Recovery service (Range, generated from NseIndia.NseFo.Recovery.Tbt.v7.1): a client connects and asks by
// tick_data_recovery_request_message, is answered by tick_data_recovery_response_message - fields.request_status 'S' or 'E' - and then served
// the run of the Mtbt feed's messages it asked for, each framed by 'Stream Header' under its own number.
// Its session is Nse Mtbt Recovery's. Messages arrive from the Mtbt feed in publish order, numbered from 1.
template <typename Send>
class Server {
public:
    // The stream it serves, as the feed's session names it; a request naming another is refused.
    explicit Server(std::string_view stream) { std::from_chars(stream.data(), stream.data() + stream.size(), stream_); }

    // A new client connection, writing through `send`; returns the session's own number, handed out once.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        const bool admitted = admits();
        auto& held = *clients_.emplace(client, std::make_unique<Client>(std::move(send))).first->second;
        if (admitted) { wait(held); } else { held.state = State::ended; }   // past its connections: let go, answered nothing
        return client;
    }

    // A client that has gone: what it was still owed, it is owed no longer.
    void disconnect(std::size_t client) { clients_.erase(client); }

    // What a client sends. Its first whole request is judged and answered; what it sends while it is
    // served, or once its session is over, is not read.
    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        const auto held = clients_.find(client);
        if (held == clients_.end()) return;
        auto& asking = *held->second;
        if (asking.state != State::waiting) return;
        asking.received.append(data, length);
        if (asking.received.size() < sizeof(replay_ns::tick_data_recovery_request_message)) return;
        const bool accepted = judge(asking, asking.received.data());
        asking.received.erase(0, sizeof(replay_ns::tick_data_recovery_request_message));
        respond(asking, accepted);
        if (accepted) {
            asking.state = State::serving;
            return;
        }
        // Refused, the session is over, and its owner closes the connection.
        asking.state = State::ended;
    }

    // One message the feed published, in publish order.
    void on_message(const char* message, std::size_t length) {
        ++seen_;
        messages_.emplace_back(message, length);
    }

    // What each accepted client is owed, sent from the service's own thread.
    bool pump() {
        bool worked = false;
        for (auto& [number, client] : clients_) {
            if (client->state != State::serving) continue;
            // The run asked for, each message under its own number, as the feed numbered it.
            for (std::uint64_t sequence = client->from; sequence <= client->to; ++sequence) serve(*client, sequence);
            end(*client);
            worked = true;
        }
        return worked;
    }

    // The time: the loop calls it.
    // A connection that has asked nothing 1 second(s) after it opened is let go, answered nothing.
    void tick() {
        const auto now = sim::clock::paced();
        for (auto& [number, client] : clients_) if (client->state == State::waiting && now >= client->due) client->state = State::ended;
    }

    // Is a client's session over, its connection the loop's to close once what it was sent has gone?
    bool ended(std::size_t client) const {
        const auto held = clients_.find(client);
        return held == clients_.end() || held->second->state == State::ended;
    }

    std::uint64_t stream() const { return stream_; }
    std::uint64_t seen() const { return seen_; }
    std::size_t stored() const { return messages_.size(); }
    std::size_t clients() const { return clients_.size(); }

private:
    // Where a connection stands in its session: waiting to ask, being served, or over - over and let go by
    // its owner where the session says it ends.
    enum class State { waiting, serving, over, ended };

    struct Client {
        explicit Client(Send writer) : send(std::move(writer)) {}
        Send send;
        State state = State::waiting;
        std::string received;   // the request, as far as it has arrived
        std::uint64_t from = 0, to = 0;   // the run it asked for
        std::chrono::steady_clock::time_point due{};   // when it is let go if it has not asked
    };

    // Waiting to ask.
    void wait(Client& client) {
        client.state = State::waiting;
        client.due = sim::clock::paced() + std::chrono::seconds(1);
    }

    // Is a new connection taken? Its limits are the venue's: a connection past them is let go, answered nothing.
    bool admits() {
        std::size_t open = 0;
        for (const auto& [number, client] : clients_) if (client->state != State::ended) ++open;
        if (open >= 13) return false;   // the most open at once
        const auto now = sim::clock::paced();
        std::size_t kept = 0;
        for (const auto at : opened_) if (now - at < std::chrono::seconds(1)) opened_[kept++] = at;
        opened_.resize(kept);
        if (opened_.size() >= 100) return false;   // the most opened in a second
        if (!opened_.empty() && now - opened_.back() < std::chrono::milliseconds(10)) return false;   // the least time between two
        opened_.push_back(now);
        return true;
    }

    // Is the request one this service serves? Its kind, the stream it names, and the run it asks for.
    bool judge([[maybe_unused]] Client& client, const char* bytes) const {
        if (bytes[0] != 'R') return false;   // not tick_data_recovery_request_message
        [[maybe_unused]] const auto& m = *replay_ns::tick_data_recovery_request_message::parse(reinterpret_cast<const std::byte*>(bytes));
        if (static_cast<std::int64_t>(m.fields.stream_id.get().value()) != static_cast<std::int64_t>(stream_)) return false;   // another stream
        client.from = static_cast<std::uint64_t>(m.fields.start_sequence_number.get().value());
        client.to = static_cast<std::uint64_t>(m.fields.end_sequence_number.get().value());
        // A run of what was published: from the first message on, and ending no later than the last.
        if (client.from == 0 || client.from > client.to || client.to > messages_.size()) return false;
        if (client.to - client.from + 1 > 300000) return false;   // longer than one request is served
        return true;
    }

    // tick_data_recovery_response_message: whether the request is served, behind 'Stream Header'.
    void respond(Client& client, bool accepted) {
        replay_ns::tick_data_recovery_response_message response{};
        put(response.fields.request_status, accepted ? 'S' : 'E');
        frame_.assign(sizeof(replay_ns::stream_header) + sizeof response, '\0');
        auto* header = replay_ns::stream_header::parse(reinterpret_cast<std::byte*>(frame_.data()));
        put(header->message_length, frame_.size());   // the length, as 'Stream Packet' reads it
        put(header->stream_id, stream_);
        put(header->sequence_number, 0);
        std::memcpy(frame_.data() + sizeof(*header), &response, sizeof response);
        client.send(frame_.data(), frame_.size());
    }

    // One message the feed published, behind 'Stream Header' under its own number, as the feed framed it.
    void serve(Client& client, std::uint64_t sequence) {
        const std::string& message = messages_[sequence - 1];
        frame_.assign(sizeof(replay_ns::stream_header), '\0');
        frame_.append(message);
        auto* header = replay_ns::stream_header::parse(reinterpret_cast<std::byte*>(frame_.data()));
        put(header->message_length, frame_.size());   // the length, as 'Stream Packet' reads it
        put(header->stream_id, stream_);
        put(header->sequence_number, sequence);
        client.send(frame_.data(), frame_.size());
    }

    // Served, the session is over, and its owner closes the connection once what it sent has gone.
    void end(Client& client) { client.state = State::ended; }

    // A field written as its type holds it.
    template <typename Field, typename Value>
    static void put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }

    std::uint64_t stream_ = 0;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::uint64_t seen_ = 0;
    std::string frame_;   // what is being sent, kept to be written again
    std::vector<std::chrono::steady_clock::time_point> opened_;   // when each connection taken in the last second opened, the latest last
    std::vector<std::string> messages_;   // every message the feed published, the first numbered 1
};

}
