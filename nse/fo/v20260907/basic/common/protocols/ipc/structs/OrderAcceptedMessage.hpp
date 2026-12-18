#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"

namespace nseindia::nsefo::basicmatchingengine::ipc::v2026_basic {

namespace ipc_basicmatchingengine = ::nseindia::nsefo::basicmatchingengine::ipc::v2026_basic;

#pragma pack(push, 1)

struct order_accepted_message {

    ipc_basicmatchingengine::timestamp timestamp;
    ipc_basicmatchingengine::order_id order_id;
    ipc_basicmatchingengine::token token;
    ipc_basicmatchingengine::side side;
    ipc_basicmatchingengine::price price;
    ipc_basicmatchingengine::quantity quantity;

    // parse method
    static order_accepted_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_accepted_message*>(buffer);
    }

    // parse method const
    static const order_accepted_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_accepted_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_accepted_message, timestamp) == 0, "unexpected offset of order_accepted_message::timestamp");
static_assert(offsetof(order_accepted_message, order_id) == 8, "unexpected offset of order_accepted_message::order_id");
static_assert(offsetof(order_accepted_message, token) == 16, "unexpected offset of order_accepted_message::token");
static_assert(offsetof(order_accepted_message, side) == 20, "unexpected offset of order_accepted_message::side");
static_assert(offsetof(order_accepted_message, price) == 21, "unexpected offset of order_accepted_message::price");
static_assert(offsetof(order_accepted_message, quantity) == 29, "unexpected offset of order_accepted_message::quantity");
static_assert(sizeof(order_accepted_message) == 33, "unexpected sizeof order_accepted_message");

#pragma pack(pop)
}
