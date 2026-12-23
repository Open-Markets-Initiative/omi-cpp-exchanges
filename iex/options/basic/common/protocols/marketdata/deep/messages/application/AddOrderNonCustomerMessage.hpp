#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Time.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/Side.hpp"
#include "../../types/Price.hpp"
#include "../../types/Contracts.hpp"
#include "../../types/MessageLength.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

#pragma pack(push, 1)

// Add Order Non Customer Message
struct add_order_non_customer_message {

    struct fields_type {
        sbe_marketdata::time time;
        sbe_marketdata::instrument_id instrument_id;
        sbe_marketdata::order_id order_id;
        sbe_marketdata::side side;
        sbe_marketdata::price price;
        sbe_marketdata::contracts contracts;
    };

    // Transport framing: message size precedes the SBE header on the wire
    sbe_marketdata::message_length message_length;
    sbe_marketdata::message_header header = {block_length(sizeof(fields_type)), template_id::enum_type::add_order_non_customer_message, schema_id(10000), version(0)};

    fields_type fields;

    // parse method
    static add_order_non_customer_message* parse(std::byte* buffer) {
        return reinterpret_cast<add_order_non_customer_message*>(buffer);
    }

    // parse method const
    static const add_order_non_customer_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const add_order_non_customer_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(add_order_non_customer_message::fields_type, time) == 0, "unexpected offset of add_order_non_customer_message::fields_type::time");
static_assert(offsetof(add_order_non_customer_message::fields_type, instrument_id) == 8, "unexpected offset of add_order_non_customer_message::fields_type::instrument_id");
static_assert(offsetof(add_order_non_customer_message::fields_type, order_id) == 12, "unexpected offset of add_order_non_customer_message::fields_type::order_id");
static_assert(offsetof(add_order_non_customer_message::fields_type, side) == 20, "unexpected offset of add_order_non_customer_message::fields_type::side");
static_assert(offsetof(add_order_non_customer_message::fields_type, price) == 21, "unexpected offset of add_order_non_customer_message::fields_type::price");
static_assert(offsetof(add_order_non_customer_message::fields_type, contracts) == 29, "unexpected offset of add_order_non_customer_message::fields_type::contracts");
static_assert(sizeof(add_order_non_customer_message::fields_type) == 33, "unexpected sizeof add_order_non_customer_message::fields_type");
static_assert(sizeof(add_order_non_customer_message) == sizeof(sbe_marketdata::message_length) + sizeof(sbe_marketdata::message_header) + 33, "unexpected sizeof add_order_non_customer_message");

#pragma pack(pop)
}
