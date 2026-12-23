#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/InstrumentId.hpp"

namespace iex::iexoptions::basicmatchingengine::ipc::v2026 {

namespace ipc_basicmatchingengine = ::iex::iexoptions::basicmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct order_accepted_message {

    ipc_basicmatchingengine::timestamp timestamp;
    ipc_basicmatchingengine::order_id order_id;
    ipc_basicmatchingengine::instrument_id instrument_id;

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
static_assert(offsetof(order_accepted_message, instrument_id) == 16, "unexpected offset of order_accepted_message::instrument_id");
static_assert(sizeof(order_accepted_message) == 20, "unexpected sizeof order_accepted_message");

#pragma pack(pop)
}
