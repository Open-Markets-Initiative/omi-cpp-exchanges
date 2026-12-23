#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace cme::ilink3::v9 {

// clearing_trade_price_type
struct clearing_trade_price_type {

    enum class enum_type : std::uint8_t {
        no_value = 255,
        trade_clearingat_execution_price = 0,
        trade_clearingat_alternate_clearing_price = 1
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"No Value", enum_type::no_value},
        {"Trade Clearingat Alternate Clearing Price", enum_type::trade_clearingat_alternate_clearing_price},
        {"Trade Clearingat Execution Price", enum_type::trade_clearingat_execution_price}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::no_value: return "No Value";
            case enum_type::trade_clearingat_execution_price: return "Trade Clearingat Execution Price";
            case enum_type::trade_clearingat_alternate_clearing_price: return "Trade Clearingat Alternate Clearing Price";
            default: return "unknown";
        }
    }

    static constexpr std::optional<enum_type> from_string(std::string_view str) {
        auto it = std::lower_bound(
            from_string_map.begin(),
            from_string_map.end(),
            str,
            [](const auto& pair, std::string_view s) { return pair.first < s; }
        );
        if (it != from_string_map.end() && it->first == str) {
            return it->second;
        }
        return std::nullopt;
    }

    static constexpr const char* name = "clearing_trade_price_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = true;
    static constexpr enum_type null_value = static_cast<enum_type>(255);

    using result_type = std::optional<clearing_trade_price_type::enum_type>;
    using storage_type = result_type;

    constexpr clearing_trade_price_type()
     : value{ static_cast<enum_type>(255) } {}

    constexpr clearing_trade_price_type(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        const enum_type held = value;
        return held == null_value ? std::nullopt : result_type{held};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(null_value);
    }

    constexpr void set_null() {
        set(null_value);
    }

  protected:
    enum_type value;
};
}
