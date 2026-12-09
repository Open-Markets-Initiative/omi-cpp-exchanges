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

namespace nasdaq::nsmequities::sessionmatchingengine::ipc::v2026 {

namespace ipc_sessionmatchingengine = ::nasdaq::nsmequities::sessionmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct trade_message {

    ipc_sessionmatchingengine::timestamp timestamp;
    ipc_sessionmatchingengine::aggressor_order_id aggressor_order_id;
    ipc_sessionmatchingengine::resting_order_id resting_order_id;
    ipc_sessionmatchingengine::execution_id execution_id;
    ipc_sessionmatchingengine::symbol symbol;
    ipc_sessionmatchingengine::price price;
    ipc_sessionmatchingengine::quantity quantity;
    ipc_sessionmatchingengine::auction auction;
    ipc_sessionmatchingengine::resting_display resting_display;
    ipc_sessionmatchingengine::aggressor_display aggressor_display;
    ipc_sessionmatchingengine::resting_midpoint resting_midpoint;
    ipc_sessionmatchingengine::replaced_order_id replaced_order_id;
    ipc_sessionmatchingengine::resting_reserve resting_reserve;
    ipc_sessionmatchingengine::aggressor_execution_id aggressor_execution_id;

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
static_assert(sizeof(trade_message) == 73, "unexpected sizeof trade_message");

#pragma pack(pop)
}
