#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"

namespace nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026 {

namespace ipc_completemarketoperationsoutboundsequencer = ::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct withdraw_orders_message {

    ipc_completemarketoperationsoutboundsequencer::timestamp timestamp;
    ipc_completemarketoperationsoutboundsequencer::sequence sequence;
    ipc_completemarketoperationsoutboundsequencer::order_id order_id;
    ipc_completemarketoperationsoutboundsequencer::symbol symbol;

    // parse method
    static withdraw_orders_message* parse(std::byte* buffer) {
        return reinterpret_cast<withdraw_orders_message*>(buffer);
    }

    // parse method const
    static const withdraw_orders_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const withdraw_orders_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(withdraw_orders_message, timestamp) == 0, "unexpected offset of withdraw_orders_message::timestamp");
static_assert(offsetof(withdraw_orders_message, sequence) == 8, "unexpected offset of withdraw_orders_message::sequence");
static_assert(offsetof(withdraw_orders_message, order_id) == 16, "unexpected offset of withdraw_orders_message::order_id");
static_assert(offsetof(withdraw_orders_message, symbol) == 24, "unexpected offset of withdraw_orders_message::symbol");
static_assert(sizeof(withdraw_orders_message) == 32, "unexpected sizeof withdraw_orders_message");

#pragma pack(pop)
}
