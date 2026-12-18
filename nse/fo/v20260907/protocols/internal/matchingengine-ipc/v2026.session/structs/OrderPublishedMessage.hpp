#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

namespace ipc_matchingengine = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

#pragma pack(push, 1)

struct order_published_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::token token;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;

    // parse method
    static order_published_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_published_message*>(buffer);
    }

    // parse method const
    static const order_published_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_published_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_published_message, timestamp) == 0, "unexpected offset of order_published_message::timestamp");
static_assert(offsetof(order_published_message, order_id) == 8, "unexpected offset of order_published_message::order_id");
static_assert(offsetof(order_published_message, token) == 16, "unexpected offset of order_published_message::token");
static_assert(offsetof(order_published_message, side) == 20, "unexpected offset of order_published_message::side");
static_assert(offsetof(order_published_message, price) == 21, "unexpected offset of order_published_message::price");
static_assert(offsetof(order_published_message, quantity) == 29, "unexpected offset of order_published_message::quantity");
static_assert(sizeof(order_published_message) == 33, "unexpected sizeof order_published_message");

#pragma pack(pop)
}
