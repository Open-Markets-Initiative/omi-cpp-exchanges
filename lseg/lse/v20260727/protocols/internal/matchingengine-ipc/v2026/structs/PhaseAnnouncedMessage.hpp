#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Announcement.hpp"
#include "../types/PhaseEnd.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::lseg::lse::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct phase_announced_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::instrument_id instrument_id;
    ipc_matchingengine::announcement announcement;
    ipc_matchingengine::phase_end phase_end;

    // parse method
    static phase_announced_message* parse(std::byte* buffer) {
        return reinterpret_cast<phase_announced_message*>(buffer);
    }

    // parse method const
    static const phase_announced_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const phase_announced_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(phase_announced_message, timestamp) == 0, "unexpected offset of phase_announced_message::timestamp");
static_assert(offsetof(phase_announced_message, instrument_id) == 8, "unexpected offset of phase_announced_message::instrument_id");
static_assert(offsetof(phase_announced_message, announcement) == 12, "unexpected offset of phase_announced_message::announcement");
static_assert(offsetof(phase_announced_message, phase_end) == 13, "unexpected offset of phase_announced_message::phase_end");
static_assert(sizeof(phase_announced_message) == 21, "unexpected sizeof phase_announced_message");

#pragma pack(pop)
}
