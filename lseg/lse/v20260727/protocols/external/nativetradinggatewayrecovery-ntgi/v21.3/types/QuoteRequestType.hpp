#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// quote_request_type
struct quote_request_type {

    enum class enum_type : std::uint8_t {
        manual_named_if_any_market_maker_i_ds_are_specified_else_anonymous = 0,
        automatic_named_if_any_market_maker_i_ds_are_specified_else_anonymous = 1,
        manual_named = 2,
        manual_anonymous = 3,
        automatic_named = 4,
        automatic_anonymous = 5
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"Automatic Anonymous", enum_type::automatic_anonymous},
        {"Automatic Named", enum_type::automatic_named},
        {"Automatic Named If Any Market Maker I Ds Are Specified Else Anonymous", enum_type::automatic_named_if_any_market_maker_i_ds_are_specified_else_anonymous},
        {"Manual Anonymous", enum_type::manual_anonymous},
        {"Manual Named", enum_type::manual_named},
        {"Manual Named If Any Market Maker I Ds Are Specified Else Anonymous", enum_type::manual_named_if_any_market_maker_i_ds_are_specified_else_anonymous}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::manual_named_if_any_market_maker_i_ds_are_specified_else_anonymous: return "Manual Named If Any Market Maker I Ds Are Specified Else Anonymous";
            case enum_type::automatic_named_if_any_market_maker_i_ds_are_specified_else_anonymous: return "Automatic Named If Any Market Maker I Ds Are Specified Else Anonymous";
            case enum_type::manual_named: return "Manual Named";
            case enum_type::manual_anonymous: return "Manual Anonymous";
            case enum_type::automatic_named: return "Automatic Named";
            case enum_type::automatic_anonymous: return "Automatic Anonymous";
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

    static constexpr const char* name = "quote_request_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<quote_request_type::enum_type>;
    using storage_type = result_type;

    constexpr quote_request_type()
     : value{ enum_type{} } {}

    constexpr quote_request_type(enum_type v)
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
            set(enum_type::automatic_anonymous);
    }

  protected:
    enum_type value;
};
}
