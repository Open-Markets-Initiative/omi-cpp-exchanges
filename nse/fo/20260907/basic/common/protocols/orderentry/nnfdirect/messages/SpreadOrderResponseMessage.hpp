#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/SpreadOrderBody.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Spread Order Response Message
struct spread_order_response_message {

    struct fields_type {
        nnfdirect_orderentry::spread_order_body spread_order_body;
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::spread_order_response_message_2124, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static spread_order_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<spread_order_response_message*>(buffer);
    }

    // parse method const
    static const spread_order_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const spread_order_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(spread_order_response_message::fields_type, spread_order_body) == 0, "unexpected offset of spread_order_response_message::fields_type::spread_order_body");
static_assert(sizeof(spread_order_response_message::fields_type) == 440, "unexpected sizeof spread_order_response_message::fields_type");
static_assert(sizeof(spread_order_response_message) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 440, "unexpected sizeof spread_order_response_message");

#pragma pack(pop)
}
