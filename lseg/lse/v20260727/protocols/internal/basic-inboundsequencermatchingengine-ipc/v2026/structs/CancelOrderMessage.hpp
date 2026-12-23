#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"

namespace lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026 {

namespace ipc_basic_v20260727_inboundsequencermatchingengine = ::lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct cancel_order_message {

    ipc_basic_v20260727_inboundsequencermatchingengine::timestamp timestamp;
    ipc_basic_v20260727_inboundsequencermatchingengine::sequence sequence;
    ipc_basic_v20260727_inboundsequencermatchingengine::order_id order_id;

    // parse method
    static cancel_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<cancel_order_message*>(buffer);
    }

    // parse method const
    static const cancel_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const cancel_order_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(cancel_order_message, timestamp) == 0, "unexpected offset of cancel_order_message::timestamp");
static_assert(offsetof(cancel_order_message, sequence) == 8, "unexpected offset of cancel_order_message::sequence");
static_assert(offsetof(cancel_order_message, order_id) == 16, "unexpected offset of cancel_order_message::order_id");
static_assert(sizeof(cancel_order_message) == 24, "unexpected sizeof cancel_order_message");

#pragma pack(pop)
}
