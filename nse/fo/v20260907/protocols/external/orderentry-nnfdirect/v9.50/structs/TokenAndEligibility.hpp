#pragma once

#include <cstddef>
#include "../types/Token.hpp"
#include "../structs/StSecStatusPerMarket.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct token_and_eligibility {

    nnfdirect_orderentry::token token;
    nnfdirect_orderentry::st_sec_status_per_market st_sec_status_per_market[4];

    // parse method
    static token_and_eligibility* parse(std::byte* buffer) {
        return reinterpret_cast<token_and_eligibility*>(buffer);
    }

    // parse method const
    static const token_and_eligibility* parse(const std::byte* buffer) {
        return reinterpret_cast<const token_and_eligibility*>(buffer);
    }
};

// layout verification
static_assert(offsetof(token_and_eligibility, token) == 0, "unexpected offset of token_and_eligibility::token");
static_assert(offsetof(token_and_eligibility, st_sec_status_per_market) == 4, "unexpected offset of token_and_eligibility::st_sec_status_per_market");
static_assert(sizeof(token_and_eligibility) == 12, "unexpected sizeof token_and_eligibility");

#pragma pack(pop)
}
