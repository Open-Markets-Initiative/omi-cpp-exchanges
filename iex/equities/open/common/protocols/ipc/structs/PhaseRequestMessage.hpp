#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Board.hpp"
#include "../types/Symbol.hpp"
#include "../types/PhaseChange.hpp"
#include "../types/Reason.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::iex::iexequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct phase_request_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::board board;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::phase_change phase_change;
    ipc_matchingengine::reason reason;

    // parse method
    static phase_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<phase_request_message*>(buffer);
    }

    // parse method const
    static const phase_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const phase_request_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(phase_request_message, timestamp) == 0, "unexpected offset of phase_request_message::timestamp");
static_assert(offsetof(phase_request_message, sequence) == 8, "unexpected offset of phase_request_message::sequence");
static_assert(offsetof(phase_request_message, board) == 16, "unexpected offset of phase_request_message::board");
static_assert(offsetof(phase_request_message, symbol) == 17, "unexpected offset of phase_request_message::symbol");
static_assert(offsetof(phase_request_message, phase_change) == 25, "unexpected offset of phase_request_message::phase_change");
static_assert(offsetof(phase_request_message, reason) == 26, "unexpected offset of phase_request_message::reason");
static_assert(sizeof(phase_request_message) == 30, "unexpected sizeof phase_request_message");

#pragma pack(pop)
}
