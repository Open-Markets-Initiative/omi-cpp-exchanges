#pragma once

#include <cstddef>
#include "../../types/Timestamp.hpp"
#include "../../types/BuyOrderId.hpp"
#include "../../types/SellOrderId.hpp"
#include "../../types/Token.hpp"
#include "../../types/TradePrice.hpp"
#include "../../types/TradeQuantity.hpp"
#include "../../types/MessageType.hpp"

namespace nseindia::nsefo::recovery::tbt::v7_1 {

namespace tbt_recovery = ::nseindia::nsefo::recovery::tbt::v7_1;

#pragma pack(push, 1)

// Trade Cancel Message
struct trade_cancel_message {

    struct fields_type {
        tbt_recovery::timestamp timestamp;
        tbt_recovery::buy_order_id buy_order_id;
        tbt_recovery::sell_order_id sell_order_id;
        tbt_recovery::token token;
        tbt_recovery::trade_price trade_price;
        tbt_recovery::trade_quantity trade_quantity;
    };

    tbt_recovery::message_type message_type = tbt_recovery::message_type::enum_type::trade_cancel_message;

    fields_type fields;

    // parse method
    static trade_cancel_message* parse(std::byte* buffer) {
        return reinterpret_cast<trade_cancel_message*>(buffer);
    }

    // parse method const
    static const trade_cancel_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trade_cancel_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(trade_cancel_message::fields_type, timestamp) == 0, "unexpected offset of trade_cancel_message::fields_type::timestamp");
static_assert(offsetof(trade_cancel_message::fields_type, buy_order_id) == 8, "unexpected offset of trade_cancel_message::fields_type::buy_order_id");
static_assert(offsetof(trade_cancel_message::fields_type, sell_order_id) == 16, "unexpected offset of trade_cancel_message::fields_type::sell_order_id");
static_assert(offsetof(trade_cancel_message::fields_type, token) == 24, "unexpected offset of trade_cancel_message::fields_type::token");
static_assert(offsetof(trade_cancel_message::fields_type, trade_price) == 28, "unexpected offset of trade_cancel_message::fields_type::trade_price");
static_assert(offsetof(trade_cancel_message::fields_type, trade_quantity) == 32, "unexpected offset of trade_cancel_message::fields_type::trade_quantity");
static_assert(sizeof(trade_cancel_message::fields_type) == 36, "unexpected sizeof trade_cancel_message::fields_type");
static_assert(sizeof(trade_cancel_message) == sizeof(tbt_recovery::message_type) + 36, "unexpected sizeof trade_cancel_message");

#pragma pack(pop)
}
