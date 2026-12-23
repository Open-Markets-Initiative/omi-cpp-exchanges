#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Time.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/TradingStatus.hpp"
#include "../../types/MessageLength.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

#pragma pack(push, 1)

// Trading Status Message
struct trading_status_message {

    struct fields_type {
        sbe_marketdata::time time;
        sbe_marketdata::instrument_id instrument_id;
        sbe_marketdata::trading_status trading_status;
    };

    // Transport framing: message size precedes the SBE header on the wire
    sbe_marketdata::message_length message_length;
    sbe_marketdata::message_header header = {block_length(sizeof(fields_type)), template_id::enum_type::trading_status_message, schema_id(10000), version(0)};

    fields_type fields;

    // parse method
    static trading_status_message* parse(std::byte* buffer) {
        return reinterpret_cast<trading_status_message*>(buffer);
    }

    // parse method const
    static const trading_status_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trading_status_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(trading_status_message::fields_type, time) == 0, "unexpected offset of trading_status_message::fields_type::time");
static_assert(offsetof(trading_status_message::fields_type, instrument_id) == 8, "unexpected offset of trading_status_message::fields_type::instrument_id");
static_assert(offsetof(trading_status_message::fields_type, trading_status) == 12, "unexpected offset of trading_status_message::fields_type::trading_status");
static_assert(sizeof(trading_status_message::fields_type) == 13, "unexpected sizeof trading_status_message::fields_type");
static_assert(sizeof(trading_status_message) == sizeof(sbe_marketdata::message_length) + sizeof(sbe_marketdata::message_header) + 13, "unexpected sizeof trading_status_message");

#pragma pack(pop)
}
