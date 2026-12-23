#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Time.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/TradeId.hpp"
#include "../../types/Price.hpp"
#include "../../types/ExecutedContracts.hpp"
#include "../../types/RemainingContracts.hpp"
#include "../../types/TradeCondition.hpp"
#include "../../types/MessageLength.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

#pragma pack(push, 1)

// Order Execution Message
struct order_execution_message {

    struct fields_type {
        sbe_marketdata::time time;
        sbe_marketdata::instrument_id instrument_id;
        sbe_marketdata::order_id order_id;
        sbe_marketdata::trade_id trade_id;
        sbe_marketdata::price price;
        sbe_marketdata::executed_contracts executed_contracts;
        sbe_marketdata::remaining_contracts remaining_contracts;
        sbe_marketdata::trade_condition trade_condition;
    };

    // Transport framing: message size precedes the SBE header on the wire
    sbe_marketdata::message_length message_length;
    sbe_marketdata::message_header header = {block_length(sizeof(fields_type)), template_id::enum_type::order_execution_message, schema_id(10000), version(0)};

    fields_type fields;

    // parse method
    static order_execution_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_execution_message*>(buffer);
    }

    // parse method const
    static const order_execution_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_execution_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_execution_message::fields_type, time) == 0, "unexpected offset of order_execution_message::fields_type::time");
static_assert(offsetof(order_execution_message::fields_type, instrument_id) == 8, "unexpected offset of order_execution_message::fields_type::instrument_id");
static_assert(offsetof(order_execution_message::fields_type, order_id) == 12, "unexpected offset of order_execution_message::fields_type::order_id");
static_assert(offsetof(order_execution_message::fields_type, trade_id) == 20, "unexpected offset of order_execution_message::fields_type::trade_id");
static_assert(offsetof(order_execution_message::fields_type, price) == 28, "unexpected offset of order_execution_message::fields_type::price");
static_assert(offsetof(order_execution_message::fields_type, executed_contracts) == 36, "unexpected offset of order_execution_message::fields_type::executed_contracts");
static_assert(offsetof(order_execution_message::fields_type, remaining_contracts) == 40, "unexpected offset of order_execution_message::fields_type::remaining_contracts");
static_assert(offsetof(order_execution_message::fields_type, trade_condition) == 44, "unexpected offset of order_execution_message::fields_type::trade_condition");
static_assert(sizeof(order_execution_message::fields_type) == 45, "unexpected sizeof order_execution_message::fields_type");
static_assert(sizeof(order_execution_message) == sizeof(sbe_marketdata::message_length) + sizeof(sbe_marketdata::message_header) + 45, "unexpected sizeof order_execution_message");

#pragma pack(pop)
}
