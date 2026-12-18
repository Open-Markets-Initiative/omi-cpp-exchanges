#pragma once

#include <cstddef>
#include "../types/Version.hpp"
#include "../types/RequestType.hpp"
#include "../types/MessageProtocolId.hpp"
#include "../types/ChannelId.hpp"
#include "../types/SessionId.hpp"
#include "../types/RequestRangeCount.hpp"

namespace iex::iexequities::iextpgapfill::tcp::v1_26 {

namespace tcp_iextpgapfill = ::iex::iexequities::iextpgapfill::tcp::v1_26;

#pragma pack(push, 1)

struct gap_fill_request_message {

    tcp_iextpgapfill::version version;
    tcp_iextpgapfill::request_type request_type;
    tcp_iextpgapfill::message_protocol_id message_protocol_id;
    tcp_iextpgapfill::channel_id channel_id;
    tcp_iextpgapfill::session_id session_id;
    tcp_iextpgapfill::request_range_count request_range_count;

    // parse method
    static gap_fill_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<gap_fill_request_message*>(buffer);
    }

    // parse method const
    static const gap_fill_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const gap_fill_request_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(gap_fill_request_message, version) == 0, "unexpected offset of gap_fill_request_message::version");
static_assert(offsetof(gap_fill_request_message, request_type) == 1, "unexpected offset of gap_fill_request_message::request_type");
static_assert(offsetof(gap_fill_request_message, message_protocol_id) == 2, "unexpected offset of gap_fill_request_message::message_protocol_id");
static_assert(offsetof(gap_fill_request_message, channel_id) == 4, "unexpected offset of gap_fill_request_message::channel_id");
static_assert(offsetof(gap_fill_request_message, session_id) == 8, "unexpected offset of gap_fill_request_message::session_id");
static_assert(offsetof(gap_fill_request_message, request_range_count) == 12, "unexpected offset of gap_fill_request_message::request_range_count");
static_assert(sizeof(gap_fill_request_message) == 16, "unexpected sizeof gap_fill_request_message");

#pragma pack(pop)
}
