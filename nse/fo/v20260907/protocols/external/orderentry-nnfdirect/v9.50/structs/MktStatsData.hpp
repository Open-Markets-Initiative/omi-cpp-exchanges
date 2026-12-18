#pragma once

#include <cstddef>
#include "../structs/ContractDesc.hpp"
#include "../types/MarketType.hpp"
#include "../types/OpenPrice.hpp"
#include "../types/HighPrice.hpp"
#include "../types/LowPrice.hpp"
#include "../types/ClosingPrice.hpp"
#include "../types/TotalQuantityTradedLong.hpp"
#include "../types/TotalValueTraded.hpp"
#include "../types/PreviousClosePrice.hpp"
#include "../types/OpenInterestLong.hpp"
#include "../types/ChgOpenInterest.hpp"
#include "../types/Indicator.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct mkt_stats_data {

    nnfdirect_orderentry::contract_desc contract_desc;
    nnfdirect_orderentry::market_type market_type;
    nnfdirect_orderentry::open_price open_price;
    nnfdirect_orderentry::high_price high_price;
    nnfdirect_orderentry::low_price low_price;
    nnfdirect_orderentry::closing_price closing_price;
    nnfdirect_orderentry::total_quantity_traded_long total_quantity_traded_long;
    nnfdirect_orderentry::total_value_traded total_value_traded;
    nnfdirect_orderentry::previous_close_price previous_close_price;
    nnfdirect_orderentry::open_interest_long open_interest_long;
    nnfdirect_orderentry::chg_open_interest chg_open_interest;
    nnfdirect_orderentry::indicator indicator;

    // parse method
    static mkt_stats_data* parse(std::byte* buffer) {
        return reinterpret_cast<mkt_stats_data*>(buffer);
    }

    // parse method const
    static const mkt_stats_data* parse(const std::byte* buffer) {
        return reinterpret_cast<const mkt_stats_data*>(buffer);
    }
};

// layout verification
static_assert(offsetof(mkt_stats_data, contract_desc) == 0, "unexpected offset of mkt_stats_data::contract_desc");
static_assert(offsetof(mkt_stats_data, market_type) == 28, "unexpected offset of mkt_stats_data::market_type");
static_assert(offsetof(mkt_stats_data, open_price) == 30, "unexpected offset of mkt_stats_data::open_price");
static_assert(offsetof(mkt_stats_data, high_price) == 34, "unexpected offset of mkt_stats_data::high_price");
static_assert(offsetof(mkt_stats_data, low_price) == 38, "unexpected offset of mkt_stats_data::low_price");
static_assert(offsetof(mkt_stats_data, closing_price) == 42, "unexpected offset of mkt_stats_data::closing_price");
static_assert(offsetof(mkt_stats_data, total_quantity_traded_long) == 46, "unexpected offset of mkt_stats_data::total_quantity_traded_long");
static_assert(offsetof(mkt_stats_data, total_value_traded) == 54, "unexpected offset of mkt_stats_data::total_value_traded");
static_assert(offsetof(mkt_stats_data, previous_close_price) == 62, "unexpected offset of mkt_stats_data::previous_close_price");
static_assert(offsetof(mkt_stats_data, open_interest_long) == 66, "unexpected offset of mkt_stats_data::open_interest_long");
static_assert(offsetof(mkt_stats_data, chg_open_interest) == 74, "unexpected offset of mkt_stats_data::chg_open_interest");
static_assert(offsetof(mkt_stats_data, indicator) == 82, "unexpected offset of mkt_stats_data::indicator");
static_assert(sizeof(mkt_stats_data) == 86, "unexpected sizeof mkt_stats_data");

#pragma pack(pop)
}
