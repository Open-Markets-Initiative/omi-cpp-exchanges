#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include "external/deepplus-snap/v1.06/structs/MessageHeader.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotRequestMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotStartMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/ErrorResponseMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotDataMessage.hpp"
#include "external/deepplus-snap/v1.06/messages/application/SnapshotEndMessage.hpp"

namespace sim::replay::deepplussnap::snap {

namespace replay_ns = ::iex::iexequities::deepplus::snap::v1_06;

// The client side of Iex Snap: it asks once, by snapshot_request_message, and is answered by error_response_message alone, or by the
// snapshot: snapshot_start_message, each message wrapped in snapshot_data_message, then snapshot_end_message.
template <typename Send, typename Handler>
class Client {
public:
    Client(Send send, Handler& handler) : send_(std::move(send)), handler_(handler) {}

    // Asks for the snapshot of a stream that reflects at least the message numbered `minimum`; 0 asks for the latest.
    void request(std::uint64_t stream, [[maybe_unused]] std::uint64_t minimum = 0) {
        replay_ns::snapshot_request_message asking{};
        put(asking.fields.session_id, stream);
        put(asking.fields.minimum_sequence_number, minimum);
        state_ = State::asked;
        send_(reinterpret_cast<const char*>(&asking), sizeof asking);
    }

    // What the service sends, as it arrives: each frame once it is whole.
    void on_bytes(const char* data, std::size_t length) {
        pending_.append(data, length);
        for (;;) {
            if (state_ != State::asked && state_ != State::receiving) break;
            const std::size_t left = pending_.size() - read_;
            const char* at = pending_.data() + read_;
            if (left < sizeof(replay_ns::message_header)) break;
            const std::size_t whole = static_cast<std::size_t>(replay_ns::message_header::parse(reinterpret_cast<const std::byte*>(at))->message_length.get().value()) + 2;
            if (whole < sizeof(replay_ns::message_header)) {   // shorter than its own header: nothing after it on this connection can be found
                pending_.clear();
                read_ = 0;
                return;
            }
            if (left < whole) break;
            const std::string_view frame(at, whole);
            switch (at[2]) {
            case 'e':
                state_ = State::refused;
                handler_.refused(static_cast<long long>(replay_ns::error_response_message::parse(reinterpret_cast<const std::byte*>(at))->fields.reject_reason_code.get().value()), frame);
                break;
            case 's':
                state_ = State::receiving;
                handler_.started(static_cast<std::uint64_t>(replay_ns::snapshot_start_message::parse(reinterpret_cast<const std::byte*>(at))->fields.snapshot_length.get().value()), frame);
                break;
            case 'd':
                handler_.message(frame);
                break;
            case 'x':
                state_ = State::served;
                handler_.ended(static_cast<std::uint64_t>(replay_ns::snapshot_end_message::parse(reinterpret_cast<const std::byte*>(at))->fields.snapshot_sequence_number.get().value()), frame);
                break;
            default: break;   // a frame it does not read
            }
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
