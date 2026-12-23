#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/BusinessDate.hpp"
#include "../types/ExchangeStatePart.hpp"
#include "../types/ExchangeStateCount.hpp"
#include "../types/ExchangeStateChecksum.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct exchange_state_end_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::business_date business_date;
    ipc_matchingengine::exchange_state_part exchange_state_part;
    ipc_matchingengine::exchange_state_count exchange_state_count;
    ipc_matchingengine::exchange_state_checksum exchange_state_checksum;

    // parse method
    static exchange_state_end_message* parse(std::byte* buffer) {
        return reinterpret_cast<exchange_state_end_message*>(buffer);
    }

    // parse method const
    static const exchange_state_end_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const exchange_state_end_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(exchange_state_end_message, timestamp) == 0, "unexpected offset of exchange_state_end_message::timestamp");
static_assert(offsetof(exchange_state_end_message, sequence) == 8, "unexpected offset of exchange_state_end_message::sequence");
static_assert(offsetof(exchange_state_end_message, business_date) == 16, "unexpected offset of exchange_state_end_message::business_date");
static_assert(offsetof(exchange_state_end_message, exchange_state_part) == 20, "unexpected offset of exchange_state_end_message::exchange_state_part");
static_assert(offsetof(exchange_state_end_message, exchange_state_count) == 52, "unexpected offset of exchange_state_end_message::exchange_state_count");
static_assert(offsetof(exchange_state_end_message, exchange_state_checksum) == 56, "unexpected offset of exchange_state_end_message::exchange_state_checksum");
static_assert(sizeof(exchange_state_end_message) == 64, "unexpected sizeof exchange_state_end_message");

#pragma pack(pop)
}
