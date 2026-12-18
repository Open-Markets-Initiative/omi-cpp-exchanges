#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include "external/iextpgapfill-tcp/v1.26/structs/GapFillRequestMessage.hpp"
#include "external/iextpgapfill-tcp/v1.26/structs/RequestRangeBlock.hpp"
#include "external/iextpgapfill-tcp/v1.26/structs/IextpHeader.hpp"

namespace sim::replay::deepplusgapfill::gapfill {

namespace replay_ns = ::iex::iexequities::iextpgapfill::tcp::v1_26;

// The client side of Iex Gap Fill: it asks by gap_fill_request_message, naming the runs of the DeepPlus feed's messages it missed,
// and is sent them in the feed's own packets, each a iextp_header then its messages; nothing else answers it.
template <typename Send, typename Handler>
class Client {
public:
    Client(Send send, Handler& handler) : send_(std::move(send)), handler_(handler) {}

    // Asks for runs of a stream's messages, each its first and last sequence numbers, both included.
    void request(std::uint64_t stream, const std::vector<std::pair<std::uint64_t, std::uint64_t>>& runs) {
        std::string asking(sizeof(replay_ns::gap_fill_request_message) + runs.size() * sizeof(replay_ns::request_range_block), '\0');
        auto& m = *replay_ns::gap_fill_request_message::parse(reinterpret_cast<std::byte*>(asking.data()));
        put(m.session_id, stream);
        put(m.version, 1);   // as the DeepPlus feed's header holds it
        put(m.message_protocol_id, 32773);   // as the DeepPlus feed's header holds it
        put(m.channel_id, 1);   // as the DeepPlus feed's header holds it
        put(m.request_type, 1);   // runs named by sequence number
        put(m.request_range_count, runs.size());
        for (std::size_t at = 0; at < runs.size(); ++at) {
            auto& block = *replay_ns::request_range_block::parse(reinterpret_cast<std::byte*>(asking.data() + sizeof(replay_ns::gap_fill_request_message) + at * sizeof(replay_ns::request_range_block)));
            put(block.first_message_sequence_number, runs[at].first);
            put(block.last_message_sequence_number, runs[at].second);
        }
        state_ = State::asked;
        send_(asking.data(), asking.size());
    }

    // What the service sends, as it arrives: each packet once it is whole.
    void on_bytes(const char* data, std::size_t length) {
        pending_.append(data, length);
        for (;;) {
            if (state_ != State::asked) break;
            const std::size_t left = pending_.size() - read_;
            const char* at = pending_.data() + read_;
            if (left < sizeof(replay_ns::iextp_header)) break;
            const auto* header = replay_ns::iextp_header::parse(reinterpret_cast<const std::byte*>(at));
            const std::size_t whole = sizeof(replay_ns::iextp_header) + static_cast<std::size_t>(header->payload_length.get().value());
            if (left < whole) break;
            handler_.packet(static_cast<std::uint64_t>(header->first_message_sequence_number.get().value()), static_cast<std::uint64_t>(header->message_count.get().value()), static_cast<std::uint64_t>(header->stream_offset.get().value()), std::string_view(at, whole));
            read_ += whole;
        }
        // What has been read is given back now and then rather than each time.
        if (read_ > (std::size_t{ 1 } << 16) && read_ * 2 > pending_.size()) { pending_.erase(0, read_); read_ = 0; }
    }

private:
    enum class State { idle, asked };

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
