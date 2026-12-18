#pragma once

#include <cstddef>
#include "../types/Status.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct st_sec_status_per_market {

    nnfdirect_orderentry::status status;

    // parse method
    static st_sec_status_per_market* parse(std::byte* buffer) {
        return reinterpret_cast<st_sec_status_per_market*>(buffer);
    }

    // parse method const
    static const st_sec_status_per_market* parse(const std::byte* buffer) {
        return reinterpret_cast<const st_sec_status_per_market*>(buffer);
    }
};

// layout verification
static_assert(offsetof(st_sec_status_per_market, status) == 0, "unexpected offset of st_sec_status_per_market::status");
static_assert(sizeof(st_sec_status_per_market) == 2, "unexpected sizeof st_sec_status_per_market");

#pragma pack(pop)
}
