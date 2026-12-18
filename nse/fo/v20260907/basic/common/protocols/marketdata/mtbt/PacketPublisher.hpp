#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <charconv>
#include <string_view>
#include <type_traits>
#include <chrono>
#include "../../../run/Clock.hpp"
#include "protocols/marketdata/mtbt/structs/StreamHeader.hpp"
#include "protocols/marketdata/mtbt/messages/application/HeartbeatMessage.hpp"

namespace sim::mtbt {

namespace protocol = ::nseindia::nsefo::mtbt::tbt::v7_1;

// Mtbt packets: NseIndia.NseFo.Mtbt.Tbt.v7.1 'Packet', a 'Stream Header' then the messages it counts.
// Messages arrive already encoded, each with the length its model frames it with; the header
// is filled as the packet is flushed. `Publish` is a callable(const char*, std::size_t).
template <typename Publish>
class PacketPublisher {
public:
    PacketPublisher(std::string_view session, Publish publish)
        : session_(session), publish_(publish) {
        // a protocol that numbers its stream rather than naming it reads the number here
        std::from_chars(session_.data(), session_.data() + session_.size(), stream_);
        reset();
    }

    std::uint64_t next_seq() const { return seq_; }

    // Publish one encoded message, which is the whole packet.
    void publish_message(const char* message, std::size_t length) {
        if (size_ + length > kMtu) flush();
        std::memcpy(buffer_ + size_, message, length);
        size_ += length;
        ++count_;
        ++seq_;
        flush();
    }

    // Fill the header and hand the packet to the publisher.
    void flush() {
        if (count_ == 0) return;
        auto* header = protocol::stream_header::parse(reinterpret_cast<std::byte*>(buffer_));
        header->message_length.set(static_cast<std::uint16_t>(size_ - sizeof(*header) + 8));
        header->stream_id.set(static_cast<decltype(header->stream_id)::result_type::value_type>(stream_));
        header->sequence_number.set(seq_ - count_);
        publish_(buffer_, size_);
        sent_ = sim::clock::paced();
        reset();
    }

    // Nothing published for 3 seconds: the protocol's own heartbeat goes out, saying the stream is alive.
    void idle() {
        if (sim::clock::paced() - sent_ < std::chrono::seconds(3)) return;
        heartbeat();
    }

    // The heartbeat: numbered 0 itself, so it takes no number of the stream's, and stating the last number sent, 0 before any.
    void heartbeat() {
        flush();
        protocol::heartbeat_message message{};
        message.fields.last_sequence_no.set(static_cast<std::remove_cvref_t<decltype(message.fields.last_sequence_no.get().value())>>(seq_ - 1));
        std::memcpy(buffer_ + size_, &message, sizeof message);
        size_ += sizeof message;
        auto* header = protocol::stream_header::parse(reinterpret_cast<std::byte*>(buffer_));
        header->message_length.set(static_cast<std::uint16_t>(size_ - sizeof(*header) + 8));
        header->stream_id.set(static_cast<decltype(header->stream_id)::result_type::value_type>(stream_));
        header->sequence_number.set(0);
        publish_(buffer_, size_);
        sent_ = sim::clock::paced();
        reset();
    }

private:
    void reset() {
        std::memset(buffer_, 0, sizeof(protocol::stream_header));
        size_ = sizeof(protocol::stream_header);
        count_ = 0;
    }

    static constexpr std::size_t kMtu = 1400;
    std::string_view session_;
    std::uint64_t stream_ = 0;
    Publish publish_;
    std::uint64_t seq_ = 1;
    char buffer_[1500];
    std::size_t size_ = sizeof(protocol::stream_header);
    std::uint16_t count_ = 0;
    std::chrono::steady_clock::time_point sent_ = sim::clock::paced();   // when a packet last went out, on the venue's paced clock
};

}
