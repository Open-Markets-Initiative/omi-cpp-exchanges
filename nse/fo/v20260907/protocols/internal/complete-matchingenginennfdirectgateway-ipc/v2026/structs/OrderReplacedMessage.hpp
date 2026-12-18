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

namespace nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026 {

namespace ipc_complete_v20260907_matchingenginennfdirectgateway = ::nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026;

#pragma pack(push, 1)

struct order_replaced_message {

    ipc_complete_v20260907_matchingenginennfdirectgateway::timestamp timestamp;
    ipc_complete_v20260907_matchingenginennfdirectgateway::order_id order_id;
    ipc_complete_v20260907_matchingenginennfdirectgateway::replacement_id replacement_id;
    ipc_complete_v20260907_matchingenginennfdirectgateway::token token;
    ipc_complete_v20260907_matchingenginennfdirectgateway::side side;
    ipc_complete_v20260907_matchingenginennfdirectgateway::price price;
    ipc_complete_v20260907_matchingenginennfdirectgateway::quantity quantity;
    ipc_complete_v20260907_matchingenginennfdirectgateway::arrival arrival;
    ipc_complete_v20260907_matchingenginennfdirectgateway::open_quantity open_quantity;
    ipc_complete_v20260907_matchingenginennfdirectgateway::trigger_price trigger_price;
    ipc_complete_v20260907_matchingenginennfdirectgateway::display display;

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
