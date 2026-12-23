#pragma once

#include <cstddef>
#include "../types/PacketBlockLength.hpp"
#include "../types/PacketTemplateId.hpp"
#include "../types/PacketSchemaId.hpp"
#include "../types/PacketVersion.hpp"
#include "../types/ChannelId.hpp"
#include "../types/SequenceNumber.hpp"
#include "../types/SequenceTime.hpp"
#include "../types/MessagesBlockLength.hpp"
#include "../types/MessageCount.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

#pragma pack(push, 1)

struct packet_header {

    sbe_marketdata::packet_block_length packet_block_length;
    sbe_marketdata::packet_template_id packet_template_id;
    sbe_marketdata::packet_schema_id packet_schema_id;
    sbe_marketdata::packet_version packet_version;
    sbe_marketdata::channel_id channel_id;
    sbe_marketdata::sequence_number sequence_number;
    sbe_marketdata::sequence_time sequence_time;
    sbe_marketdata::messages_block_length messages_block_length;
    sbe_marketdata::message_count message_count;

    // parse method
    static packet_header* parse(std::byte* buffer) {
        return reinterpret_cast<packet_header*>(buffer);
    }

    // parse method const
    static const packet_header* parse(const std::byte* buffer) {
        return reinterpret_cast<const packet_header*>(buffer);
    }
};

// layout verification
static_assert(offsetof(packet_header, packet_block_length) == 0, "unexpected offset of packet_header::packet_block_length");
static_assert(offsetof(packet_header, packet_template_id) == 2, "unexpected offset of packet_header::packet_template_id");
static_assert(offsetof(packet_header, packet_schema_id) == 4, "unexpected offset of packet_header::packet_schema_id");
static_assert(offsetof(packet_header, packet_version) == 6, "unexpected offset of packet_header::packet_version");
static_assert(offsetof(packet_header, channel_id) == 8, "unexpected offset of packet_header::channel_id");
static_assert(offsetof(packet_header, sequence_number) == 12, "unexpected offset of packet_header::sequence_number");
static_assert(offsetof(packet_header, sequence_time) == 20, "unexpected offset of packet_header::sequence_time");
static_assert(offsetof(packet_header, messages_block_length) == 28, "unexpected offset of packet_header::messages_block_length");
static_assert(offsetof(packet_header, message_count) == 29, "unexpected offset of packet_header::message_count");
static_assert(sizeof(packet_header) == 30, "unexpected sizeof packet_header");

#pragma pack(pop)
}
