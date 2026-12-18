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
#include "external/snapshot-tbt/v7.1/structs/SnapshotHeader.hpp"
#include "external/snapshot-tbt/v7.1/structs/StreamHeader.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/OrderBookSnapshotRecoveryRequestMessage.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/OrderBookSnapshotRecoveryResponseMessage.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/NewOrderMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/NewOrderMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/OrderCancellationMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/TradeMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/OrderModificationMessage.hpp"

namespace sim::replay::snapshot {

namespace replay_ns = ::nseindia::nsefo::snapshot::tbt::v7_1;
namespace feed_ns = ::nseindia::nsefo::mtbt::tbt::v7_1;

// A record of the snapshot is the feed's new_order_message as it was published, so the two are laid out alike.
static_assert(sizeof(replay_ns::new_order_message) == sizeof(feed_ns::new_order_message), "Snapshot: a record is not laid out as the Mtbt message it is kept from");

// The Snapshot service (Snapshot, generated from NseIndia.NseFo.Snapshot.Tbt.v7.1): a client connects and asks by
// order_book_snapshot_recovery_request_message, is answered by order_book_snapshot_recovery_response_message - fields.request_status 'S' or 'E' - and then served
// the book as one buffer: 'Snapshot Header', then each order resting, as the Mtbt feed published it.
// Its session is Nse Mtbt Snapshot's. Messages arrive from the Mtbt feed in publish order, numbered from 1.
template <typename Send>
class Server {
public:
    // The stream it serves, as the feed's session names it; a request naming another is refused.
    explicit Server(std::string_view stream) { std::from_chars(stream.data(), stream.data() + stream.size(), stream_); }

    // A new client connection, writing through `send`; returns the session's own number, handed out once.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        wait(*clients_.emplace(client, std::make_unique<Client>(std::move(send))).first->second);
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
        if (asking.received.size() < sizeof(replay_ns::order_book_snapshot_recovery_request_message)) return;
        const bool accepted = judge(asking, asking.received.data());
        asking.received.erase(0, sizeof(replay_ns::order_book_snapshot_recovery_request_message));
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
        if (length <= 0) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(message);
        switch (message[0]) {
            case 'N': {
                const auto& m = *feed_ns::new_order_message::parse(bytes);
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id.get().value());
                // A resting order joins the book.
                book_[reference].assign(message, length);
                break;
            }
            case 'X': {
                const auto& m = *feed_ns::order_cancellation_message::parse(bytes);
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id.get().value());
                // A cancelled order leaves it.
                book_.erase(reference);
                break;
            }
            case 'T': {
                const auto& m = *feed_ns::trade_message::parse(bytes);
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.sell_order_id.get().value());
                // An execution takes its quantity off each order it names that rests in the book: the feed names both
                // sides, and an order it names that the book does not hold is passed over (MTBT 7.1, chapter 10, 6).
                const auto executed = static_cast<std::uint64_t>(m.fields.trade_quantity.get().value());
                for (const std::uint64_t named : { reference, static_cast<std::uint64_t>(m.fields.buy_order_id.get().value()) }) {
                    auto held = book_.find(named);
                    if (held == book_.end()) continue;
                    auto& resting = *feed_ns::new_order_message::parse(reinterpret_cast<std::byte*>(held->second.data()));
                    const auto open = static_cast<std::uint64_t>(resting.fields.quantity.get().value());
                    if (executed >= open) { book_.erase(held); continue; }
                    put(resting.fields.quantity, open - executed);
                }
                break;
            }
            case 'M': {
                const auto& m = *feed_ns::order_modification_message::parse(bytes);
                const std::uint64_t reference = static_cast<std::uint64_t>(m.fields.order_id.get().value());
                // A replaced order leaves the book, and its replacement rests in its stead: the order as it was
                // added, under the new reference, quantity and price.
                auto held = book_.find(reference);
                if (held == book_.end()) break;
                std::string replaced = std::move(held->second);
                book_.erase(held);
                auto& rests = *feed_ns::new_order_message::parse(reinterpret_cast<std::byte*>(replaced.data()));
                put(rests.fields.order_id, m.fields.order_id.get().value());
                put(rests.fields.quantity, m.fields.quantity.get().value());
                put(rests.fields.price, m.fields.price.get().value());
                book_[static_cast<std::uint64_t>(m.fields.order_id.get().value())] = std::move(replaced);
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
            // The book as it was last taken, taken again where that is 30 seconds ago or more.
            const auto now = sim::clock::paced();
            if (!pictured_ || now - taken_ >= std::chrono::seconds(30)) {
                picture_ = book_;
                as_of_ = seen_;
                taken_ = now;
                pictured_ = true;
            }
            // One buffer: 'Snapshot Header', then each order as the feed published it.
            frame_.assign(sizeof(replay_ns::snapshot_header), '\0');
            for (const auto& [reference, resting] : picture_) frame_.append(resting);
            auto* header = replay_ns::snapshot_header::parse(reinterpret_cast<std::byte*>(frame_.data()));
            put(header->trans_code, 10501);   // Order Book Snapshot
            put(header->size, frame_.size());   // the length, as 'Packet' reads it
            put(header->number_of_records, picture_.size());
            put(header->last_sequence_number, as_of_);
            put(header->stream_id, stream_);
            client->send(frame_.data(), frame_.size());
            end(*client);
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
    };

    // Waiting to ask.
    void wait(Client& client) {
        client.state = State::waiting;
    }

    // Is the request one this service serves? Its kind, the stream it names, and the run it asks for.
    bool judge([[maybe_unused]] Client& client, const char* bytes) const {
        if (bytes[0] != 'O') return false;   // not order_book_snapshot_recovery_request_message
        [[maybe_unused]] const auto& m = *replay_ns::order_book_snapshot_recovery_request_message::parse(reinterpret_cast<const std::byte*>(bytes));
        if (static_cast<std::int64_t>(m.fields.stream_id.get().value()) != static_cast<std::int64_t>(stream_)) return false;   // another stream
        return true;
    }

    // order_book_snapshot_recovery_response_message: whether the request is served, behind 'Stream Header'.
    void respond(Client& client, bool accepted) {
        replay_ns::order_book_snapshot_recovery_response_message response{};
        put(response.fields.request_status, accepted ? 'S' : 'E');
        frame_.assign(sizeof(replay_ns::stream_header) + sizeof response, '\0');
        auto* header = replay_ns::stream_header::parse(reinterpret_cast<std::byte*>(frame_.data()));
        put(header->message_length, frame_.size());   // the length, as 'Response Packet' reads it
        put(header->stream_id, stream_);
        put(header->sequence_number, 0);
        std::memcpy(frame_.data() + sizeof(*header), &response, sizeof response);
        client.send(frame_.data(), frame_.size());
    }

    // Served, the session is over; the client hangs up.
    void end(Client& client) { client.state = State::over; }

    // A field written as its type holds it.
    template <typename Field, typename Value>
    static void put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }

    std::uint64_t stream_ = 0;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::uint64_t seen_ = 0;
    std::string frame_;   // what is being sent, kept to be written again
    std::map<std::uint64_t, std::string> book_;   // each resting order, by its reference, as the feed published it
    std::map<std::uint64_t, std::string> picture_;   // the book as it was last taken
    std::uint64_t as_of_ = 0;   // the last message the picture includes
    bool pictured_ = false;
    std::chrono::steady_clock::time_point taken_{};
};

}
