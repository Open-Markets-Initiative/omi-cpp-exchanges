#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/TriggerPrice.hpp"

namespace nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026 {

namespace ipc_complete_v20260907_matchingenginennfgateway = ::nseindia::nsefo::complete::v20260907::matchingenginennfgateway::ipc::v2026;

#pragma pack(push, 1)

struct order_triggered_message {

    ipc_complete_v20260907_matchingenginennfgateway::timestamp timestamp;
    ipc_complete_v20260907_matchingenginennfgateway::order_id order_id;
    ipc_complete_v20260907_matchingenginennfgateway::token token;
    ipc_complete_v20260907_matchingenginennfgateway::side side;
    ipc_complete_v20260907_matchingenginennfgateway::price price;
    ipc_complete_v20260907_matchingenginennfgateway::trigger_price trigger_price;

    // parse method
    static order_triggered_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_triggered_message*>(buffer);
    }

    // parse method const
    static const order_triggered_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_triggered_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_triggered_message, timestamp) == 0, "unexpected offset of order_triggered_message::timestamp");
static_assert(offsetof(order_triggered_message, order_id) == 8, "unexpected offset of order_triggered_message::order_id");
static_assert(offsetof(order_triggered_message, token) == 16, "unexpected offset of order_triggered_message::token");
static_assert(offsetof(order_triggered_message, side) == 20, "unexpected offset of order_triggered_message::side");
static_assert(offsetof(order_triggered_message, price) == 21, "unexpected offset of order_triggered_message::price");
static_assert(offsetof(order_triggered_message, trigger_price) == 29, "unexpected offset of order_triggered_message::trigger_price");
static_assert(sizeof(order_triggered_message) == 37, "unexpected sizeof order_triggered_message");

#pragma pack(pop)
}
