#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/PhaseChange.hpp"
#include "../types/Reason.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::nasdaq::nsmequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct make_change_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::phase_change phase_change;
    ipc_matchingengine::reason reason;

    // parse method
    static make_change_message* parse(std::byte* buffer) {
        return reinterpret_cast<make_change_message*>(buffer);
    }

    // parse method const
    static const make_change_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const make_change_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(make_change_message, timestamp) == 0, "unexpected offset of make_change_message::timestamp");
static_assert(offsetof(make_change_message, sequence) == 8, "unexpected offset of make_change_message::sequence");
static_assert(offsetof(make_change_message, symbol) == 16, "unexpected offset of make_change_message::symbol");
static_assert(offsetof(make_change_message, phase_change) == 24, "unexpected offset of make_change_message::phase_change");
static_assert(offsetof(make_change_message, reason) == 25, "unexpected offset of make_change_message::reason");
static_assert(sizeof(make_change_message) == 29, "unexpected sizeof make_change_message");

#pragma pack(pop)
}
