#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// cancel_refusal_reason
struct cancel_refusal_reason {

    enum class enum_type : char {
        not_allowed = 'R',
        market_not_open = 'B',
        market_order_locked = 'A'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Market Not Open", enum_type::market_not_open},
        {"Market Order Locked", enum_type::market_order_locked},
        {"Not Allowed", enum_type::not_allowed}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::not_allowed: return "Not Allowed";
            case enum_type::market_not_open: return "Market Not Open";
            case enum_type::market_order_locked: return "Market Order Locked";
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

    static constexpr const char* name = "cancel_refusal_reason";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<cancel_refusal_reason::enum_type>;
    using storage_type = result_type;

    constexpr cancel_refusal_reason()
     : value{ enum_type{} } {}

    constexpr cancel_refusal_reason(enum_type v)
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
            set(enum_type::market_order_locked);
    }

  protected:
    enum_type value;
};
}
