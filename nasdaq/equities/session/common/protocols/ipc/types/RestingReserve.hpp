#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nasdaq::nsmequities::sessionmatchingengine::ipc::v2026 {

// resting_reserve
struct resting_reserve {

    enum class enum_type : char {
        unreserved = 'N',
        reserved = 'Y'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 2> from_string_map = {{
        {"Reserved", enum_type::reserved},
        {"Unreserved", enum_type::unreserved}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::unreserved: return "Unreserved";
            case enum_type::reserved: return "Reserved";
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

    static constexpr const char* name = "resting_reserve";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<resting_reserve::enum_type>;
    using storage_type = result_type;

    constexpr resting_reserve()
     : value{ enum_type{} } {}

    constexpr resting_reserve(enum_type v)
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
            set(enum_type::reserved);
    }

  protected:
    enum_type value;
};
}
