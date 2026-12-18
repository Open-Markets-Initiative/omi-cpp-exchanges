#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Arrival.hpp"
#include "../types/OpenQuantity.hpp"
#include "../types/TriggerPrice.hpp"
#include "../types/Display.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

namespace ipc_matchingengine = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

#pragma pack(push, 1)

struct order_replaced_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::replacement_id replacement_id;
    ipc_matchingengine::token token;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::arrival arrival;
    ipc_matchingengine::open_quantity open_quantity;
    ipc_matchingengine::trigger_price trigger_price;
    ipc_matchingengine::display display;

    // parse method
    static order_replaced_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_replaced_message*>(buffer);
    }

    // parse method const
    static const order_replaced_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_replaced_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_replaced_message, timestamp) == 0, "unexpected offset of order_replaced_message::timestamp");
static_assert(offsetof(order_replaced_message, order_id) == 8, "unexpected offset of order_replaced_message::order_id");
static_assert(offsetof(order_replaced_message, replacement_id) == 16, "unexpected offset of order_replaced_message::replacement_id");
static_assert(offsetof(order_replaced_message, token) == 24, "unexpected offset of order_replaced_message::token");
static_assert(offsetof(order_replaced_message, side) == 28, "unexpected offset of order_replaced_message::side");
static_assert(offsetof(order_replaced_message, price) == 29, "unexpected offset of order_replaced_message::price");
static_assert(offsetof(order_replaced_message, quantity) == 37, "unexpected offset of order_replaced_message::quantity");
static_assert(offsetof(order_replaced_message, arrival) == 41, "unexpected offset of order_replaced_message::arrival");
static_assert(offsetof(order_replaced_message, open_quantity) == 42, "unexpected offset of order_replaced_message::open_quantity");
static_assert(offsetof(order_replaced_message, trigger_price) == 50, "unexpected offset of order_replaced_message::trigger_price");
static_assert(offsetof(order_replaced_message, display) == 58, "unexpected offset of order_replaced_message::display");
static_assert(sizeof(order_replaced_message) == 59, "unexpected sizeof order_replaced_message");

#pragma pack(pop)
}
