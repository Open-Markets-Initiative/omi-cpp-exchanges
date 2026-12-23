#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Time.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/OsiSymbol.hpp"
#include "../../types/TradingRing.hpp"
#include "../../types/ClosingOnlySeries.hpp"
#include "../../types/UnderlyingId.hpp"
#include "../../types/MaturityDate.hpp"
#include "../../types/OptionType.hpp"
#include "../../types/StrikePrice.hpp"
#include "../../types/OrpEnablement.hpp"
#include "../../types/MessageLength.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

#pragma pack(push, 1)

// Symbol Mapping Message
struct symbol_mapping_message {

    struct fields_type {
        sbe_marketdata::time time;
        sbe_marketdata::instrument_id instrument_id;
        sbe_marketdata::osi_symbol osi_symbol;
        sbe_marketdata::trading_ring trading_ring;
        sbe_marketdata::closing_only_series closing_only_series;
        sbe_marketdata::underlying_id underlying_id;
        sbe_marketdata::maturity_date maturity_date;
        sbe_marketdata::option_type option_type;
        sbe_marketdata::strike_price strike_price;
        sbe_marketdata::orp_enablement orp_enablement;
    };

    // Transport framing: message size precedes the SBE header on the wire
    sbe_marketdata::message_length message_length;
    sbe_marketdata::message_header header = {block_length(sizeof(fields_type)), template_id::enum_type::symbol_mapping_message, schema_id(10000), version(0)};

    fields_type fields;

    // parse method
    static symbol_mapping_message* parse(std::byte* buffer) {
        return reinterpret_cast<symbol_mapping_message*>(buffer);
    }

    // parse method const
    static const symbol_mapping_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const symbol_mapping_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(symbol_mapping_message::fields_type, time) == 0, "unexpected offset of symbol_mapping_message::fields_type::time");
static_assert(offsetof(symbol_mapping_message::fields_type, instrument_id) == 8, "unexpected offset of symbol_mapping_message::fields_type::instrument_id");
static_assert(offsetof(symbol_mapping_message::fields_type, osi_symbol) == 12, "unexpected offset of symbol_mapping_message::fields_type::osi_symbol");
static_assert(offsetof(symbol_mapping_message::fields_type, trading_ring) == 44, "unexpected offset of symbol_mapping_message::fields_type::trading_ring");
static_assert(offsetof(symbol_mapping_message::fields_type, closing_only_series) == 45, "unexpected offset of symbol_mapping_message::fields_type::closing_only_series");
static_assert(offsetof(symbol_mapping_message::fields_type, underlying_id) == 46, "unexpected offset of symbol_mapping_message::fields_type::underlying_id");
static_assert(offsetof(symbol_mapping_message::fields_type, maturity_date) == 50, "unexpected offset of symbol_mapping_message::fields_type::maturity_date");
static_assert(offsetof(symbol_mapping_message::fields_type, option_type) == 58, "unexpected offset of symbol_mapping_message::fields_type::option_type");
static_assert(offsetof(symbol_mapping_message::fields_type, strike_price) == 59, "unexpected offset of symbol_mapping_message::fields_type::strike_price");
static_assert(offsetof(symbol_mapping_message::fields_type, orp_enablement) == 67, "unexpected offset of symbol_mapping_message::fields_type::orp_enablement");
static_assert(sizeof(symbol_mapping_message::fields_type) == 68, "unexpected sizeof symbol_mapping_message::fields_type");
static_assert(sizeof(symbol_mapping_message) == sizeof(sbe_marketdata::message_length) + sizeof(sbe_marketdata::message_header) + 68, "unexpected sizeof symbol_mapping_message");

#pragma pack(pop)
}
