#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/OrderEntryBody.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Order Cancellation Confirmation Message
struct order_cancellation_confirmation_order_entry_body {

    struct fields_type {
        nnfdirect_orderentry::order_entry_body order_entry_body;
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::order_cancellation_confirmation_message, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static order_cancellation_confirmation_order_entry_body* parse(std::byte* buffer) {
        return reinterpret_cast<order_cancellation_confirmation_order_entry_body*>(buffer);
    }

    // parse method const
    static const order_cancellation_confirmation_order_entry_body* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_cancellation_confirmation_order_entry_body*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_cancellation_confirmation_order_entry_body::fields_type, order_entry_body) == 0, "unexpected offset of order_cancellation_confirmation_order_entry_body::fields_type::order_entry_body");
static_assert(sizeof(order_cancellation_confirmation_order_entry_body::fields_type) == 276, "unexpected sizeof order_cancellation_confirmation_order_entry_body::fields_type");
static_assert(sizeof(order_cancellation_confirmation_order_entry_body) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 276, "unexpected sizeof order_cancellation_confirmation_order_entry_body");

#pragma pack(pop)
}
