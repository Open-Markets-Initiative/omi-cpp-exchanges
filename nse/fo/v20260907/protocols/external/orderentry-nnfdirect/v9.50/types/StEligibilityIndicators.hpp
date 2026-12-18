#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// st_eligibility_indicators
struct st_eligibility_indicators {

    using type = uint16_t;

    static constexpr type minimum_fill = type{1} << 13;
    static constexpr type aon = type{1} << 14;
    static constexpr type participate_in_market_index = type{1} << 15;

    static constexpr const char* name = "st_eligibility_indicators";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<uint16_t>;
    using storage_type = result_type;

    constexpr st_eligibility_indicators()
     : value{ 0 } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(uint16_t v) {
        value = v;
    }

    constexpr void set(result_type v) {
        if (v.has_value())
            set(v.value());
        else
            set(type{0});
    }

    [[nodiscard]] constexpr bool has(type bit) const { return (static_cast<type>(__builtin_bswap16(value)) & bit) != 0; }
    constexpr void set(type bit, bool enabled) { type held = static_cast<type>(__builtin_bswap16(value)); if (enabled) held |= bit; else held &= static_cast<type>(~bit); value = static_cast<type>(__builtin_bswap16(held)); }

    [[nodiscard]] constexpr bool has_minimum_fill() const { return has(minimum_fill); }
    [[nodiscard]] constexpr bool has_aon() const { return has(aon); }
    [[nodiscard]] constexpr bool has_participate_in_market_index() const { return has(participate_in_market_index); }

    constexpr void set_minimum_fill(bool v) { set(minimum_fill, v); }
    constexpr void set_aon(bool v) { set(aon, v); }
    constexpr void set_participate_in_market_index(bool v) { set(participate_in_market_index, v); }

  protected:
    type value;
};
}
