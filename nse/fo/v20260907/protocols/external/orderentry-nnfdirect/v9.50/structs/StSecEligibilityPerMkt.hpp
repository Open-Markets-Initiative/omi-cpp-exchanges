#pragma once

#include <cstddef>
#include "../types/SecurityEligibilityFlags.hpp"
#include "../types/Filler.hpp"
#include "../types/Status.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct st_sec_eligibility_per_mkt {

    nnfdirect_orderentry::security_eligibility_flags security_eligibility_flags;
    nnfdirect_orderentry::filler filler;
    nnfdirect_orderentry::status status;

    // parse method
    static st_sec_eligibility_per_mkt* parse(std::byte* buffer) {
        return reinterpret_cast<st_sec_eligibility_per_mkt*>(buffer);
    }

    // parse method const
    static const st_sec_eligibility_per_mkt* parse(const std::byte* buffer) {
        return reinterpret_cast<const st_sec_eligibility_per_mkt*>(buffer);
    }
};

// layout verification
static_assert(offsetof(st_sec_eligibility_per_mkt, security_eligibility_flags) == 0, "unexpected offset of st_sec_eligibility_per_mkt::security_eligibility_flags");
static_assert(offsetof(st_sec_eligibility_per_mkt, filler) == 1, "unexpected offset of st_sec_eligibility_per_mkt::filler");
static_assert(offsetof(st_sec_eligibility_per_mkt, status) == 2, "unexpected offset of st_sec_eligibility_per_mkt::status");
static_assert(sizeof(st_sec_eligibility_per_mkt) == 4, "unexpected sizeof st_sec_eligibility_per_mkt");

#pragma pack(pop)
}
