#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/BusinessDate.hpp"
#include "../types/ExchangeStatePart.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct exchange_state_start_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::business_date business_date;
    ipc_matchingengine::exchange_state_part exchange_state_part;

    // parse method
    static exchange_state_start_message* parse(std::byte* buffer) {
        return reinterpret_cast<exchange_state_start_message*>(buffer);
    }

    // parse method const
    static const exchange_state_start_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const exchange_state_start_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(exchange_state_start_message, timestamp) == 0, "unexpected offset of exchange_state_start_message::timestamp");
static_assert(offsetof(exchange_state_start_message, sequence) == 8, "unexpected offset of exchange_state_start_message::sequence");
static_assert(offsetof(exchange_state_start_message, business_date) == 16, "unexpected offset of exchange_state_start_message::business_date");
static_assert(offsetof(exchange_state_start_message, exchange_state_part) == 20, "unexpected offset of exchange_state_start_message::exchange_state_part");
static_assert(sizeof(exchange_state_start_message) == 52, "unexpected sizeof exchange_state_start_message");

#pragma pack(pop)
}
