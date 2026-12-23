#pragma once

#include <cstddef>
#include "../types/Seconds.hpp"
#include "../types/Nanoseconds.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

struct transact_time {

    ntgi_nativetradinggatewayrecovery::seconds seconds;
    ntgi_nativetradinggatewayrecovery::nanoseconds nanoseconds;

    // parse method
    static transact_time* parse(std::byte* buffer) {
        return reinterpret_cast<transact_time*>(buffer);
    }

    // parse method const
    static const transact_time* parse(const std::byte* buffer) {
        return reinterpret_cast<const transact_time*>(buffer);
    }
};

// layout verification
static_assert(offsetof(transact_time, seconds) == 0, "unexpected offset of transact_time::seconds");
static_assert(offsetof(transact_time, nanoseconds) == 4, "unexpected offset of transact_time::nanoseconds");
static_assert(sizeof(transact_time) == 8, "unexpected sizeof transact_time");

#pragma pack(pop)
}
