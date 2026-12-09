#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace odx::odxequities::matchingengine::ipc::v2026 {

// refusal_reason
struct refusal_reason {

    enum class enum_type : char {
        other = 'O',
        not_allowed = 'R',
        trading_halt = 'H',
        invalid_price = 'X',
        invalid_quantity = 'Z',
        invalid_display_type = 'D'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"Invalid Display Type", enum_type::invalid_display_type},
        {"Invalid Price", enum_type::invalid_price},
        {"Invalid Quantity", enum_type::invalid_quantity},
        {"Not Allowed", enum_type::not_allowed},
        {"Other", enum_type::other},
        {"Trading Halt", enum_type::trading_halt}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::other: return "Other";
            case enum_type::not_allowed: return "Not Allowed";
            case enum_type::trading_halt: return "Trading Halt";
            case enum_type::invalid_price: return "Invalid Price";
            case enum_type::invalid_quantity: return "Invalid Quantity";
            case enum_type::invalid_display_type: return "Invalid Display Type";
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

    static constexpr const char* name = "refusal_reason";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<refusal_reason::enum_type>;
    using storage_type = result_type;

    constexpr refusal_reason()
     : value{ enum_type{} } {}

    constexpr refusal_reason(enum_type v)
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
            set(enum_type::invalid_display_type);
    }

  protected:
    enum_type value;
};
}
