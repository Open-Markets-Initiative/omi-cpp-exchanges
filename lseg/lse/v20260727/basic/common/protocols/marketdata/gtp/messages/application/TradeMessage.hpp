#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/TransactionTime.hpp"
#include "../../types/SourceVenue.hpp"
#include "../../types/ExecutedSize.hpp"
#include "../../types/Instrument.hpp"
#include "../../types/Price.hpp"
#include "../../types/VenueOfExecution.hpp"
#include "../../types/Reserved7.hpp"
#include "../../types/TradeId.hpp"
#include "../../types/TradeType.hpp"
#include "../../types/AuctionType.hpp"
#include "../../types/TradeFlags.hpp"
#include "../../types/HiddenExecutionIndicator.hpp"
#include "../../types/TradeQualifier.hpp"

namespace lseg::lse::level2incremental::gtp::v27_3 {

namespace gtp_level2incremental = ::lseg::lse::level2incremental::gtp::v27_3;

#pragma pack(push, 1)

// Trade Message
struct trade_message {

    struct fields_type {
        gtp_level2incremental::timestamp timestamp;
        gtp_level2incremental::transaction_time transaction_time;
        gtp_level2incremental::source_venue source_venue;
        gtp_level2incremental::executed_size executed_size;
        gtp_level2incremental::instrument instrument;
        gtp_level2incremental::price price;
        gtp_level2incremental::venue_of_execution venue_of_execution;
        gtp_level2incremental::reserved_7 reserved_7;
        gtp_level2incremental::trade_id trade_id;
        gtp_level2incremental::trade_type trade_type;
        gtp_level2incremental::auction_type auction_type;
        gtp_level2incremental::trade_flags trade_flags;
        gtp_level2incremental::hidden_execution_indicator hidden_execution_indicator;
        gtp_level2incremental::trade_qualifier trade_qualifier;
    };

    gtp_level2incremental::message_header header = {std::uint16_t(sizeof(gtp_level2incremental::message_header) + sizeof(fields_type)), message_type::enum_type::trade_message};

    fields_type fields;

    // parse method
    static trade_message* parse(std::byte* buffer) {
        return reinterpret_cast<trade_message*>(buffer);
    }

    // parse method const
    static const trade_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trade_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(trade_message::fields_type, timestamp) == 0, "unexpected offset of trade_message::fields_type::timestamp");
static_assert(offsetof(trade_message::fields_type, transaction_time) == 8, "unexpected offset of trade_message::fields_type::transaction_time");
static_assert(offsetof(trade_message::fields_type, source_venue) == 16, "unexpected offset of trade_message::fields_type::source_venue");
static_assert(offsetof(trade_message::fields_type, executed_size) == 18, "unexpected offset of trade_message::fields_type::executed_size");
static_assert(offsetof(trade_message::fields_type, instrument) == 26, "unexpected offset of trade_message::fields_type::instrument");
static_assert(offsetof(trade_message::fields_type, price) == 34, "unexpected offset of trade_message::fields_type::price");
static_assert(offsetof(trade_message::fields_type, venue_of_execution) == 42, "unexpected offset of trade_message::fields_type::venue_of_execution");
static_assert(offsetof(trade_message::fields_type, reserved_7) == 43, "unexpected offset of trade_message::fields_type::reserved_7");
static_assert(offsetof(trade_message::fields_type, trade_id) == 50, "unexpected offset of trade_message::fields_type::trade_id");
static_assert(offsetof(trade_message::fields_type, trade_type) == 58, "unexpected offset of trade_message::fields_type::trade_type");
static_assert(offsetof(trade_message::fields_type, auction_type) == 59, "unexpected offset of trade_message::fields_type::auction_type");
static_assert(offsetof(trade_message::fields_type, trade_flags) == 60, "unexpected offset of trade_message::fields_type::trade_flags");
static_assert(offsetof(trade_message::fields_type, hidden_execution_indicator) == 61, "unexpected offset of trade_message::fields_type::hidden_execution_indicator");
static_assert(offsetof(trade_message::fields_type, trade_qualifier) == 62, "unexpected offset of trade_message::fields_type::trade_qualifier");
static_assert(sizeof(trade_message::fields_type) == 63, "unexpected sizeof trade_message::fields_type");
static_assert(sizeof(trade_message) == sizeof(gtp_level2incremental::message_header) + 63, "unexpected sizeof trade_message");

#pragma pack(pop)
}
