#pragma once

#include <cstddef>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// reference_price_amount
struct reference_price_amount {

    static constexpr const char* name = "reference_price_amount";
    static constexpr std::size_t size = 4;
    static constexpr bool is_optional = false;
    static constexpr int exponent = -2;

    using result_type = required<std::int32_t>;
    using storage_type = result_type;

    constexpr reference_price_amount()
     : value{ 0 } {}

    constexpr reference_price_amount(std::int32_t v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(std::int32_t v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    std::int32_t value;
};
}
