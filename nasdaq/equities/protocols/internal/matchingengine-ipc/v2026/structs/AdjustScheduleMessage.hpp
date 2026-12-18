#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/PhaseChange.hpp"
#include "../types/Due.hpp"
#include "../types/Symbol.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct adjust_schedule_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::phase_change phase_change;
    ipc_matchingengine::due due;
    ipc_matchingengine::symbol symbol;

    // parse method
    static adjust_schedule_message* parse(std::byte* buffer) {
        return reinterpret_cast<adjust_schedule_message*>(buffer);
    }

    // parse method const
    static const adjust_schedule_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const adjust_schedule_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(adjust_schedule_message, timestamp) == 0, "unexpected offset of adjust_schedule_message::timestamp");
static_assert(offsetof(adjust_schedule_message, sequence) == 8, "unexpected offset of adjust_schedule_message::sequence");
static_assert(offsetof(adjust_schedule_message, phase_change) == 16, "unexpected offset of adjust_schedule_message::phase_change");
static_assert(offsetof(adjust_schedule_message, due) == 17, "unexpected offset of adjust_schedule_message::due");
static_assert(offsetof(adjust_schedule_message, symbol) == 21, "unexpected offset of adjust_schedule_message::symbol");
static_assert(sizeof(adjust_schedule_message) == 29, "unexpected sizeof adjust_schedule_message");

#pragma pack(pop)
}
