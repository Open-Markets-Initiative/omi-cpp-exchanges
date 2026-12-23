#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include "external/recovery-tbt/v7.1/structs/StreamHeader.hpp"
#include "external/recovery-tbt/v7.1/messages/application/TickDataRecoveryRequestMessage.hpp"
#include "external/recovery-tbt/v7.1/messages/application/TickDataRecoveryResponseMessage.hpp"

namespace sim::replay::recovery::mtbtrecovery {

namespace replay_ns = ::nseindia::nsefo::recovery::tbt::v7_1;

// The client side of Nse Mtbt Recovery: it asks once, by tick_data_recovery_request_message, is answered by tick_data_recovery_response_message,
// and is then served each message of the run behind 'Stream Header'.
template <typename Send, typename Handler>
class Client {
public:
    Client(Send send, Handler& handler) : send_(std::move(send)), handler_(handler) {}

    // Asks for the run of a stream from one sequence number to another, both included.
    void request(std::uint64_t stream, std::uint64_t from, std::uint64_t to) {
        replay_ns::tick_data_recovery_request_message asking{};
        put(asking.fields.stream_id, stream);
        put(asking.fields.start_sequence_number, from);
        put(asking.fields.end_sequence_number, to);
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
                if (whole < sizeof(replay_ns::stream_header) + sizeof(replay_ns::tick_data_recovery_response_message)) {   // shorter than its own header: nothing after it on this connection can be found
                    pending_.clear();
                    read_ = 0;
                    return;
                }
                if (left < whole) break;
                const auto& answer = *replay_ns::tick_data_recovery_response_message::parse(reinterpret_cast<const std::byte*>(at + sizeof(replay_ns::stream_header)));
                const bool accepted = static_cast<char>(answer.fields.request_status.get().value()) == 'S';
                read_ += whole;
                state_ = accepted ? State::receiving : State::refused;
                handler_.answered(accepted);
                continue;
            }
            if (state_ != State::receiving) break;
            if (left < sizeof(replay_ns::stream_header)) break;
            const std::size_t whole = static_cast<std::size_t>(replay_ns::stream_header::parse(reinterpret_cast<const std::byte*>(at))->message_length.get().value());
            if (whole < sizeof(replay_ns::stream_header)) {   // shorter than its own header: nothing after it on this connection can be found
                pending_.clear();
                read_ = 0;
                return;
            }
            if (left < whole) break;
            const auto* header = replay_ns::stream_header::parse(reinterpret_cast<const std::byte*>(at));
            handler_.message(static_cast<std::uint64_t>(header->sequence_number.get().value()), std::string_view(at, whole));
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
