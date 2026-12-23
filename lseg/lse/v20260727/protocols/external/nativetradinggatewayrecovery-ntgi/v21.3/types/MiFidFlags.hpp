#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdint>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// mi_fid_flags
struct mi_fid_flags {

    using type = uint8_t;

    static constexpr type dea_flag = type{1} << 0;
    static constexpr type liquidity_provision = type{1} << 1;
    static constexpr type algo = type{1} << 2;

    static constexpr const char* name = "mi_fid_flags";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<uint8_t>;
    using storage_type = result_type;

    constexpr mi_fid_flags()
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

    [[nodiscard]] constexpr bool has_dea_flag() const { return has(dea_flag); }
    [[nodiscard]] constexpr bool has_liquidity_provision() const { return has(liquidity_provision); }
    [[nodiscard]] constexpr bool has_algo() const { return has(algo); }

    constexpr void set_dea_flag(bool v) { set(dea_flag, v); }
    constexpr void set_liquidity_provision(bool v) { set(liquidity_provision, v); }
    constexpr void set_algo(bool v) { set(algo, v); }

  protected:
    type value;
};
}
