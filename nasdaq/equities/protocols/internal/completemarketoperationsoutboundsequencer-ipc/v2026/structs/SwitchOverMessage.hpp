#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Engine.hpp"

namespace nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026 {

namespace ipc_completemarketoperationsoutboundsequencer = ::nasdaq::nsmequities::completemarketoperationsoutboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct switch_over_message {

    ipc_completemarketoperationsoutboundsequencer::timestamp timestamp;
    ipc_completemarketoperationsoutboundsequencer::engine engine;

    // parse method
    static switch_over_message* parse(std::byte* buffer) {
        return reinterpret_cast<switch_over_message*>(buffer);
    }

    // parse method const
    static const switch_over_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const switch_over_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(switch_over_message, timestamp) == 0, "unexpected offset of switch_over_message::timestamp");
static_assert(offsetof(switch_over_message, engine) == 8, "unexpected offset of switch_over_message::engine");
static_assert(sizeof(switch_over_message) == 9, "unexpected sizeof switch_over_message");

#pragma pack(pop)
}
