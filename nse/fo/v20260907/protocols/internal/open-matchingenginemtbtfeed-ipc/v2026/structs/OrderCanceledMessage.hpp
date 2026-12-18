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

namespace nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026 {

namespace ipc_open_v20260907_matchingenginemtbtfeed = ::nseindia::nsefo::open::v20260907::matchingenginemtbtfeed::ipc::v2026;

#pragma pack(push, 1)

struct order_canceled_message {

    ipc_open_v20260907_matchingenginemtbtfeed::timestamp timestamp;
    ipc_open_v20260907_matchingenginemtbtfeed::order_id order_id;
    ipc_open_v20260907_matchingenginemtbtfeed::token token;
    ipc_open_v20260907_matchingenginemtbtfeed::side side;
    ipc_open_v20260907_matchingenginemtbtfeed::price price;
    ipc_open_v20260907_matchingenginemtbtfeed::quantity quantity;
    ipc_open_v20260907_matchingenginemtbtfeed::trigger_price trigger_price;
    ipc_open_v20260907_matchingenginemtbtfeed::open_quantity open_quantity;
    ipc_open_v20260907_matchingenginemtbtfeed::display display;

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
static_assert(sizeof(order_canceled_message) == 50, "unexpected sizeof order_canceled_message");

#pragma pack(pop)
}
