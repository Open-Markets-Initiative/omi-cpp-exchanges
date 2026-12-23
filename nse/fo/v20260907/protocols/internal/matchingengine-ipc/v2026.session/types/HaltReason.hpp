#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// halt_reason
struct halt_reason {

    enum class enum_type : char {
        underlying_suspended = 'U',
        investor_protection = 'I',
        orderly_market = 'O',
        unstated = '-'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Investor Protection", enum_type::investor_protection},
        {"Orderly Market", enum_type::orderly_market},
        {"Underlying Suspended", enum_type::underlying_suspended},
        {"Unstated", enum_type::unstated}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::underlying_suspended: return "Underlying Suspended";
            case enum_type::investor_protection: return "Investor Protection";
            case enum_type::orderly_market: return "Orderly Market";
            case enum_type::unstated: return "Unstated";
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

    static constexpr const char* name = "halt_reason";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<halt_reason::enum_type>;
    using storage_type = result_type;

    constexpr halt_reason()
     : value{ enum_type{} } {}

    constexpr halt_reason(enum_type v)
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
            set(enum_type::unstated);
    }

  protected:
    enum_type value;
};
}
