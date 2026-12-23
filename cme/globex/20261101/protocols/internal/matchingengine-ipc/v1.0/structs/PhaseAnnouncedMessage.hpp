#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/SecurityGroup.hpp"
#include "../types/TradeDate.hpp"
#include "../types/Announcement.hpp"
#include "../types/SegmentEventEnd.hpp"

namespace cme::matchingengine::v0 {

namespace ipc_matchingengine = ::cme::matchingengine::v0;

#pragma pack(push, 1)

struct phase_announced_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::security_group security_group;
    ipc_matchingengine::trade_date trade_date;
    ipc_matchingengine::announcement announcement;
    ipc_matchingengine::segment_event_end segment_event_end;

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
static_assert(offsetof(phase_announced_message, security_group) == 8, "unexpected offset of phase_announced_message::security_group");
static_assert(offsetof(phase_announced_message, trade_date) == 14, "unexpected offset of phase_announced_message::trade_date");
static_assert(offsetof(phase_announced_message, announcement) == 16, "unexpected offset of phase_announced_message::announcement");
static_assert(offsetof(phase_announced_message, segment_event_end) == 17, "unexpected offset of phase_announced_message::segment_event_end");
static_assert(sizeof(phase_announced_message) == 18, "unexpected sizeof phase_announced_message");

#pragma pack(pop)
}
