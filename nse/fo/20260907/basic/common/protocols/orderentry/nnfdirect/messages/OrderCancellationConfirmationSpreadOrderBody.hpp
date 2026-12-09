#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/SpreadOrderBody.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Order Cancellation Confirmation Message
struct order_cancellation_confirmation_spread_order_body {

    struct fields_type {
        nnfdirect_orderentry::spread_order_body spread_order_body;
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::order_cancellation_confirmation_message, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static order_cancellation_confirmation_spread_order_body* parse(std::byte* buffer) {
        return reinterpret_cast<order_cancellation_confirmation_spread_order_body*>(buffer);
    }

    // parse method const
    static const order_cancellation_confirmation_spread_order_body* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_cancellation_confirmation_spread_order_body*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_cancellation_confirmation_spread_order_body::fields_type, spread_order_body) == 0, "unexpected offset of order_cancellation_confirmation_spread_order_body::fields_type::spread_order_body");
static_assert(sizeof(order_cancellation_confirmation_spread_order_body::fields_type) == 440, "unexpected sizeof order_cancellation_confirmation_spread_order_body::fields_type");
static_assert(sizeof(order_cancellation_confirmation_spread_order_body) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 440, "unexpected sizeof order_cancellation_confirmation_spread_order_body");

#pragma pack(pop)
}
