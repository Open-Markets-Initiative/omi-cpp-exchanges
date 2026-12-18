#pragma once

#include <cstddef>
#include "../types/InstrumentName.hpp"
#include "../types/Symbol.hpp"
#include "../types/ExpiryDate.hpp"
#include "../types/StrikePrice.hpp"
#include "../types/OptionType.hpp"
#include "../types/CaLevel.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

struct contract_desc {

    nnfdirect_orderentry::instrument_name instrument_name;
    nnfdirect_orderentry::symbol symbol;
    nnfdirect_orderentry::expiry_date expiry_date;
    nnfdirect_orderentry::strike_price strike_price;
    nnfdirect_orderentry::option_type option_type;
    nnfdirect_orderentry::ca_level ca_level;

    // parse method
    static contract_desc* parse(std::byte* buffer) {
        return reinterpret_cast<contract_desc*>(buffer);
    }

    // parse method const
    static const contract_desc* parse(const std::byte* buffer) {
        return reinterpret_cast<const contract_desc*>(buffer);
    }
};

// layout verification
static_assert(offsetof(contract_desc, instrument_name) == 0, "unexpected offset of contract_desc::instrument_name");
static_assert(offsetof(contract_desc, symbol) == 6, "unexpected offset of contract_desc::symbol");
static_assert(offsetof(contract_desc, expiry_date) == 16, "unexpected offset of contract_desc::expiry_date");
static_assert(offsetof(contract_desc, strike_price) == 20, "unexpected offset of contract_desc::strike_price");
static_assert(offsetof(contract_desc, option_type) == 24, "unexpected offset of contract_desc::option_type");
static_assert(offsetof(contract_desc, ca_level) == 26, "unexpected offset of contract_desc::ca_level");
static_assert(sizeof(contract_desc) == 28, "unexpected sizeof contract_desc");

#pragma pack(pop)
}
