#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/Instrument.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderModifyFlags.hpp"
#include "../../types/OrderBookType.hpp"
#include "../../types/NewQuantity.hpp"
#include "../../types/NewPrice.hpp"
#include "../../types/Reserved8.hpp"
#include "../../types/SourceVenue.hpp"
#include "../../types/PreviousPrice.hpp"
#include "../../types/PreviousQuantity.hpp"
#include "../../types/TransactionTime.hpp"

namespace lseg::lse::level2incremental::gtp::v27_3 {

namespace gtp_level2incremental = ::lseg::lse::level2incremental::gtp::v27_3;

#pragma pack(push, 1)

// Order Modify Message
struct order_modify_message {

    struct fields_type {
        gtp_level2incremental::timestamp timestamp;
        gtp_level2incremental::order_id order_id;
        gtp_level2incremental::instrument instrument;
        gtp_level2incremental::side side;
        gtp_level2incremental::order_modify_flags order_modify_flags;
        gtp_level2incremental::order_book_type order_book_type;
        gtp_level2incremental::new_quantity new_quantity;
        gtp_level2incremental::new_price new_price;
        gtp_level2incremental::reserved_8 reserved_8;
        gtp_level2incremental::source_venue source_venue;
        gtp_level2incremental::previous_price previous_price;
        gtp_level2incremental::previous_quantity previous_quantity;
        gtp_level2incremental::transaction_time transaction_time;
    };

    gtp_level2incremental::message_header header = {std::uint16_t(sizeof(gtp_level2incremental::message_header) + sizeof(fields_type)), message_type::enum_type::order_modify_message};

    fields_type fields;

    // parse method
    static order_modify_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_modify_message*>(buffer);
    }

    // parse method const
    static const order_modify_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_modify_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_modify_message::fields_type, timestamp) == 0, "unexpected offset of order_modify_message::fields_type::timestamp");
static_assert(offsetof(order_modify_message::fields_type, order_id) == 8, "unexpected offset of order_modify_message::fields_type::order_id");
static_assert(offsetof(order_modify_message::fields_type, instrument) == 16, "unexpected offset of order_modify_message::fields_type::instrument");
static_assert(offsetof(order_modify_message::fields_type, side) == 24, "unexpected offset of order_modify_message::fields_type::side");
static_assert(offsetof(order_modify_message::fields_type, order_modify_flags) == 25, "unexpected offset of order_modify_message::fields_type::order_modify_flags");
static_assert(offsetof(order_modify_message::fields_type, order_book_type) == 26, "unexpected offset of order_modify_message::fields_type::order_book_type");
static_assert(offsetof(order_modify_message::fields_type, new_quantity) == 27, "unexpected offset of order_modify_message::fields_type::new_quantity");
static_assert(offsetof(order_modify_message::fields_type, new_price) == 35, "unexpected offset of order_modify_message::fields_type::new_price");
static_assert(offsetof(order_modify_message::fields_type, reserved_8) == 43, "unexpected offset of order_modify_message::fields_type::reserved_8");
static_assert(offsetof(order_modify_message::fields_type, source_venue) == 51, "unexpected offset of order_modify_message::fields_type::source_venue");
static_assert(offsetof(order_modify_message::fields_type, previous_price) == 53, "unexpected offset of order_modify_message::fields_type::previous_price");
static_assert(offsetof(order_modify_message::fields_type, previous_quantity) == 61, "unexpected offset of order_modify_message::fields_type::previous_quantity");
static_assert(offsetof(order_modify_message::fields_type, transaction_time) == 69, "unexpected offset of order_modify_message::fields_type::transaction_time");
static_assert(sizeof(order_modify_message::fields_type) == 77, "unexpected sizeof order_modify_message::fields_type");
static_assert(sizeof(order_modify_message) == sizeof(gtp_level2incremental::message_header) + 77, "unexpected sizeof order_modify_message");

#pragma pack(pop)
}
