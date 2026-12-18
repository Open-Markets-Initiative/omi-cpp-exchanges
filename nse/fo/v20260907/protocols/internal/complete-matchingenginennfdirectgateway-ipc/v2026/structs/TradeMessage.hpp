#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/Token.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/ReplacedOrderId.hpp"
#include "../types/Auction.hpp"
#include "../types/AggressorSide.hpp"

namespace nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026 {

namespace ipc_complete_v20260907_matchingenginennfdirectgateway = ::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026;

#pragma pack(push, 1)

struct trade_message {

    ipc_complete_v20260907_matchingenginennfdirectgateway::timestamp timestamp;
    ipc_complete_v20260907_matchingenginennfdirectgateway::aggressor_order_id aggressor_order_id;
    ipc_complete_v20260907_matchingenginennfdirectgateway::resting_order_id resting_order_id;
    ipc_complete_v20260907_matchingenginennfdirectgateway::execution_id execution_id;
    ipc_complete_v20260907_matchingenginennfdirectgateway::token token;
    ipc_complete_v20260907_matchingenginennfdirectgateway::price price;
    ipc_complete_v20260907_matchingenginennfdirectgateway::quantity quantity;
    ipc_complete_v20260907_matchingenginennfdirectgateway::replaced_order_id replaced_order_id;
    ipc_complete_v20260907_matchingenginennfdirectgateway::auction auction;
    ipc_complete_v20260907_matchingenginennfdirectgateway::aggressor_side aggressor_side;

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
static_assert(offsetof(trade_message, timestamp) == 0, "unexpected offset of trade_message::timestamp");
static_assert(offsetof(trade_message, aggressor_order_id) == 8, "unexpected offset of trade_message::aggressor_order_id");
static_assert(offsetof(trade_message, resting_order_id) == 16, "unexpected offset of trade_message::resting_order_id");
static_assert(offsetof(trade_message, execution_id) == 24, "unexpected offset of trade_message::execution_id");
static_assert(offsetof(trade_message, token) == 32, "unexpected offset of trade_message::token");
static_assert(offsetof(trade_message, price) == 36, "unexpected offset of trade_message::price");
static_assert(offsetof(trade_message, quantity) == 44, "unexpected offset of trade_message::quantity");
static_assert(offsetof(trade_message, replaced_order_id) == 48, "unexpected offset of trade_message::replaced_order_id");
static_assert(offsetof(trade_message, auction) == 56, "unexpected offset of trade_message::auction");
static_assert(offsetof(trade_message, aggressor_side) == 57, "unexpected offset of trade_message::aggressor_side");
static_assert(sizeof(trade_message) == 58, "unexpected sizeof trade_message");

#pragma pack(pop)
}
