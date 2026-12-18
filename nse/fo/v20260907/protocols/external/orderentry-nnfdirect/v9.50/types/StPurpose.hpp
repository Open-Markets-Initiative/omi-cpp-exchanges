#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// st_purpose
struct st_purpose {

    using type = uint16_t;

    static constexpr type is_corporate_adjusted = type{1} << 3;
    static constexpr type is_this_asset = type{1} << 4;
    static constexpr type pl_allowed = type{1} << 5;
    static constexpr type ex_rejection_allowed = type{1} << 6;
    static constexpr type ex_allowed = type{1} << 7;
    static constexpr type exercise_style = type{1} << 8;
    static constexpr type purpose_reserved_10 = type{1} << 9;
    static constexpr type egm = type{1} << 10;
    static constexpr type agm = type{1} << 11;
    static constexpr type interest = type{1} << 12;
    static constexpr type bonus = type{1} << 13;
    static constexpr type rights = type{1} << 14;
    static constexpr type dividend = type{1} << 15;

    static constexpr const char* name = "st_purpose";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<uint16_t>;
    using storage_type = result_type;

    constexpr st_purpose()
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

    [[nodiscard]] constexpr bool has_is_corporate_adjusted() const { return has(is_corporate_adjusted); }
    [[nodiscard]] constexpr bool has_is_this_asset() const { return has(is_this_asset); }
    [[nodiscard]] constexpr bool has_pl_allowed() const { return has(pl_allowed); }
    [[nodiscard]] constexpr bool has_ex_rejection_allowed() const { return has(ex_rejection_allowed); }
    [[nodiscard]] constexpr bool has_ex_allowed() const { return has(ex_allowed); }
    [[nodiscard]] constexpr bool has_exercise_style() const { return has(exercise_style); }
    [[nodiscard]] constexpr bool has_purpose_reserved_10() const { return has(purpose_reserved_10); }
    [[nodiscard]] constexpr bool has_egm() const { return has(egm); }
    [[nodiscard]] constexpr bool has_agm() const { return has(agm); }
    [[nodiscard]] constexpr bool has_interest() const { return has(interest); }
    [[nodiscard]] constexpr bool has_bonus() const { return has(bonus); }
    [[nodiscard]] constexpr bool has_rights() const { return has(rights); }
    [[nodiscard]] constexpr bool has_dividend() const { return has(dividend); }

    constexpr void set_is_corporate_adjusted(bool v) { set(is_corporate_adjusted, v); }
    constexpr void set_is_this_asset(bool v) { set(is_this_asset, v); }
    constexpr void set_pl_allowed(bool v) { set(pl_allowed, v); }
    constexpr void set_ex_rejection_allowed(bool v) { set(ex_rejection_allowed, v); }
    constexpr void set_ex_allowed(bool v) { set(ex_allowed, v); }
    constexpr void set_exercise_style(bool v) { set(exercise_style, v); }
    constexpr void set_purpose_reserved_10(bool v) { set(purpose_reserved_10, v); }
    constexpr void set_egm(bool v) { set(egm, v); }
    constexpr void set_agm(bool v) { set(agm, v); }
    constexpr void set_interest(bool v) { set(interest, v); }
    constexpr void set_bonus(bool v) { set(bonus, v); }
    constexpr void set_rights(bool v) { set(rights, v); }
    constexpr void set_dividend(bool v) { set(dividend, v); }

  protected:
    type value;
};
}
