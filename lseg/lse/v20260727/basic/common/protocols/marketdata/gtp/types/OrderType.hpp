#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::level2incremental::gtp::v27_3 {

// order_type
struct order_type {

    enum class enum_type : std::uint8_t {
        limit_order_firm_quote_default = 0,
        market_order = 1,
        named_limit = 3,
        named_market = 4,
        executable_quotes = 5
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Executable Quotes", enum_type::executable_quotes},
        {"Limit Order Firm Quote Default", enum_type::limit_order_firm_quote_default},
        {"Market Order", enum_type::market_order},
        {"Named Limit", enum_type::named_limit},
        {"Named Market", enum_type::named_market}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::limit_order_firm_quote_default: return "Limit Order Firm Quote Default";
            case enum_type::market_order: return "Market Order";
            case enum_type::named_limit: return "Named Limit";
            case enum_type::named_market: return "Named Market";
            case enum_type::executable_quotes: return "Executable Quotes";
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

    static constexpr const char* name = "order_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<order_type::enum_type>;
    using storage_type = result_type;

    constexpr order_type()
     : value{ enum_type{} } {}

    constexpr order_type(enum_type v)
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
            set(enum_type::executable_quotes);
    }

  protected:
    enum_type value;
};
}
