#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// st_bcast_destination
struct st_bcast_destination {

    using type = uint16_t;

    static constexpr type journalling_required = type{1} << 12;
    static constexpr type tandem = type{1} << 13;
    static constexpr type control_work_station = type{1} << 14;
    static constexpr type trader_work_station = type{1} << 15;

    static constexpr const char* name = "st_bcast_destination";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<uint16_t>;
    using storage_type = result_type;

    constexpr st_bcast_destination()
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

    [[nodiscard]] constexpr bool has_journalling_required() const { return has(journalling_required); }
    [[nodiscard]] constexpr bool has_tandem() const { return has(tandem); }
    [[nodiscard]] constexpr bool has_control_work_station() const { return has(control_work_station); }
    [[nodiscard]] constexpr bool has_trader_work_station() const { return has(trader_work_station); }

    constexpr void set_journalling_required(bool v) { set(journalling_required, v); }
    constexpr void set_tandem(bool v) { set(tandem, v); }
    constexpr void set_control_work_station(bool v) { set(control_work_station, v); }
    constexpr void set_trader_work_station(bool v) { set(trader_work_station, v); }

  protected:
    type value;
};
}
