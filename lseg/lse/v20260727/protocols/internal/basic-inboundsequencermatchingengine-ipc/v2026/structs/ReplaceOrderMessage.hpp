#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/OrderType.hpp"

namespace lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026 {

namespace ipc_basic_v20260727_inboundsequencermatchingengine = ::lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_basic_v20260727_inboundsequencermatchingengine::timestamp timestamp;
    ipc_basic_v20260727_inboundsequencermatchingengine::sequence sequence;
    ipc_basic_v20260727_inboundsequencermatchingengine::order_id order_id;
    ipc_basic_v20260727_inboundsequencermatchingengine::replacement_id replacement_id;
    ipc_basic_v20260727_inboundsequencermatchingengine::instrument_id instrument_id;
    ipc_basic_v20260727_inboundsequencermatchingengine::side side;
    ipc_basic_v20260727_inboundsequencermatchingengine::price price;
    ipc_basic_v20260727_inboundsequencermatchingengine::quantity quantity;
    ipc_basic_v20260727_inboundsequencermatchingengine::time_in_force time_in_force;
    ipc_basic_v20260727_inboundsequencermatchingengine::order_type order_type;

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
static_assert(offsetof(replace_order_message, instrument_id) == 32, "unexpected offset of replace_order_message::instrument_id");
static_assert(offsetof(replace_order_message, side) == 36, "unexpected offset of replace_order_message::side");
static_assert(offsetof(replace_order_message, price) == 37, "unexpected offset of replace_order_message::price");
static_assert(offsetof(replace_order_message, quantity) == 45, "unexpected offset of replace_order_message::quantity");
static_assert(offsetof(replace_order_message, time_in_force) == 49, "unexpected offset of replace_order_message::time_in_force");
static_assert(offsetof(replace_order_message, order_type) == 50, "unexpected offset of replace_order_message::order_type");
static_assert(sizeof(replace_order_message) == 51, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
