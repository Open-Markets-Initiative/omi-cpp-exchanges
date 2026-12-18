#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include "external/snapshot-tbt/v7.1/structs/SnapshotHeader.hpp"
#include "external/snapshot-tbt/v7.1/structs/StreamHeader.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/OrderBookSnapshotRecoveryRequestMessage.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/OrderBookSnapshotRecoveryResponseMessage.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/NewOrderMessage.hpp"
#include "external/snapshot-tbt/v7.1/messages/application/NewSpreadOrderMessage.hpp"

namespace sim::replay::snapshot::mtbtsnapshot {

namespace replay_ns = ::nseindia::nsefo::snapshot::tbt::v7_1;

// The client side of Nse Mtbt Snapshot: it asks once, by order_book_snapshot_recovery_request_message, is answered by order_book_snapshot_recovery_response_message,
// and is then served the book as one buffer behind 'Snapshot Header'.
template <typename Send, typename Handler>
class Client {
public:
    Client(Send send, Handler& handler) : send_(std::move(send)), handler_(handler) {}

    // Asks for the book of a stream.
    void request(std::uint64_t stream) {
        replay_ns::order_book_snapshot_recovery_request_message asking{};
        put(asking.fields.stream_id, stream);
        state_ = State::asked;
        send_(reinterpret_cast<const char*>(&asking), sizeof asking);
    }

    // What the service sends, as it arrives: the response, then each frame once it is whole.
    void on_bytes(const char* data, std::size_t length) {
        pending_.append(data, length);
        for (;;) {
            const std::size_t left = pending_.size() - read_;
            const char* at = pending_.data() + read_;
            if (state_ == State::asked) {
                if (left < sizeof(replay_ns::stream_header)) break;
                const std::size_t whole = static_cast<std::size_t>(replay_ns::stream_header::parse(reinterpret_cast<const std::byte*>(at))->message_length.get().value());
                if (whole < sizeof(replay_ns::stream_header) + sizeof(replay_ns::order_book_snapshot_recovery_response_message)) {   // shorter than its own header: nothing after it on this connection can be found
                    pending_.clear();
                    read_ = 0;
                    return;
                }
                if (left < whole) break;
                const auto& answer = *replay_ns::order_book_snapshot_recovery_response_message::parse(reinterpret_cast<const std::byte*>(at + sizeof(replay_ns::stream_header)));
                const bool accepted = static_cast<char>(answer.fields.request_status.get().value()) == 'S';
                read_ += whole;
                state_ = accepted ? State::receiving : State::refused;
                handler_.answered(accepted);
                continue;
            }
            if (state_ != State::receiving) break;
            if (left < sizeof(replay_ns::snapshot_header)) break;
            const std::size_t whole = static_cast<std::size_t>(replay_ns::snapshot_header::parse(reinterpret_cast<const std::byte*>(at))->size.get().value());
            if (whole < sizeof(replay_ns::snapshot_header)) {   // shorter than its own header: nothing after it on this connection can be found
                pending_.clear();
                read_ = 0;
                return;
            }
            if (left < whole) break;
            const auto* header = replay_ns::snapshot_header::parse(reinterpret_cast<const std::byte*>(at));
            handler_.snapshot(static_cast<std::uint64_t>(header->last_sequence_number.get().value()), static_cast<std::uint64_t>(header->number_of_records.get().value()));
            // Each order, as long as its kind says.
            for (std::size_t record = sizeof(replay_ns::snapshot_header); record < whole; ) {
                std::size_t size = 0;
                switch (at[record + 0]) {
                    case 'N': size = sizeof(replay_ns::new_order_message); break;
                    case 'G': size = sizeof(replay_ns::new_spread_order_message); break;
                    default: break;
                }
                if (size == 0 || record + size > whole) break;   // a record it cannot read: the rest of the buffer with it
                handler_.message(std::string_view(at + record, size));
                record += size;
            }
            state_ = State::served;
            read_ += whole;
        }
        // What has been read is given back now and then rather than each time.
        if (read_ > (std::size_t{ 1 } << 16) && read_ * 2 > pending_.size()) { pending_.erase(0, read_); read_ = 0; }
    }

private:
    enum class State { idle, asked, receiving, refused, served };

    // A field written as its type holds it.
    template <typename Field, typename Value>
    static void put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }

    Send send_;
    Handler& handler_;
    State state_ = State::idle;
    std::string pending_;
    std::size_t read_ = 0;
};

}
