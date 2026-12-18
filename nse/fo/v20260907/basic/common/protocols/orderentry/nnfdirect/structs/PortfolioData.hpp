#pragma once

#include <cstddef>
#include "../types/Portfolio.hpp"
#include "../types/Token.hpp"
#include "../types/LastUpdateDtTime.hpp"
#include "../types/DeleteFlag.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

struct portfolio_data {

    nnfdirect_orderentry::portfolio portfolio;
    nnfdirect_orderentry::token token;
    nnfdirect_orderentry::last_update_dt_time last_update_dt_time;
    nnfdirect_orderentry::delete_flag delete_flag;

    // parse method
    static portfolio_data* parse(std::byte* buffer) {
        return reinterpret_cast<portfolio_data*>(buffer);
    }

    // parse method const
    static const portfolio_data* parse(const std::byte* buffer) {
        return reinterpret_cast<const portfolio_data*>(buffer);
    }
};

// layout verification
static_assert(offsetof(portfolio_data, portfolio) == 0, "unexpected offset of portfolio_data::portfolio");
static_assert(offsetof(portfolio_data, token) == 10, "unexpected offset of portfolio_data::token");
static_assert(offsetof(portfolio_data, last_update_dt_time) == 14, "unexpected offset of portfolio_data::last_update_dt_time");
static_assert(offsetof(portfolio_data, delete_flag) == 18, "unexpected offset of portfolio_data::delete_flag");
static_assert(sizeof(portfolio_data) == 19, "unexpected sizeof portfolio_data");

#pragma pack(pop)
}
