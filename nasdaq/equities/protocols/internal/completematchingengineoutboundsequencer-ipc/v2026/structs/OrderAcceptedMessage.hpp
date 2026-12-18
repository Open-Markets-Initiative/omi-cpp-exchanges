#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Price.hpp"
#include "../types/OrderState.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

namespace ipc_completematchingengineoutboundsequencer = ::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct order_accepted_message {

    ipc_completematchingengineoutboundsequencer::timestamp timestamp;
    ipc_completematchingengineoutboundsequencer::order_id order_id;
    ipc_completematchingengineoutboundsequencer::symbol symbol;
    ipc_completematchingengineoutboundsequencer::price price;
    ipc_completematchingengineoutboundsequencer::order_state order_state;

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
static_assert(offsetof(order_accepted_message, symbol) == 16, "unexpected offset of order_accepted_message::symbol");
static_assert(offsetof(order_accepted_message, price) == 24, "unexpected offset of order_accepted_message::price");
static_assert(offsetof(order_accepted_message, order_state) == 32, "unexpected offset of order_accepted_message::order_state");
static_assert(sizeof(order_accepted_message) == 33, "unexpected sizeof order_accepted_message");

#pragma pack(pop)
}
