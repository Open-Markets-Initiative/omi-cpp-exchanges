#pragma once

#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include "../../../run/Clock.hpp"
#include "external/deepplus-snap/v1.06/structs/MessageHeader.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotRequestMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotStartMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/ErrorResponseMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotDataMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotEndMessage.hpp"
#include "external/deepplus-iextp/v1.05/structs/IextpHeader.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/AddOrderMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderDeleteMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderExecutedMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderModifyMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SecurityDirectoryMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SystemEventMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/TradingStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SecurityEventMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OperationalHaltStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/ShortSalePriceTestStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/RetailLiquidityIndicatorMessage.hpp"

namespace sim::replay::deepplussnap {

namespace replay_ns = ::iex::iexequities::deepplus::snap::v1_06;
namespace feed_ns = ::iex::iexequities::deepplus::iextp::v1_05;

// snapshot_data_message's fields.iextp_header is laid out as the DeepPlus feed's own iextp_header, which is filled into it.
static_assert(sizeof(std::declval<replay_ns::snapshot_data_message&>().fields.iextp_header) == sizeof(feed_ns::iextp_header), "DeepPlusSnap: fields.iextp_header is not laid out as the DeepPlus feed's iextp_header");

// The DeepPlusSnap service (Snapshot, generated from Iex.IexEquities.DeepPlus.Snap.v1.06): a client connects and asks by
// snapshot_request_message; refused, it is answered by error_response_message, its fields.reject_reason_code saying why; served, by the snapshot
// whole - snapshot_start_message, saying the response's length, each message it lists wrapped in snapshot_data_message, and snapshot_end_message.
// Its session is Iex Snap's. Messages arrive from the DeepPlus feed in publish order, numbered from 1.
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

