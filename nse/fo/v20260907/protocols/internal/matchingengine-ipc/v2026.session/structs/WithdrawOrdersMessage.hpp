#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

namespace ipc_matchingengine = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

#pragma pack(push, 1)

struct withdraw_orders_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::token token;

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
static_assert(offsetof(withdraw_orders_message, token) == 24, "unexpected offset of withdraw_orders_message::token");
static_assert(sizeof(withdraw_orders_message) == 28, "unexpected sizeof withdraw_orders_message");

#pragma pack(pop)
}
