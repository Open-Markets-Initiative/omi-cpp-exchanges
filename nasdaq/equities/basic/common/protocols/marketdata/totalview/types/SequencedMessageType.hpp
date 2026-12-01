#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nasdaq::nsmequities::totalview::itch::v5_0_2026 {

// sequenced_message_type
struct sequenced_message_type {

    enum class enum_type : char {
        system_event_message = 'S',
        stock_directory_message = 'R',
        stock_trading_action_message = 'H',
        market_participant_position_message = 'L',
        luld_auction_collar_message = 'J',
        add_order_no_mpid_attribution_message = 'A',
        order_executed_message = 'E',
        order_delete_message = 'D',
        order_replace_message = 'U',
        direct_listing_with_capital_raise_price_discovery_message = 'O'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 10> from_string_map = {{
        {"Add Order No Mpid Attribution Message", enum_type::add_order_no_mpid_attribution_message},
        {"Direct Listing With Capital Raise Price Discovery Message", enum_type::direct_listing_with_capital_raise_price_discovery_message},
        {"Luld Auction Collar Message", enum_type::luld_auction_collar_message},
        {"Market Participant Position Message", enum_type::market_participant_position_message},
        {"Order Delete Message", enum_type::order_delete_message},
        {"Order Executed Message", enum_type::order_executed_message},
        {"Order Replace Message", enum_type::order_replace_message},
        {"Stock Directory Message", enum_type::stock_directory_message},
        {"Stock Trading Action Message", enum_type::stock_trading_action_message},
        {"System Event Message", enum_type::system_event_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::system_event_message: return "System Event Message";
            case enum_type::stock_directory_message: return "Stock Directory Message";
            case enum_type::stock_trading_action_message: return "Stock Trading Action Message";
            case enum_type::market_participant_position_message: return "Market Participant Position Message";
            case enum_type::luld_auction_collar_message: return "Luld Auction Collar Message";
            case enum_type::add_order_no_mpid_attribution_message: return "Add Order No Mpid Attribution Message";
            case enum_type::order_executed_message: return "Order Executed Message";
            case enum_type::order_delete_message: return "Order Delete Message";
            case enum_type::order_replace_message: return "Order Replace Message";
            case enum_type::direct_listing_with_capital_raise_price_discovery_message: return "Direct Listing With Capital Raise Price Discovery Message";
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

    static constexpr const char* name = "sequenced_message_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<sequenced_message_type::enum_type>;
    using storage_type = result_type;

    constexpr sequenced_message_type()
     : value{ enum_type{} } {}

    constexpr sequenced_message_type(enum_type v)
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
            set(enum_type::direct_listing_with_capital_raise_price_discovery_message);
    }

  protected:
    enum_type value;
};
}
