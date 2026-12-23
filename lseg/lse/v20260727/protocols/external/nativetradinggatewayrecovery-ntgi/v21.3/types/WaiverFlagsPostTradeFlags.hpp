#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdint>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// waiver_flags_post_trade_flags
struct waiver_flags_post_trade_flags {

    using type = uint8_t;

    static constexpr type clse = type{1} << 1;
    static constexpr type ilqd = type{1} << 3;
    static constexpr type rfpt = type{1} << 5;

    static constexpr const char* name = "waiver_flags_post_trade_flags";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<uint8_t>;
    using storage_type = result_type;

    constexpr waiver_flags_post_trade_flags()
     : value{ 0 } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(uint8_t v) {
        value = v;
    }

    constexpr void set(result_type v) {
        if (v.has_value())
            set(v.value());
        else
            set(type{0});
    }

    [[nodiscard]] constexpr bool has(type bit) const { return (value & bit) != 0; }
    constexpr void set(type bit, bool enabled) { if (enabled) value |= bit; else value &= static_cast<type>(~bit); }

    [[nodiscard]] constexpr bool has_clse() const { return has(clse); }
    [[nodiscard]] constexpr bool has_ilqd() const { return has(ilqd); }
    [[nodiscard]] constexpr bool has_rfpt() const { return has(rfpt); }

    constexpr void set_clse(bool v) { set(clse, v); }
    constexpr void set_ilqd(bool v) { set(ilqd, v); }
    constexpr void set_rfpt(bool v) { set(rfpt, v); }

  protected:
    type value;
};
}