    // What a client sends. Its first whole request is judged, and refused or served; another it sends while it
    // is served is refused, and what it sends once its session is over is not read.
    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        const auto held = clients_.find(client);
        if (held == clients_.end()) return;
        auto& asking = *held->second;
        if (asking.state == State::serving) {
            asking.received.append(data, length);
            busy(asking);
            return;
        }
        if (asking.state != State::waiting) return;
        asking.received.append(data, length);
        if (asking.received.size() < sizeof(replay_ns::message_header)) return;
        const std::size_t whole = static_cast<std::size_t>(replay_ns::message_header::parse(reinterpret_cast<const std::byte*>(asking.received.data()))->message_length.get().value()) + 2;
        if (asking.received.size() < whole) return;
        const auto refusal = judge(asking.received.data(), whole);
        asking.received.erase(0, whole);
        if (!refusal) {
            asking.state = State::serving;
            busy(asking);
            return;
        }
        refuse(asking, *refusal);
        // Refused, the session is over, and its owner closes the connection.
        asking.state = State::ended;
    }

    // One message the feed published, in publish order: kept with where and when it was published.
    void on_message(const char* message, std::size_t length) {
        ++seen_;
        const Stamp here{ seen_, offset_, static_cast<std::uint64_t>(sim::clock::now_nanos()) };
        offset_ += length;
        if (length <= 2) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(message);
        // What the snapshot serves ahead of the book, kept as the feed published it.
        if (message[2] == 'D') {
            const auto& m = *feed_ns::security_directory_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_0_[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)] = Kept{ here, std::string(message, length) };
        }
        if (message[2] == 'S') {
            const auto& m = *feed_ns::system_event_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_1_ = Kept{ here, std::string(message, length) };
        }
        if (message[2] == 'H') {
            const auto& m = *feed_ns::trading_status_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_2_0_[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)] = Kept{ here, std::string(message, length) };
        }
        if (message[2] == 'E') {
            const auto& m = *feed_ns::security_event_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_2_1_[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)] = Kept{ here, std::string(message, length) };
        }
        if (message[2] == 'O') {
            const auto& m = *feed_ns::operational_halt_status_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_2_2_[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)] = Kept{ here, std::string(message, length) };
        }
        if (message[2] == 'P') {
            const auto& m = *feed_ns::short_sale_price_test_status_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_2_3_[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)] = Kept{ here, std::string(message, length) };
        }
        if (message[2] == 'I') {
            const auto& m = *feed_ns::retail_liquidity_indicator_message::parse(const_cast<std::byte*>(bytes));
            (void)m;
            kept_2_5_[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)] = Kept{ here, std::string(message, length) };
        }
        switch (message[2]) {
            case 'a': {
                const auto& m = *feed_ns::add_order_message::parse(const_cast<std::byte*>(bytes));
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id.get().value());
                // A resting order joins the book.
                book_[reference].assign(message, length);
                stamped_[reference] = here;
                break;
            }
            case 'R': {
                const auto& m = *feed_ns::order_delete_message::parse(const_cast<std::byte*>(bytes));
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id_reference.get().value());
                // A canceled order leaves it.
                book_.erase(reference);
                stamped_.erase(reference);
                break;
            }
            case 'L': {
                const auto& m = *feed_ns::order_executed_message::parse(const_cast<std::byte*>(bytes));
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id_reference.get().value());
                // An execution takes its shares off the order that was resting.
                auto held = book_.find(reference);
                if (held == book_.end()) break;
                auto& resting = *feed_ns::add_order_message::parse(reinterpret_cast<std::byte*>(held->second.data()));
                const auto executed = static_cast<std::uint64_t>(m.fields.size.get().value());
                const auto open = static_cast<std::uint64_t>(resting.fields.size.get().value());
                if (executed >= open) { book_.erase(held); stamped_.erase(reference); break; }
                resting.fields.size.set(static_cast<std::remove_cvref_t<decltype(resting.fields.size.get().value())>>(open - executed));
                break;
            }
            case 'M': {
                const auto& m = *feed_ns::order_modify_message::parse(const_cast<std::byte*>(bytes));
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id_reference.get().value());
                // An order restated where it rests: its whole size now, keeping its place; none left takes it off.
                auto held = book_.find(reference);
                if (held == book_.end()) break;
                auto& resting = *feed_ns::add_order_message::parse(reinterpret_cast<std::byte*>(held->second.data()));
                const auto left = static_cast<std::uint64_t>(m.fields.size.get().value());
                if (left == 0) { book_.erase(held); stamped_.erase(reference); break; }
                resting.fields.size.set(static_cast<std::remove_cvref_t<decltype(resting.fields.size.get().value())>>(left));
                break;
            }
            default: break;   // a message the book is not kept from
        }
    }

    // What each accepted client is owed, sent from the service's own thread.
    bool pump() {
        bool worked = false;
        for (auto& [number, client] : clients_) {
            if (client->state != State::serving) continue;
            respond(*client);
            end(*client);
            worked = true;
        }
        return worked;
    }

    // The time: the loop calls it.
    // A connection that has asked nothing 10 second(s) after it opened is let go, answered nothing.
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
    std::size_t held() const { return book_.size(); }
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
        std::chrono::steady_clock::time_point due{};   // when it is let go if it has not asked
    };

    struct Stamp { std::uint64_t sequence = 0; std::uint64_t offset = 0; std::uint64_t time = 0; };   // where and when the feed published a message
    struct Kept { Stamp stamp; std::string message; };   // a message, and where and when it was published
    std::map<std::string, Kept> kept_0_;   // the last security_directory_message for each fields.symbol
    std::optional<Kept> kept_1_;   // the last system_event_message
    std::map<std::string, Kept> kept_2_0_;   // the last trading_status_message for each fields.symbol
    std::map<std::string, Kept> kept_2_1_;   // the last security_event_message for each fields.symbol
    std::map<std::string, Kept> kept_2_2_;   // the last operational_halt_status_message for each fields.symbol
    std::map<std::string, Kept> kept_2_3_;   // the last short_sale_price_test_status_message for each fields.symbol
    std::map<std::string, Kept> kept_2_5_;   // the last retail_liquidity_indicator_message for each fields.symbol
    std::map<std::uint64_t, Stamp> stamped_;   // where and when each resting order took its place

    // Waiting to ask.
    void wait(Client& client) {
        client.state = State::waiting;
        client.due = sim::clock::paced() + std::chrono::seconds(10);
    }

    // Is the request one this service serves? None where it is; the reason it is refused where it is not.
    std::optional<long long> judge(const char* bytes, std::size_t whole) const {
        if (whole < sizeof(replay_ns::snapshot_request_message) || bytes[2] != 'r') return 'U';   // not snapshot_request_message
        [[maybe_unused]] const auto& m = *replay_ns::snapshot_request_message::parse(reinterpret_cast<const std::byte*>(bytes));
        if (static_cast<std::int64_t>(m.fields.session_id.get().value()) != static_cast<std::int64_t>(stream_)) return 'S';   // another stream
        // A snapshot reflects every message published; one asked to reflect a later one is not yet available. 0 asks for the latest.
        if (static_cast<std::uint64_t>(m.fields.minimum_sequence_number.get().value()) > seen_) return 'R';
        return std::nullopt;
    }

    // error_response_message: the request refused, fields.reject_reason_code saying why.
    void refuse(Client& client, long long reason) {
        replay_ns::error_response_message refusal{};
        put(refusal.fields.reject_reason_code, reason);
        client.send(reinterpret_cast<const char*>(&refusal), sizeof refusal);
    }

    // Each whole request a client sends while the one before it is served: refused, the one before served still.
    void busy(Client& asking) {
        while (asking.received.size() >= sizeof(replay_ns::message_header)) {
            const std::size_t whole = static_cast<std::size_t>(replay_ns::message_header::parse(reinterpret_cast<const std::byte*>(asking.received.data()))->message_length.get().value()) + 2;
            if (asking.received.size() < whole) return;
            asking.received.erase(0, whole);
            refuse(asking, 'E');
        }
    }

    // The snapshot, whole: snapshot_start_message, then what it lists, in its order, then snapshot_end_message; snapshot_start_message's fields.snapshot_length
    // says how long all of it is, itself included, so it is written once the rest is.
    void respond(Client& client) {
        response_.clear();
        replay_ns::snapshot_start_message start{};
        response_.append(reinterpret_cast<const char*>(&start), sizeof start);
        for (const auto& [key, kept] : kept_0_) serve(kept.stamp, kept.message);
        if (kept_1_) serve(kept_1_->stamp, kept_1_->message);
        // Each instrument whole, in the order of its fields.symbol's bytes: what the group lists, in its order.
        {
            std::map<std::string, std::map<std::uint64_t, std::uint64_t>> instruments;   // each instrument, and its resting orders in their order
            for (const auto& [key, kept] : kept_2_0_) instruments[key.substr(0, 8)];
            for (const auto& [key, kept] : kept_2_1_) instruments[key.substr(0, 8)];
            for (const auto& [key, kept] : kept_2_2_) instruments[key.substr(0, 8)];
            for (const auto& [key, kept] : kept_2_3_) instruments[key.substr(0, 8)];
            for (const auto& [key, kept] : kept_2_5_) instruments[key.substr(0, 8)];
            for (const auto& [reference, resting] : book_) {
                const auto& m = *feed_ns::add_order_message::parse(const_cast<std::byte*>(reinterpret_cast<const std::byte*>(resting.data())));
                instruments[std::string(reinterpret_cast<const char*>(&m.fields.symbol), sizeof m.fields.symbol)][stamped_.at(reference).sequence] = reference;
            }
            for (const auto& [instrument, orders] : instruments) {
                if (const auto kept = kept_2_0_.find(instrument); kept != kept_2_0_.end()) serve(kept->second.stamp, kept->second.message);
                if (const auto kept = kept_2_1_.find(instrument); kept != kept_2_1_.end()) serve(kept->second.stamp, kept->second.message);
                if (const auto kept = kept_2_2_.find(instrument); kept != kept_2_2_.end()) serve(kept->second.stamp, kept->second.message);
                if (const auto kept = kept_2_3_.find(instrument); kept != kept_2_3_.end()) serve(kept->second.stamp, kept->second.message);
                for (const auto& [place, reference] : orders) serve(stamped_.at(reference), book_.at(reference));
                if (const auto kept = kept_2_5_.find(instrument); kept != kept_2_5_.end()) serve(kept->second.stamp, kept->second.message);
            }
        }
        // snapshot_end_message: the last message the snapshot reflects.
        {
            replay_ns::snapshot_end_message end{};
            put(end.fields.snapshot_sequence_number, seen_);
            response_.append(reinterpret_cast<const char*>(&end), sizeof end);
        }
        put(replay_ns::snapshot_start_message::parse(reinterpret_cast<std::byte*>(response_.data()))->fields.snapshot_length, response_.size());
        client.send(response_.data(), response_.size());
    }

    // One message the feed published, wrapped in snapshot_data_message: the feed's iextp_header as its publisher fills one for the
    // message alone, with the sequence number, stream offset and time it was published at; fields.iex_tp_message_block_length; then the message.
    void serve(const Stamp& stamp, const std::string& message) {
        const std::size_t at = response_.size();
        response_.append(reinterpret_cast<const char*>(&data_), data_head_);
        response_.append(message);
        auto* data = replay_ns::snapshot_data_message::parse(reinterpret_cast<std::byte*>(response_.data() + at));
        put(replay_ns::message_header::parse(reinterpret_cast<std::byte*>(response_.data() + at))->message_length, response_.size() - at - 2);   // the length, as 'Message' reads it
        put(data->fields.iex_tp_message_block_length, message.size());
        [[maybe_unused]] const std::size_t packet = response_.size() - at - header_at_;   // the header and all that follows it
        auto* header = feed_ns::iextp_header::parse(reinterpret_cast<std::byte*>(&data->fields.iextp_header));
        header->version.set(1);
        // reserved: reserved, left zero as data_ holds it
        header->message_protocol_id.set(32773);
        header->channel_id.set(1);
        header->session_id.set(static_cast<decltype(header->session_id)::result_type::value_type>(stream_));
        header->payload_length.set(static_cast<std::uint16_t>(packet - sizeof(*header) + 0));
        header->message_count.set(1);
        header->stream_offset.set(stamp.offset);
        header->first_message_sequence_number.set(stamp.sequence);
        header->send_time.set(stamp.time);
    }

    // Served, the session is over; the client hangs up.
    void end(Client& client) { client.state = State::over; }

    // A field written as its type holds it.
    template <typename Field, typename Value>
    static void put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }

    std::string session_;
    std::uint64_t stream_ = 0;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::uint64_t seen_ = 0;
    std::uint64_t offset_ = 0;   // the bytes of every message published, where the next one is in the stream
    std::map<std::uint64_t, std::string> book_;   // each resting order, by its reference, as the feed published it
    std::string response_;   // what is being sent, built whole
    replay_ns::snapshot_data_message data_{};   // its framing as the model states it, which each message wrapped is written over
    std::size_t header_at_ = static_cast<std::size_t>(reinterpret_cast<const char*>(&data_.fields.iextp_header) - reinterpret_cast<const char*>(&data_));
    std::size_t data_head_ = static_cast<std::size_t>(reinterpret_cast<const char*>(&data_.fields.iex_tp_message_block_length) - reinterpret_cast<const char*>(&data_)) + sizeof data_.fields.iex_tp_message_block_length;
};

}
