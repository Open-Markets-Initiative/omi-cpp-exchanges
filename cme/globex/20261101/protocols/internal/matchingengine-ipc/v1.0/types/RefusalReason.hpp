#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace cme::matchingengine::v0 {

// refusal_reason
struct refusal_reason {

    enum class enum_type : std::uint16_t {
        invalid_order_qualifier = 1013,
        order_type_not_permitted_for_group = 2311,
        market_closed_or_paused = 1003,
        fix_field_incorrect = 1011
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Fix Field Incorrect", enum_type::fix_field_incorrect},
        {"Invalid Order Qualifier", enum_type::invalid_order_qualifier},
        {"Market Closed Or Paused", enum_type::market_closed_or_paused},
        {"Order Type Not Permitted For Group", enum_type::order_type_not_permitted_for_group}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::invalid_order_qualifier: return "Invalid Order Qualifier";
            case enum_type::order_type_not_permitted_for_group: return "Order Type Not Permitted For Group";
            case enum_type::market_closed_or_paused: return "Market Closed Or Paused";
            case enum_type::fix_field_incorrect: return "Fix Field Incorrect";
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
    static constexpr std::size_t size = 2;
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
            set(enum_type::fix_field_incorrect);
    }

  protected:
    enum_type value;
};
}
