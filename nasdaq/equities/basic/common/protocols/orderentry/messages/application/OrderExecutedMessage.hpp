#pragma once

#include <cstddef>
#include "../../structs/ServerPacketHeader.hpp"
#include "../../structs/SbeGroupSupport.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/UserRefNum.hpp"
#include "../../types/Quantity.hpp"
#include "../../types/Price.hpp"
#include "../../types/LiquidityFlag.hpp"
#include "../../types/MatchNumber.hpp"
#include "../../types/AppendageLength.hpp"
#include "../../types/OptionalFieldLength.hpp"
#include "../../types/OrderExecutedOptionalField.hpp"
#include "../../types/SequencedMessageType.hpp"

namespace nasdaq::nsmequities::orders::ouch::v5_0 {

namespace ouch_orders = ::nasdaq::nsmequities::orders::ouch::v5_0;

#pragma pack(push, 1)
struct order_executed_message_order_executed_appendage_entry {
    ouch_orders::optional_field_length optional_field_length;
    ouch_orders::order_executed_optional_field order_executed_optional_field;
};
#pragma pack(pop)


#pragma pack(push, 1)

// Order Executed Message
struct order_executed_message {

    struct fields_type {
        ouch_orders::timestamp timestamp;
        ouch_orders::user_ref_num user_ref_num;
        ouch_orders::quantity quantity;
        ouch_orders::price price;
        ouch_orders::liquidity_flag liquidity_flag;
        ouch_orders::match_number match_number;
        ouch_orders::appendage_length appendage_length;
    };

    ouch_orders::server_packet_header header = {std::uint16_t(sizeof(ouch_orders::server_packet_header) + sizeof(fields_type) + sizeof(ouch_orders::sequenced_message_type) - 2), server_packet_type::enum_type::sequenced_data_packet};
    ouch_orders::sequenced_message_type sequenced_message_type = ouch_orders::sequenced_message_type::enum_type::order_executed_message;

    static constexpr std::size_t max_message_size = 1280;
    static constexpr std::size_t tail_capacity = max_message_size - sizeof(ouch_orders::server_packet_header) - sizeof(fields_type) - sizeof(ouch_orders::sequenced_message_type);

    fields_type fields;
    std::byte tail[tail_capacity];

    // tail buffer accessors
    const std::byte* tail_begin() const { return tail; }
    const std::byte* tail_end() const {
        auto sz = header.packet_length.get().value();
        return (sz + 2) == sizeof(ouch_orders::server_packet_header) + sizeof(fields_type) + sizeof(ouch_orders::sequenced_message_type)
            ? tail + tail_capacity
            : tail + ((sz + 2) - sizeof(ouch_orders::server_packet_header) - sizeof(fields_type) - sizeof(ouch_orders::sequenced_message_type));
    }

    // sequential access to variable-length regions
    external_count_iterator<order_executed_message_order_executed_appendage_entry> order_executed_appendage() const {
        return { tail_begin(), fields.appendage_length.get().value(), tail_end() };
    }


    // parse method
    static order_executed_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_executed_message*>(buffer);
    }

    // parse method const
    static const order_executed_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_executed_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_executed_message::fields_type, timestamp) == 0, "unexpected offset of order_executed_message::fields_type::timestamp");
static_assert(offsetof(order_executed_message::fields_type, user_ref_num) == 8, "unexpected offset of order_executed_message::fields_type::user_ref_num");
static_assert(offsetof(order_executed_message::fields_type, quantity) == 12, "unexpected offset of order_executed_message::fields_type::quantity");
static_assert(offsetof(order_executed_message::fields_type, price) == 16, "unexpected offset of order_executed_message::fields_type::price");
static_assert(offsetof(order_executed_message::fields_type, liquidity_flag) == 24, "unexpected offset of order_executed_message::fields_type::liquidity_flag");
static_assert(offsetof(order_executed_message::fields_type, match_number) == 25, "unexpected offset of order_executed_message::fields_type::match_number");
static_assert(offsetof(order_executed_message::fields_type, appendage_length) == 33, "unexpected offset of order_executed_message::fields_type::appendage_length");
static_assert(sizeof(order_executed_message::fields_type) == 35, "unexpected sizeof order_executed_message::fields_type");

#pragma pack(pop)
}

#include "details/OrderExecutedMessageWriter.hpp"
#include "details/OrderExecutedMessageReader.hpp"
