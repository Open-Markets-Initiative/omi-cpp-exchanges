#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Display.hpp"
#include "../types/Prevented.hpp"
#include "../types/PreventedLiquidity.hpp"
#include "../types/PreventedQuantity.hpp"
#include "../types/PreventedPrice.hpp"
#include "../types/PreventedStrategy.hpp"
#include "../types/EliminationReason.hpp"

namespace nasdaq::nsmequities::openmatchingenginetotalviewfeed::ipc::v2026 {

namespace ipc_openmatchingenginetotalviewfeed = ::nasdaq::nsmequities::openmatchingenginetotalviewfeed::ipc::v2026;

#pragma pack(push, 1)

struct order_canceled_message {

    ipc_openmatchingenginetotalviewfeed::timestamp timestamp;
    ipc_openmatchingenginetotalviewfeed::order_id order_id;
    ipc_openmatchingenginetotalviewfeed::symbol symbol;
    ipc_openmatchingenginetotalviewfeed::display display;
    ipc_openmatchingenginetotalviewfeed::prevented prevented;
    ipc_openmatchingenginetotalviewfeed::prevented_liquidity prevented_liquidity;
    ipc_openmatchingenginetotalviewfeed::prevented_quantity prevented_quantity;
    ipc_openmatchingenginetotalviewfeed::prevented_price prevented_price;
    ipc_openmatchingenginetotalviewfeed::prevented_strategy prevented_strategy;
    ipc_openmatchingenginetotalviewfeed::elimination_reason elimination_reason;

    // parse method
    static order_canceled_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_canceled_message*>(buffer);
    }

    // parse method const
    static const order_canceled_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_canceled_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_canceled_message, timestamp) == 0, "unexpected offset of order_canceled_message::timestamp");
static_assert(offsetof(order_canceled_message, order_id) == 8, "unexpected offset of order_canceled_message::order_id");
static_assert(offsetof(order_canceled_message, symbol) == 16, "unexpected offset of order_canceled_message::symbol");
static_assert(offsetof(order_canceled_message, display) == 24, "unexpected offset of order_canceled_message::display");
static_assert(offsetof(order_canceled_message, prevented) == 25, "unexpected offset of order_canceled_message::prevented");
static_assert(offsetof(order_canceled_message, prevented_liquidity) == 26, "unexpected offset of order_canceled_message::prevented_liquidity");
static_assert(offsetof(order_canceled_message, prevented_quantity) == 27, "unexpected offset of order_canceled_message::prevented_quantity");
static_assert(offsetof(order_canceled_message, prevented_price) == 31, "unexpected offset of order_canceled_message::prevented_price");
static_assert(offsetof(order_canceled_message, prevented_strategy) == 39, "unexpected offset of order_canceled_message::prevented_strategy");
static_assert(offsetof(order_canceled_message, elimination_reason) == 40, "unexpected offset of order_canceled_message::elimination_reason");
static_assert(sizeof(order_canceled_message) == 41, "unexpected sizeof order_canceled_message");

#pragma pack(pop)
}
