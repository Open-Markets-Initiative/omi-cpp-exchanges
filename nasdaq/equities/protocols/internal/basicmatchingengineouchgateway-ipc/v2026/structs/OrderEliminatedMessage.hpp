#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"

namespace nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026 {

namespace ipc_basicmatchingengineouchgateway = ::nasdaq::nsmequities::basicmatchingengineouchgateway::ipc::v2026;

#pragma pack(push, 1)

struct order_eliminated_message {

    ipc_basicmatchingengineouchgateway::timestamp timestamp;
    ipc_basicmatchingengineouchgateway::order_id order_id;
    ipc_basicmatchingengineouchgateway::price price;
    ipc_basicmatchingengineouchgateway::quantity quantity;
    ipc_basicmatchingengineouchgateway::time_in_force time_in_force;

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
static_assert(offsetof(order_eliminated_message, price) == 16, "unexpected offset of order_eliminated_message::price");
static_assert(offsetof(order_eliminated_message, quantity) == 24, "unexpected offset of order_eliminated_message::quantity");
static_assert(offsetof(order_eliminated_message, time_in_force) == 28, "unexpected offset of order_eliminated_message::time_in_force");
static_assert(sizeof(order_eliminated_message) == 29, "unexpected sizeof order_eliminated_message");

#pragma pack(pop)
}
