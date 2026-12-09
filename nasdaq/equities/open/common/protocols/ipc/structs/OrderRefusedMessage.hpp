#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/RefusalReason.hpp"

namespace nasdaq::nsmequities::openmatchingengine::ipc::v2026 {

namespace ipc_openmatchingengine = ::nasdaq::nsmequities::openmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct order_refused_message {

    ipc_openmatchingengine::timestamp timestamp;
    ipc_openmatchingengine::order_id order_id;
    ipc_openmatchingengine::symbol symbol;
    ipc_openmatchingengine::refusal_reason refusal_reason;

    // parse method
    static order_refused_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_refused_message*>(buffer);
    }

    // parse method const
    static const order_refused_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_refused_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_refused_message, timestamp) == 0, "unexpected offset of order_refused_message::timestamp");
static_assert(offsetof(order_refused_message, order_id) == 8, "unexpected offset of order_refused_message::order_id");
static_assert(offsetof(order_refused_message, symbol) == 16, "unexpected offset of order_refused_message::symbol");
static_assert(offsetof(order_refused_message, refusal_reason) == 24, "unexpected offset of order_refused_message::refusal_reason");
static_assert(sizeof(order_refused_message) == 25, "unexpected sizeof order_refused_message");

#pragma pack(pop)
}
