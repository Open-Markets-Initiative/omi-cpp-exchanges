#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/Orderbook.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/MinimumQuantity.hpp"
#include "../types/Posting.hpp"

namespace odx::odxequities::openouchgatewayinboundsequencer::ipc::v2026 {

namespace ipc_openouchgatewayinboundsequencer = ::odx::odxequities::openouchgatewayinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct new_order_message {

    ipc_openouchgatewayinboundsequencer::timestamp timestamp;
    ipc_openouchgatewayinboundsequencer::sequence sequence;
    ipc_openouchgatewayinboundsequencer::order_id order_id;
    ipc_openouchgatewayinboundsequencer::orderbook orderbook;
    ipc_openouchgatewayinboundsequencer::side side;
    ipc_openouchgatewayinboundsequencer::price price;
    ipc_openouchgatewayinboundsequencer::quantity quantity;
    ipc_openouchgatewayinboundsequencer::time_in_force time_in_force;
    ipc_openouchgatewayinboundsequencer::minimum_quantity minimum_quantity;
    ipc_openouchgatewayinboundsequencer::posting posting;

    // parse method
    static new_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<new_order_message*>(buffer);
    }

    // parse method const
    static const new_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const new_order_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(new_order_message, timestamp) == 0, "unexpected offset of new_order_message::timestamp");
static_assert(offsetof(new_order_message, sequence) == 8, "unexpected offset of new_order_message::sequence");
static_assert(offsetof(new_order_message, order_id) == 16, "unexpected offset of new_order_message::order_id");
static_assert(offsetof(new_order_message, orderbook) == 24, "unexpected offset of new_order_message::orderbook");
static_assert(offsetof(new_order_message, side) == 28, "unexpected offset of new_order_message::side");
static_assert(offsetof(new_order_message, price) == 29, "unexpected offset of new_order_message::price");
static_assert(offsetof(new_order_message, quantity) == 33, "unexpected offset of new_order_message::quantity");
static_assert(offsetof(new_order_message, time_in_force) == 37, "unexpected offset of new_order_message::time_in_force");
static_assert(offsetof(new_order_message, minimum_quantity) == 41, "unexpected offset of new_order_message::minimum_quantity");
static_assert(offsetof(new_order_message, posting) == 45, "unexpected offset of new_order_message::posting");
static_assert(sizeof(new_order_message) == 46, "unexpected sizeof new_order_message");

#pragma pack(pop)
}
