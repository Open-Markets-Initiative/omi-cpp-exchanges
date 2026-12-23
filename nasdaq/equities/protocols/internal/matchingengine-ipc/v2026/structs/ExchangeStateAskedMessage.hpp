#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/BusinessDate.hpp"
#include "../types/PreviousDay.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct exchange_state_asked_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::business_date business_date;
    ipc_matchingengine::previous_day previous_day;

    // parse method
    static exchange_state_asked_message* parse(std::byte* buffer) {
        return reinterpret_cast<exchange_state_asked_message*>(buffer);
    }

    // parse method const
    static const exchange_state_asked_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const exchange_state_asked_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(exchange_state_asked_message, timestamp) == 0, "unexpected offset of exchange_state_asked_message::timestamp");
static_assert(offsetof(exchange_state_asked_message, business_date) == 8, "unexpected offset of exchange_state_asked_message::business_date");
static_assert(offsetof(exchange_state_asked_message, previous_day) == 12, "unexpected offset of exchange_state_asked_message::previous_day");
static_assert(sizeof(exchange_state_asked_message) == 16, "unexpected sizeof exchange_state_asked_message");

#pragma pack(pop)
}
