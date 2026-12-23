#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/Instrument.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderBookType.hpp"
#include "../../types/SourceVenue.hpp"
#include "../../types/PreviousPrice.hpp"
#include "../../types/PreviousQuantity.hpp"
#include "../../types/TransactionTime.hpp"

namespace lseg::lse::level2incremental::gtp::v27_3 {

namespace gtp_level2incremental = ::lseg::lse::level2incremental::gtp::v27_3;

#pragma pack(push, 1)

// Order Delete Message
struct order_delete_message {

    struct fields_type {
        gtp_level2incremental::timestamp timestamp;
        gtp_level2incremental::order_id order_id;
        gtp_level2incremental::instrument instrument;
        gtp_level2incremental::side side;
        gtp_level2incremental::order_book_type order_book_type;
        gtp_level2incremental::source_venue source_venue;
        gtp_level2incremental::previous_price previous_price;
        gtp_level2incremental::previous_quantity previous_quantity;
        gtp_level2incremental::transaction_time transaction_time;
    };

    gtp_level2incremental::message_header header = {std::uint16_t(sizeof(gtp_level2incremental::message_header) + sizeof(fields_type)), message_type::enum_type::order_delete_message};

    fields_type fields;

    // parse method
    static order_delete_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_delete_message*>(buffer);
    }

    // parse method const
    static const order_delete_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_delete_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_delete_message::fields_type, timestamp) == 0, "unexpected offset of order_delete_message::fields_type::timestamp");
static_assert(offsetof(order_delete_message::fields_type, order_id) == 8, "unexpected offset of order_delete_message::fields_type::order_id");
static_assert(offsetof(order_delete_message::fields_type, instrument) == 16, "unexpected offset of order_delete_message::fields_type::instrument");
static_assert(offsetof(order_delete_message::fields_type, side) == 24, "unexpected offset of order_delete_message::fields_type::side");
static_assert(offsetof(order_delete_message::fields_type, order_book_type) == 25, "unexpected offset of order_delete_message::fields_type::order_book_type");
static_assert(offsetof(order_delete_message::fields_type, source_venue) == 26, "unexpected offset of order_delete_message::fields_type::source_venue");
static_assert(offsetof(order_delete_message::fields_type, previous_price) == 28, "unexpected offset of order_delete_message::fields_type::previous_price");
static_assert(offsetof(order_delete_message::fields_type, previous_quantity) == 36, "unexpected offset of order_delete_message::fields_type::previous_quantity");
static_assert(offsetof(order_delete_message::fields_type, transaction_time) == 44, "unexpected offset of order_delete_message::fields_type::transaction_time");
static_assert(sizeof(order_delete_message::fields_type) == 52, "unexpected sizeof order_delete_message::fields_type");
static_assert(sizeof(order_delete_message) == sizeof(gtp_level2incremental::message_header) + 52, "unexpected sizeof order_delete_message");

#pragma pack(pop)
}
