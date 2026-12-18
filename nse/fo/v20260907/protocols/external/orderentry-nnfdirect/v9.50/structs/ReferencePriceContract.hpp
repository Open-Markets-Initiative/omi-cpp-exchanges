#pragma once

#include <cstddef>
#include "../types/ReferencePriceInstrumentName.hpp"
#include "../types/ReferencePriceSymbol.hpp"
#include "../types/ReferencePriceSeries.hpp"
#include "../types/ReferencePriceExpiryDate.hpp"
#include "../types/ReferencePriceStrikePrice.hpp"
#include "../types/ReferencePriceOptionType.hpp"
#include "../types/ReferencePriceCaLevel.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct reference_price_contract {

    nnfdirect_orderentry::reference_price_instrument_name reference_price_instrument_name;
    nnfdirect_orderentry::reference_price_symbol reference_price_symbol;
    nnfdirect_orderentry::reference_price_series reference_price_series;
    nnfdirect_orderentry::reference_price_expiry_date reference_price_expiry_date;
    nnfdirect_orderentry::reference_price_strike_price reference_price_strike_price;
    nnfdirect_orderentry::reference_price_option_type reference_price_option_type;
    nnfdirect_orderentry::reference_price_ca_level reference_price_ca_level;

    // parse method
    static reference_price_contract* parse(std::byte* buffer) {
        return reinterpret_cast<reference_price_contract*>(buffer);
    }

    // parse method const
    static const reference_price_contract* parse(const std::byte* buffer) {
        return reinterpret_cast<const reference_price_contract*>(buffer);
    }
};

// layout verification
static_assert(offsetof(reference_price_contract, reference_price_instrument_name) == 0, "unexpected offset of reference_price_contract::reference_price_instrument_name");
static_assert(offsetof(reference_price_contract, reference_price_symbol) == 6, "unexpected offset of reference_price_contract::reference_price_symbol");
static_assert(offsetof(reference_price_contract, reference_price_series) == 16, "unexpected offset of reference_price_contract::reference_price_series");
static_assert(offsetof(reference_price_contract, reference_price_expiry_date) == 18, "unexpected offset of reference_price_contract::reference_price_expiry_date");
static_assert(offsetof(reference_price_contract, reference_price_strike_price) == 22, "unexpected offset of reference_price_contract::reference_price_strike_price");
static_assert(offsetof(reference_price_contract, reference_price_option_type) == 26, "unexpected offset of reference_price_contract::reference_price_option_type");
static_assert(offsetof(reference_price_contract, reference_price_ca_level) == 28, "unexpected offset of reference_price_contract::reference_price_ca_level");
static_assert(sizeof(reference_price_contract) == 30, "unexpected sizeof reference_price_contract");

#pragma pack(pop)
}
