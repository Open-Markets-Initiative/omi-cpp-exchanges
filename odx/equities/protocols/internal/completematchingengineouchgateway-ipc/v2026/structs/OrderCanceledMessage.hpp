#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/CancelReason.hpp"

namespace odx::odxequities::completematchingengineouchgateway::ipc::v2026 {

namespace ipc_completematchingengineouchgateway = ::odx::odxequities::completematchingengineouchgateway::ipc::v2026;

#pragma pack(push, 1)

struct order_canceled_message {

    ipc_completematchingengineouchgateway::timestamp timestamp;
    ipc_completematchingengineouchgateway::order_id order_id;
    ipc_completematchingengineouchgateway::cancel_reason cancel_reason;

    // parse method
    static order_canceled_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_canceled_message*>(buffer);
    }

    // parse method const
    static const order_canceled_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_canceled_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_canceled_message, timestamp) == 0, "unexpected offset of order_canceled_message::timestamp");
static_assert(offsetof(order_canceled_message, order_id) == 8, "unexpected offset of order_canceled_message::order_id");
static_assert(offsetof(order_canceled_message, cancel_reason) == 16, "unexpected offset of order_canceled_message::cancel_reason");
static_assert(sizeof(order_canceled_message) == 17, "unexpected sizeof order_canceled_message");

#pragma pack(pop)
}
