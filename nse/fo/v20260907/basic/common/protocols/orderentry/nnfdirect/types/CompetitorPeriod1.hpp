#pragma once

#include <cstddef>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// competitor_period_1
struct competitor_period_1 {

    static constexpr const char* name = "competitor_period_1";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<std::int16_t>;
    using storage_type = result_type;

    constexpr competitor_period_1()
     : value{ 0 } {}

    competitor_period_1(std::int16_t v)
     : value{ static_cast<std::int16_t>(__builtin_bswap16(v)) } {}

    [[nodiscard]] result_type get() const {
        return result_type{static_cast<std::int16_t>(__builtin_bswap16(value))};
    }

    void set(std::int16_t v) {
        value = __builtin_bswap16(v);
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    std::int16_t value;
};
}
