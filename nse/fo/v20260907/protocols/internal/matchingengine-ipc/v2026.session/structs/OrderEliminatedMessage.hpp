#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/TriggerPrice.hpp"
#include "../types/OpenQuantity.hpp"
#include "../types/Display.hpp"
#include "../types/EliminationReason.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

namespace ipc_matchingengine = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

#pragma pack(push, 1)

struct order_eliminated_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::token token;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::time_in_force time_in_force;
    ipc_matchingengine::trigger_price trigger_price;
    ipc_matchingengine::open_quantity open_quantity;
    ipc_matchingengine::display display;
    ipc_matchingengine::elimination_reason elimination_reason;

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
static_assert(offsetof(order_eliminated_message, token) == 16, "unexpected offset of order_eliminated_message::token");
static_assert(offsetof(order_eliminated_message, side) == 20, "unexpected offset of order_eliminated_message::side");
static_assert(offsetof(order_eliminated_message, price) == 21, "unexpected offset of order_eliminated_message::price");
static_assert(offsetof(order_eliminated_message, quantity) == 29, "unexpected offset of order_eliminated_message::quantity");
static_assert(offsetof(order_eliminated_message, time_in_force) == 33, "unexpected offset of order_eliminated_message::time_in_force");
static_assert(offsetof(order_eliminated_message, trigger_price) == 34, "unexpected offset of order_eliminated_message::trigger_price");
static_assert(offsetof(order_eliminated_message, open_quantity) == 42, "unexpected offset of order_eliminated_message::open_quantity");
static_assert(offsetof(order_eliminated_message, display) == 50, "unexpected offset of order_eliminated_message::display");
static_assert(offsetof(order_eliminated_message, elimination_reason) == 51, "unexpected offset of order_eliminated_message::elimination_reason");
static_assert(sizeof(order_eliminated_message) == 52, "unexpected sizeof order_eliminated_message");

#pragma pack(pop)
}
