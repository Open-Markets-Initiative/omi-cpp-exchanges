#pragma once

#include <cstddef>
#include "../types/InstrumentName.hpp"
#include "../types/Symbol.hpp"
#include "../types/Series.hpp"
#include "../types/ExpiryDate.hpp"
#include "../types/StrikePrice.hpp"
#include "../types/OptionType.hpp"
#include "../types/CaLevel.hpp"

namespace nseindia::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nseindia::nsefo::orderentry::nnf::v9_50;

#pragma pack(push, 1)

struct sec_info {

    nnf_orderentry::instrument_name instrument_name;
    nnf_orderentry::symbol symbol;
    nnf_orderentry::series series;
    nnf_orderentry::expiry_date expiry_date;
    nnf_orderentry::strike_price strike_price;
    nnf_orderentry::option_type option_type;
    nnf_orderentry::ca_level ca_level;

    // parse method
    static sec_info* parse(std::byte* buffer) {
        return reinterpret_cast<sec_info*>(buffer);
    }

    // parse method const
    static const sec_info* parse(const std::byte* buffer) {
        return reinterpret_cast<const sec_info*>(buffer);
    }
};

// layout verification
static_assert(offsetof(sec_info, instrument_name) == 0, "unexpected offset of sec_info::instrument_name");
static_assert(offsetof(sec_info, symbol) == 6, "unexpected offset of sec_info::symbol");
static_assert(offsetof(sec_info, series) == 16, "unexpected offset of sec_info::series");
static_assert(offsetof(sec_info, expiry_date) == 18, "unexpected offset of sec_info::expiry_date");
static_assert(offsetof(sec_info, strike_price) == 22, "unexpected offset of sec_info::strike_price");
static_assert(offsetof(sec_info, option_type) == 26, "unexpected offset of sec_info::option_type");
static_assert(offsetof(sec_info, ca_level) == 28, "unexpected offset of sec_info::ca_level");
static_assert(sizeof(sec_info) == 30, "unexpected sizeof sec_info");

#pragma pack(pop)
}
