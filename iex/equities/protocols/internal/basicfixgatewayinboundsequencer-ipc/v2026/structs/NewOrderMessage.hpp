#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/OrderType.hpp"
#include "../types/TimeInForce.hpp"

namespace iex::iexequities::basicfixgatewayinboundsequencer::ipc::v2026 {

namespace ipc_basicfixgatewayinboundsequencer = ::iex::iexequities::basicfixgatewayinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct new_order_message {

    ipc_basicfixgatewayinboundsequencer::timestamp timestamp;
    ipc_basicfixgatewayinboundsequencer::sequence sequence;
    ipc_basicfixgatewayinboundsequencer::order_id order_id;
    ipc_basicfixgatewayinboundsequencer::symbol symbol;
    ipc_basicfixgatewayinboundsequencer::side side;
    ipc_basicfixgatewayinboundsequencer::price price;
    ipc_basicfixgatewayinboundsequencer::quantity quantity;
    ipc_basicfixgatewayinboundsequencer::order_type order_type;
    ipc_basicfixgatewayinboundsequencer::time_in_force time_in_force;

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
static_assert(offsetof(new_order_message, symbol) == 24, "unexpected offset of new_order_message::symbol");
static_assert(offsetof(new_order_message, side) == 32, "unexpected offset of new_order_message::side");
static_assert(offsetof(new_order_message, price) == 33, "unexpected offset of new_order_message::price");
static_assert(offsetof(new_order_message, quantity) == 41, "unexpected offset of new_order_message::quantity");
static_assert(offsetof(new_order_message, order_type) == 45, "unexpected offset of new_order_message::order_type");
static_assert(offsetof(new_order_message, time_in_force) == 46, "unexpected offset of new_order_message::time_in_force");
static_assert(sizeof(new_order_message) == 47, "unexpected sizeof new_order_message");

#pragma pack(pop)
}
