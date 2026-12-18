#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/OrderState.hpp"

namespace odx::odxequities::completematchingengineouchgateway::ipc::v2026 {

namespace ipc_completematchingengineouchgateway = ::odx::odxequities::completematchingengineouchgateway::ipc::v2026;

#pragma pack(push, 1)

struct order_accepted_message {

    ipc_completematchingengineouchgateway::timestamp timestamp;
    ipc_completematchingengineouchgateway::order_id order_id;
    ipc_completematchingengineouchgateway::order_state order_state;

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
static_assert(offsetof(order_accepted_message, order_state) == 16, "unexpected offset of order_accepted_message::order_state");
static_assert(sizeof(order_accepted_message) == 17, "unexpected sizeof order_accepted_message");

#pragma pack(pop)
}
