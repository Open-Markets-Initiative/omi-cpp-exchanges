#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

// market_session
struct market_session {

    enum class enum_type : char {
        premarket_hours = 'P',
        regular_market_hours = 'R',
        postmarket_hours = 'A',
        outside_system_hours = 'C'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Outside System Hours", enum_type::outside_system_hours},
        {"Postmarket Hours", enum_type::postmarket_hours},
        {"Premarket Hours", enum_type::premarket_hours},
        {"Regular Market Hours", enum_type::regular_market_hours}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::premarket_hours: return "Premarket Hours";
            case enum_type::regular_market_hours: return "Regular Market Hours";
            case enum_type::postmarket_hours: return "Postmarket Hours";
            case enum_type::outside_system_hours: return "Outside System Hours";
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

    static constexpr const char* name = "market_session";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<market_session::enum_type>;
    using storage_type = result_type;

    constexpr market_session()
     : value{ enum_type{} } {}

    constexpr market_session(enum_type v)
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
            set(enum_type::outside_system_hours);
    }

  protected:
    enum_type value;
};
}
