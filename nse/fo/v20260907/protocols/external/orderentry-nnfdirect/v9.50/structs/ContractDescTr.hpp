#pragma once

#include <cstddef>
#include "../types/InstrumentName.hpp"
#include "../types/Symbol.hpp"
#include "../types/ExpiryDate.hpp"
#include "../types/StrikePrice.hpp"
#include "../types/OptionType.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct contract_desc_tr {

    nnfdirect_orderentry::instrument_name instrument_name;
    nnfdirect_orderentry::symbol symbol;
    nnfdirect_orderentry::expiry_date expiry_date;
    nnfdirect_orderentry::strike_price strike_price;
    nnfdirect_orderentry::option_type option_type;

    // parse method
    static contract_desc_tr* parse(std::byte* buffer) {
        return reinterpret_cast<contract_desc_tr*>(buffer);
    }

    // parse method const
    static const contract_desc_tr* parse(const std::byte* buffer) {
        return reinterpret_cast<const contract_desc_tr*>(buffer);
    }
};

// layout verification
static_assert(offsetof(contract_desc_tr, instrument_name) == 0, "unexpected offset of contract_desc_tr::instrument_name");
static_assert(offsetof(contract_desc_tr, symbol) == 6, "unexpected offset of contract_desc_tr::symbol");
static_assert(offsetof(contract_desc_tr, expiry_date) == 16, "unexpected offset of contract_desc_tr::expiry_date");
static_assert(offsetof(contract_desc_tr, strike_price) == 20, "unexpected offset of contract_desc_tr::strike_price");
static_assert(offsetof(contract_desc_tr, option_type) == 24, "unexpected offset of contract_desc_tr::option_type");
static_assert(sizeof(contract_desc_tr) == 26, "unexpected sizeof contract_desc_tr");

#pragma pack(pop)
}
