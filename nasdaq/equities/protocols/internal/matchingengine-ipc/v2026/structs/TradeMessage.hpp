#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Auction.hpp"
#include "../types/RestingDisplay.hpp"
#include "../types/AggressorDisplay.hpp"
#include "../types/RestingMidpoint.hpp"
#include "../types/ReplacedOrderId.hpp"
#include "../types/RestingReserve.hpp"
#include "../types/AggressorExecutionId.hpp"
#include "../types/MarketSession.hpp"
#include "../types/RestingImproved.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct trade_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::aggressor_order_id aggressor_order_id;
    ipc_matchingengine::resting_order_id resting_order_id;
    ipc_matchingengine::execution_id execution_id;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::auction auction;
    ipc_matchingengine::resting_display resting_display;
    ipc_matchingengine::aggressor_display aggressor_display;
    ipc_matchingengine::resting_midpoint resting_midpoint;
    ipc_matchingengine::replaced_order_id replaced_order_id;
    ipc_matchingengine::resting_reserve resting_reserve;
    ipc_matchingengine::aggressor_execution_id aggressor_execution_id;
    ipc_matchingengine::market_session market_session;
    ipc_matchingengine::resting_improved resting_improved;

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
static_assert(offsetof(trade_message, symbol) == 32, "unexpected offset of trade_message::symbol");
static_assert(offsetof(trade_message, price) == 40, "unexpected offset of trade_message::price");
static_assert(offsetof(trade_message, quantity) == 48, "unexpected offset of trade_message::quantity");
static_assert(offsetof(trade_message, auction) == 52, "unexpected offset of trade_message::auction");
static_assert(offsetof(trade_message, resting_display) == 53, "unexpected offset of trade_message::resting_display");
static_assert(offsetof(trade_message, aggressor_display) == 54, "unexpected offset of trade_message::aggressor_display");
static_assert(offsetof(trade_message, resting_midpoint) == 55, "unexpected offset of trade_message::resting_midpoint");
static_assert(offsetof(trade_message, replaced_order_id) == 56, "unexpected offset of trade_message::replaced_order_id");
static_assert(offsetof(trade_message, resting_reserve) == 64, "unexpected offset of trade_message::resting_reserve");
static_assert(offsetof(trade_message, aggressor_execution_id) == 65, "unexpected offset of trade_message::aggressor_execution_id");
static_assert(offsetof(trade_message, market_session) == 73, "unexpected offset of trade_message::market_session");
static_assert(offsetof(trade_message, resting_improved) == 74, "unexpected offset of trade_message::resting_improved");
static_assert(sizeof(trade_message) == 75, "unexpected sizeof trade_message");

#pragma pack(pop)
}
