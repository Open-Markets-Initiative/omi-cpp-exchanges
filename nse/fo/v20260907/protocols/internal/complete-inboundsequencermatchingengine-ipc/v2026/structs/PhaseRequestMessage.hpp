#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/PhaseChange.hpp"

namespace nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026 {

namespace ipc_complete_v20260907_inboundsequencermatchingengine = ::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct phase_request_message {

    ipc_complete_v20260907_inboundsequencermatchingengine::timestamp timestamp;
    ipc_complete_v20260907_inboundsequencermatchingengine::sequence sequence;
    ipc_complete_v20260907_inboundsequencermatchingengine::phase_change phase_change;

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
static_assert(offsetof(phase_request_message, phase_change) == 16, "unexpected offset of phase_request_message::phase_change");
static_assert(sizeof(phase_request_message) == 17, "unexpected sizeof phase_request_message");

#pragma pack(pop)
}
