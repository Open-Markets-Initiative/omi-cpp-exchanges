#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/OrderType.hpp"
#include "../types/TimeInForce.hpp"

namespace iex::iexequities::basicinboundsequencermatchingengine::ipc::v2026 {

namespace ipc_basicinboundsequencermatchingengine = ::iex::iexequities::basicinboundsequencermatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_basicinboundsequencermatchingengine::timestamp timestamp;
    ipc_basicinboundsequencermatchingengine::sequence sequence;
    ipc_basicinboundsequencermatchingengine::order_id order_id;
    ipc_basicinboundsequencermatchingengine::replacement_id replacement_id;
    ipc_basicinboundsequencermatchingengine::symbol symbol;
    ipc_basicinboundsequencermatchingengine::side side;
    ipc_basicinboundsequencermatchingengine::price price;
    ipc_basicinboundsequencermatchingengine::quantity quantity;
    ipc_basicinboundsequencermatchingengine::order_type order_type;
    ipc_basicinboundsequencermatchingengine::time_in_force time_in_force;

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
static_assert(offsetof(replace_order_message, symbol) == 32, "unexpected offset of replace_order_message::symbol");
static_assert(offsetof(replace_order_message, side) == 40, "unexpected offset of replace_order_message::side");
static_assert(offsetof(replace_order_message, price) == 41, "unexpected offset of replace_order_message::price");
static_assert(offsetof(replace_order_message, quantity) == 49, "unexpected offset of replace_order_message::quantity");
static_assert(offsetof(replace_order_message, order_type) == 53, "unexpected offset of replace_order_message::order_type");
static_assert(offsetof(replace_order_message, time_in_force) == 54, "unexpected offset of replace_order_message::time_in_force");
static_assert(sizeof(replace_order_message) == 55, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
