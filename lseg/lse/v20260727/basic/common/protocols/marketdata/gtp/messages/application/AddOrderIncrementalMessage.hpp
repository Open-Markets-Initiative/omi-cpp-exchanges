#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/Side.hpp"
#include "../../types/SizeType.hpp"
#include "../../types/Instrument.hpp"
#include "../../types/Price.hpp"
#include "../../types/TransactionTime.hpp"
#include "../../types/SourceVenue.hpp"
#include "../../types/OrderBookType.hpp"
#include "../../types/Participant.hpp"
#include "../../types/OrderType.hpp"
#include "../../types/RfqId.hpp"

namespace lseg::lse::level2incremental::gtp::v27_3 {

namespace gtp_level2incremental = ::lseg::lse::level2incremental::gtp::v27_3;

#pragma pack(push, 1)

// Add Order Incremental Message
struct add_order_incremental_message {

    struct fields_type {
        gtp_level2incremental::timestamp timestamp;
        gtp_level2incremental::order_id order_id;
        gtp_level2incremental::side side;
        gtp_level2incremental::size_type size;
        gtp_level2incremental::instrument instrument;
        gtp_level2incremental::price price;
        gtp_level2incremental::transaction_time transaction_time;
        gtp_level2incremental::source_venue source_venue;
        gtp_level2incremental::order_book_type order_book_type;
        gtp_level2incremental::participant participant;
        gtp_level2incremental::order_type order_type;
        gtp_level2incremental::rfq_id rfq_id;
    };

    gtp_level2incremental::message_header header = {std::uint16_t(sizeof(gtp_level2incremental::message_header) + sizeof(fields_type)), message_type::enum_type::add_order_incremental_message};

    fields_type fields;

    // parse method
    static add_order_incremental_message* parse(std::byte* buffer) {
        return reinterpret_cast<add_order_incremental_message*>(buffer);
    }

    // parse method const
    static const add_order_incremental_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const add_order_incremental_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(add_order_incremental_message::fields_type, timestamp) == 0, "unexpected offset of add_order_incremental_message::fields_type::timestamp");
static_assert(offsetof(add_order_incremental_message::fields_type, order_id) == 8, "unexpected offset of add_order_incremental_message::fields_type::order_id");
static_assert(offsetof(add_order_incremental_message::fields_type, side) == 16, "unexpected offset of add_order_incremental_message::fields_type::side");
static_assert(offsetof(add_order_incremental_message::fields_type, size) == 17, "unexpected offset of add_order_incremental_message::fields_type::size");
static_assert(offsetof(add_order_incremental_message::fields_type, instrument) == 25, "unexpected offset of add_order_incremental_message::fields_type::instrument");
static_assert(offsetof(add_order_incremental_message::fields_type, price) == 33, "unexpected offset of add_order_incremental_message::fields_type::price");
static_assert(offsetof(add_order_incremental_message::fields_type, transaction_time) == 41, "unexpected offset of add_order_incremental_message::fields_type::transaction_time");
static_assert(offsetof(add_order_incremental_message::fields_type, source_venue) == 49, "unexpected offset of add_order_incremental_message::fields_type::source_venue");
static_assert(offsetof(add_order_incremental_message::fields_type, order_book_type) == 51, "unexpected offset of add_order_incremental_message::fields_type::order_book_type");
static_assert(offsetof(add_order_incremental_message::fields_type, participant) == 52, "unexpected offset of add_order_incremental_message::fields_type::participant");
static_assert(offsetof(add_order_incremental_message::fields_type, order_type) == 63, "unexpected offset of add_order_incremental_message::fields_type::order_type");
static_assert(offsetof(add_order_incremental_message::fields_type, rfq_id) == 64, "unexpected offset of add_order_incremental_message::fields_type::rfq_id");
static_assert(sizeof(add_order_incremental_message::fields_type) == 74, "unexpected sizeof add_order_incremental_message::fields_type");
static_assert(sizeof(add_order_incremental_message) == sizeof(gtp_level2incremental::message_header) + 74, "unexpected sizeof add_order_incremental_message");

#pragma pack(pop)
}
