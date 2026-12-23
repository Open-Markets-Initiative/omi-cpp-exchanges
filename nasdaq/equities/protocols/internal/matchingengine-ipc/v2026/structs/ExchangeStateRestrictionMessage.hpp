#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/ExchangeStatePart.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct exchange_state_restriction_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::exchange_state_part exchange_state_part;

    // parse method
    static exchange_state_restriction_message* parse(std::byte* buffer) {
        return reinterpret_cast<exchange_state_restriction_message*>(buffer);
    }

    // parse method const
    static const exchange_state_restriction_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const exchange_state_restriction_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(exchange_state_restriction_message, timestamp) == 0, "unexpected offset of exchange_state_restriction_message::timestamp");
static_assert(offsetof(exchange_state_restriction_message, sequence) == 8, "unexpected offset of exchange_state_restriction_message::sequence");
static_assert(offsetof(exchange_state_restriction_message, symbol) == 16, "unexpected offset of exchange_state_restriction_message::symbol");
static_assert(offsetof(exchange_state_restriction_message, exchange_state_part) == 24, "unexpected offset of exchange_state_restriction_message::exchange_state_part");
static_assert(sizeof(exchange_state_restriction_message) == 56, "unexpected sizeof exchange_state_restriction_message");

#pragma pack(pop)
}
