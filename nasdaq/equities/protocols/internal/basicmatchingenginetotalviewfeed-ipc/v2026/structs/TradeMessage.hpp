#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/ReplacedOrderId.hpp"

namespace nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026 {

namespace ipc_basicmatchingenginetotalviewfeed = ::nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026;

#pragma pack(push, 1)

struct trade_message {

    ipc_basicmatchingenginetotalviewfeed::timestamp timestamp;
    ipc_basicmatchingenginetotalviewfeed::aggressor_order_id aggressor_order_id;
    ipc_basicmatchingenginetotalviewfeed::resting_order_id resting_order_id;
    ipc_basicmatchingenginetotalviewfeed::execution_id execution_id;
    ipc_basicmatchingenginetotalviewfeed::symbol symbol;
    ipc_basicmatchingenginetotalviewfeed::price price;
    ipc_basicmatchingenginetotalviewfeed::quantity quantity;
    ipc_basicmatchingenginetotalviewfeed::replaced_order_id replaced_order_id;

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
static_assert(offsetof(trade_message, replaced_order_id) == 52, "unexpected offset of trade_message::replaced_order_id");
static_assert(sizeof(trade_message) == 60, "unexpected sizeof trade_message");

#pragma pack(pop)
}
