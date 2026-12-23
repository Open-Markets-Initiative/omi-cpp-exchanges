#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// type_of_trade
struct type_of_trade {

    enum class enum_type : std::uint8_t {
        visible = 0,
        hidden = 1,
        not_specified_for_aggressive_side_auction_trades_and_rfq_trades = 2
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Hidden", enum_type::hidden},
        {"Not Specified For Aggressive Side Auction Trades And Rfq Trades", enum_type::not_specified_for_aggressive_side_auction_trades_and_rfq_trades},
        {"Visible", enum_type::visible}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::visible: return "Visible";
            case enum_type::hidden: return "Hidden";
            case enum_type::not_specified_for_aggressive_side_auction_trades_and_rfq_trades: return "Not Specified For Aggressive Side Auction Trades And Rfq Trades";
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

    static constexpr const char* name = "type_of_trade";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<type_of_trade::enum_type>;
    using storage_type = result_type;

    constexpr type_of_trade()
     : value{ enum_type{} } {}

    constexpr type_of_trade(enum_type v)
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
            set(enum_type::not_specified_for_aggressive_side_auction_trades_and_rfq_trades);
    }

  protected:
    enum_type value;
};
}
