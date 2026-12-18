#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/Display.hpp"
#include "../types/EliminationReason.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

namespace ipc_completematchingengineoutboundsequencer = ::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct order_eliminated_message {

    ipc_completematchingengineoutboundsequencer::timestamp timestamp;
    ipc_completematchingengineoutboundsequencer::order_id order_id;
    ipc_completematchingengineoutboundsequencer::symbol symbol;
    ipc_completematchingengineoutboundsequencer::side side;
    ipc_completematchingengineoutboundsequencer::price price;
    ipc_completematchingengineoutboundsequencer::quantity quantity;
    ipc_completematchingengineoutboundsequencer::time_in_force time_in_force;
    ipc_completematchingengineoutboundsequencer::display display;
    ipc_completematchingengineoutboundsequencer::elimination_reason elimination_reason;

    // parse method
    static order_eliminated_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_eliminated_message*>(buffer);
    }

    // parse method const
    static const order_eliminated_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_eliminated_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_eliminated_message, timestamp) == 0, "unexpected offset of order_eliminated_message::timestamp");
static_assert(offsetof(order_eliminated_message, order_id) == 8, "unexpected offset of order_eliminated_message::order_id");
static_assert(offsetof(order_eliminated_message, symbol) == 16, "unexpected offset of order_eliminated_message::symbol");
static_assert(offsetof(order_eliminated_message, side) == 24, "unexpected offset of order_eliminated_message::side");
static_assert(offsetof(order_eliminated_message, price) == 25, "unexpected offset of order_eliminated_message::price");
static_assert(offsetof(order_eliminated_message, quantity) == 33, "unexpected offset of order_eliminated_message::quantity");
static_assert(offsetof(order_eliminated_message, time_in_force) == 37, "unexpected offset of order_eliminated_message::time_in_force");
static_assert(offsetof(order_eliminated_message, display) == 38, "unexpected offset of order_eliminated_message::display");
static_assert(offsetof(order_eliminated_message, elimination_reason) == 39, "unexpected offset of order_eliminated_message::elimination_reason");
static_assert(sizeof(order_eliminated_message) == 40, "unexpected sizeof order_eliminated_message");

#pragma pack(pop)
}
