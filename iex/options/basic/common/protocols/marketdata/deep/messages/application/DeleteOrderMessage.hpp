#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Time.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/MessageLength.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

#pragma pack(push, 1)

// Delete Order Message
struct delete_order_message {

    struct fields_type {
        sbe_marketdata::time time;
        sbe_marketdata::instrument_id instrument_id;
        sbe_marketdata::order_id order_id;
    };

    // Transport framing: message size precedes the SBE header on the wire
    sbe_marketdata::message_length message_length;
    sbe_marketdata::message_header header = {block_length(sizeof(fields_type)), template_id::enum_type::delete_order_message, schema_id(10000), version(0)};

    fields_type fields;

    // parse method
    static delete_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<delete_order_message*>(buffer);
    }

    // parse method const
    static const delete_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const delete_order_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(delete_order_message::fields_type, time) == 0, "unexpected offset of delete_order_message::fields_type::time");
static_assert(offsetof(delete_order_message::fields_type, instrument_id) == 8, "unexpected offset of delete_order_message::fields_type::instrument_id");
static_assert(offsetof(delete_order_message::fields_type, order_id) == 12, "unexpected offset of delete_order_message::fields_type::order_id");
static_assert(sizeof(delete_order_message::fields_type) == 20, "unexpected sizeof delete_order_message::fields_type");
static_assert(sizeof(delete_order_message) == sizeof(sbe_marketdata::message_length) + sizeof(sbe_marketdata::message_header) + 20, "unexpected sizeof delete_order_message");

#pragma pack(pop)
}
