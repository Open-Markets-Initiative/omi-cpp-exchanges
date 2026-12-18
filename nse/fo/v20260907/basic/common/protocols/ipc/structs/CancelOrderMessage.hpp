#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"

namespace nseindia::nsefo::basicmatchingengine::ipc::v2026_basic {

namespace ipc_basicmatchingengine = ::nseindia::nsefo::basicmatchingengine::ipc::v2026_basic;

#pragma pack(push, 1)

struct cancel_order_message {

    ipc_basicmatchingengine::timestamp timestamp;
    ipc_basicmatchingengine::sequence sequence;
    ipc_basicmatchingengine::order_id order_id;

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
