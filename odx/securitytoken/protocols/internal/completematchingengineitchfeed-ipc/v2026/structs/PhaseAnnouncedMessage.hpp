#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Orderbook.hpp"
#include "../types/Announcement.hpp"
#include "../types/UpperPriceLimit.hpp"
#include "../types/LowerPriceLimit.hpp"

namespace odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026 {

namespace ipc_completematchingengineitchfeed = ::odx::odxsecuritytoken::completematchingengineitchfeed::ipc::v2026;

#pragma pack(push, 1)

struct phase_announced_message {

    ipc_completematchingengineitchfeed::timestamp timestamp;
    ipc_completematchingengineitchfeed::orderbook orderbook;
    ipc_completematchingengineitchfeed::announcement announcement;
    ipc_completematchingengineitchfeed::upper_price_limit upper_price_limit;
    ipc_completematchingengineitchfeed::lower_price_limit lower_price_limit;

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
static_assert(offsetof(phase_announced_message, orderbook) == 8, "unexpected offset of phase_announced_message::orderbook");
static_assert(offsetof(phase_announced_message, announcement) == 12, "unexpected offset of phase_announced_message::announcement");
static_assert(offsetof(phase_announced_message, upper_price_limit) == 13, "unexpected offset of phase_announced_message::upper_price_limit");
static_assert(offsetof(phase_announced_message, lower_price_limit) == 17, "unexpected offset of phase_announced_message::lower_price_limit");
static_assert(sizeof(phase_announced_message) == 21, "unexpected sizeof phase_announced_message");

#pragma pack(pop)
}
