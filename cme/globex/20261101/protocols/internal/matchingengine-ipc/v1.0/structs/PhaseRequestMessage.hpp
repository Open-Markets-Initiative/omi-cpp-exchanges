#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/SecurityGroup.hpp"
#include "../types/TradeDate.hpp"
#include "../types/PhaseChange.hpp"
#include "../types/SegmentEventEnd.hpp"

namespace cme::matchingengine::v0 {

namespace ipc_matchingengine = ::cme::matchingengine::v0;

#pragma pack(push, 1)

struct phase_request_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::security_group security_group;
    ipc_matchingengine::trade_date trade_date;
    ipc_matchingengine::phase_change phase_change;
    ipc_matchingengine::segment_event_end segment_event_end;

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
static_assert(offsetof(phase_request_message, security_group) == 16, "unexpected offset of phase_request_message::security_group");
static_assert(offsetof(phase_request_message, trade_date) == 22, "unexpected offset of phase_request_message::trade_date");
static_assert(offsetof(phase_request_message, phase_change) == 24, "unexpected offset of phase_request_message::phase_change");
static_assert(offsetof(phase_request_message, segment_event_end) == 25, "unexpected offset of phase_request_message::segment_event_end");
static_assert(sizeof(phase_request_message) == 26, "unexpected sizeof phase_request_message");

#pragma pack(pop)
}
