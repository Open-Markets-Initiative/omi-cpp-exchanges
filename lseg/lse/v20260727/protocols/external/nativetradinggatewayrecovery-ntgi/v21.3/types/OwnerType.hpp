#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// owner_type
struct owner_type {

    enum class enum_type : std::uint8_t {
        default_value = 0,
        retail_investor = 1,
        retail_liquidity_provider = 2
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Default", enum_type::default_value},
        {"Retail Investor", enum_type::retail_investor},
        {"Retail Liquidity Provider", enum_type::retail_liquidity_provider}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::default_value: return "Default";
            case enum_type::retail_investor: return "Retail Investor";
            case enum_type::retail_liquidity_provider: return "Retail Liquidity Provider";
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

    static constexpr const char* name = "owner_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<owner_type::enum_type>;
    using storage_type = result_type;

    constexpr owner_type()
     : value{ enum_type{} } {}

    constexpr owner_type(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::retail_liquidity_provider);
    }

  protected:
    enum_type value;
};
}
