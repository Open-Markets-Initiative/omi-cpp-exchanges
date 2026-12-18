#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Orderbook.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/MinimumQuantity.hpp"
#include "../types/Posting.hpp"

namespace odx::odxequities::completeouchgatewayinboundsequencer::ipc::v2026 {

namespace ipc_completeouchgatewayinboundsequencer = ::odx::odxequities::completeouchgatewayinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_completeouchgatewayinboundsequencer::timestamp timestamp;
    ipc_completeouchgatewayinboundsequencer::sequence sequence;
    ipc_completeouchgatewayinboundsequencer::order_id order_id;
    ipc_completeouchgatewayinboundsequencer::replacement_id replacement_id;
    ipc_completeouchgatewayinboundsequencer::orderbook orderbook;
    ipc_completeouchgatewayinboundsequencer::side side;
    ipc_completeouchgatewayinboundsequencer::price price;
    ipc_completeouchgatewayinboundsequencer::quantity quantity;
    ipc_completeouchgatewayinboundsequencer::time_in_force time_in_force;
    ipc_completeouchgatewayinboundsequencer::minimum_quantity minimum_quantity;
    ipc_completeouchgatewayinboundsequencer::posting posting;

    // parse method
    static replace_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<replace_order_message*>(buffer);
    }

    // parse method const
    static const replace_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const replace_order_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(replace_order_message, timestamp) == 0, "unexpected offset of replace_order_message::timestamp");
static_assert(offsetof(replace_order_message, sequence) == 8, "unexpected offset of replace_order_message::sequence");
static_assert(offsetof(replace_order_message, order_id) == 16, "unexpected offset of replace_order_message::order_id");
static_assert(offsetof(replace_order_message, replacement_id) == 24, "unexpected offset of replace_order_message::replacement_id");
static_assert(offsetof(replace_order_message, orderbook) == 32, "unexpected offset of replace_order_message::orderbook");
static_assert(offsetof(replace_order_message, side) == 36, "unexpected offset of replace_order_message::side");
static_assert(offsetof(replace_order_message, price) == 37, "unexpected offset of replace_order_message::price");
static_assert(offsetof(replace_order_message, quantity) == 41, "unexpected offset of replace_order_message::quantity");
static_assert(offsetof(replace_order_message, time_in_force) == 45, "unexpected offset of replace_order_message::time_in_force");
static_assert(offsetof(replace_order_message, minimum_quantity) == 49, "unexpected offset of replace_order_message::minimum_quantity");
static_assert(offsetof(replace_order_message, posting) == 53, "unexpected offset of replace_order_message::posting");
static_assert(sizeof(replace_order_message) == 54, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
