#pragma once

#include "../../text.hpp"
#include <cstdint>
#include <optional>

namespace sim::deepplus::book {

// the internal order representation, generated from the book definition

using Key = ::book::text<8>;
using OrderId = std::uint64_t;
using Price = std::int64_t;  // fixed point, exponent -4
using Quantity = std::uint64_t;
enum class Side : std::uint8_t { Bid, Ask };

// the fixed-point exponent of the internal price, the same for every instrument
inline constexpr int price_exponent = -4;

// Exact integer power of ten — the price scale is fixed point, never floating.
constexpr Price pow10(int places) {
    Price value = 1;
    while (places-- > 0) { value *= 10; }
    return value;
}

// what lifts a wire mantissa at `decimals` places to the internal scale, exactly
constexpr Price price_scale(int decimals) {
    return pow10(-price_exponent - decimals);
}

// an optional wire mantissa lifted to the internal price; a market order's empty one stays empty
template <typename Mantissa>
inline std::optional<Price> price_of(std::optional<Mantissa> mantissa, Price multiplier) {
    return mantissa ? std::optional<Price>(static_cast<Price>(*mantissa) * multiplier) : std::nullopt;
}

// canonical price -> floating price, where a record column is written: a division by the exact power of ten is correctly rounded
constexpr double decimal(Price price) { return static_cast<double>(price) / 1e4; }
inline std::optional<double> decimal(std::optional<Price> price) {
    return price ? std::optional<double>(decimal(*price)) : std::nullopt;
}

}
