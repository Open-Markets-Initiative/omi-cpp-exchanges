#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TriggerPrice.hpp"
#include "../types/OpenQuantity.hpp"
#include "../types/Display.hpp"
#include "../types/Prevented.hpp"
#include "../types/EliminationReason.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

namespace ipc_matchingengine = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

#pragma pack(push, 1)

struct order_canceled_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::token token;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::trigger_price trigger_price;
    ipc_matchingengine::open_quantity open_quantity;
    ipc_matchingengine::display display;
    ipc_matchingengine::prevented prevented;
    ipc_matchingengine::elimination_reason elimination_reason;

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
static_assert(offsetof(order_canceled_message, token) == 16, "unexpected offset of order_canceled_message::token");
static_assert(offsetof(order_canceled_message, side) == 20, "unexpected offset of order_canceled_message::side");
static_assert(offsetof(order_canceled_message, price) == 21, "unexpected offset of order_canceled_message::price");
static_assert(offsetof(order_canceled_message, quantity) == 29, "unexpected offset of order_canceled_message::quantity");
static_assert(offsetof(order_canceled_message, trigger_price) == 33, "unexpected offset of order_canceled_message::trigger_price");
static_assert(offsetof(order_canceled_message, open_quantity) == 41, "unexpected offset of order_canceled_message::open_quantity");
static_assert(offsetof(order_canceled_message, display) == 49, "unexpected offset of order_canceled_message::display");
static_assert(offsetof(order_canceled_message, prevented) == 50, "unexpected offset of order_canceled_message::prevented");
static_assert(offsetof(order_canceled_message, elimination_reason) == 51, "unexpected offset of order_canceled_message::elimination_reason");
static_assert(sizeof(order_canceled_message) == 52, "unexpected sizeof order_canceled_message");

#pragma pack(pop)
}
