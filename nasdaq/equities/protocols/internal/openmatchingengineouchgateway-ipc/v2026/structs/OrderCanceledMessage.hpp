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

namespace nasdaq::nsmequities::openmatchingengineouchgateway::ipc::v2026 {

namespace ipc_openmatchingengineouchgateway = ::nasdaq::nsmequities::openmatchingengineouchgateway::ipc::v2026;

#pragma pack(push, 1)

struct order_canceled_message {

    ipc_openmatchingengineouchgateway::timestamp timestamp;
    ipc_openmatchingengineouchgateway::order_id order_id;
    ipc_openmatchingengineouchgateway::symbol symbol;
    ipc_openmatchingengineouchgateway::display display;
    ipc_openmatchingengineouchgateway::prevented prevented;
    ipc_openmatchingengineouchgateway::prevented_liquidity prevented_liquidity;
    ipc_openmatchingengineouchgateway::prevented_quantity prevented_quantity;
    ipc_openmatchingengineouchgateway::prevented_price prevented_price;
    ipc_openmatchingengineouchgateway::prevented_strategy prevented_strategy;
    ipc_openmatchingengineouchgateway::elimination_reason elimination_reason;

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
