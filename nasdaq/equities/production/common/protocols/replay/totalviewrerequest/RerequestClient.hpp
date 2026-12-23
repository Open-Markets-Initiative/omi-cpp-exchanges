#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include "external/mold64rerequest-udp/v1.0/structs/RequestMessage.hpp"
#include "external/mold64rerequest-udp/v1.0/structs/PacketHeader.hpp"

namespace sim::replay::totalviewrerequest::rerequest {

namespace replay_ns = ::nasdaq::common::mold64rerequest::udp::v1_0;

// The client side of MoldUdp64 Re-request: it asks by request_message, naming the run of the TotalView feed's messages it missed,
// and is sent them in the feed's own packets, each a packet_header then its messages; nothing else answers it.
template <typename Send, typename Handler>
class Client {
public:
    Client(Send send, Handler& handler) : send_(std::move(send)), handler_(handler) {}

    // Asks for one run of a stream's messages: from its first sequence number, so many of them. The stream is the session's name.
    template <typename Stream>
    void request(Stream stream, std::uint64_t from, std::uint64_t many) {
        std::string asking(sizeof(replay_ns::request_message), '\0');
        auto& m = *replay_ns::request_message::parse(reinterpret_cast<std::byte*>(asking.data()));
        put(m.session, stream);
        put(m.sequence_number, from);
        put(m.requested_message_count, many);
        state_ = State::asked;
        send_(asking.data(), asking.size());
    }

    // What the service sends: each datagram one packet, whole, as long as the datagram is.
    void on_bytes(const char* data, std::size_t length) {
        if (state_ != State::asked || length < sizeof(replay_ns::packet_header)) return;
        const auto* header = replay_ns::packet_header::parse(reinterpret_cast<const std::byte*>(data));
        handler_.packet(static_cast<std::uint64_t>(header->sequence_number.get().value()), static_cast<std::uint64_t>(header->message_count.get().value()), std::uint64_t{ 0 }, std::string_view(data, length));
    }

private:
    enum class State { idle, asked };

    // A field written as its type holds it.
    template <typename Field, typename Value>
    static void put(Field& field, Value value) { field.set(static_cast<std::remove_cvref_t<decltype(field.get().value())>>(value)); }

    Send send_;
    Handler& handler_;
    State state_ = State::idle;
};

}
