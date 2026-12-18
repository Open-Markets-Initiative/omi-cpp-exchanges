#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// refusal_reason
struct refusal_reason {

    enum class enum_type : char {
        other = 'O',
        not_allowed = 'R',
        market_not_open = 'B',
        market_order_locked = 'A',
        type_not_allowed = 'T',
        trading_halt = 'H',
        price_off_tick = 'K',
        price_out_of_range = 'L',
        disclosed_quantity_not_allowed = 'D',
        disclosed_quantity_too_large = 'Q',
        stop_not_allowed = 'S',
        trigger_price_worse_than_limit = 'W',
        trigger_price_off_tick = 'I',
        trigger_price_reached = 'P',
        market_not_traded = 'N',
        quantity_off_lot = 'M',
        quantity_under_lot = 'U',
        disclosed_quantity_off_lot = 'E',
        disclosed_quantity_under_lot = 'F',
        disclosed_quantity_with_ioc = 'C',
        price_beyond_protection = 'X',
        limit_too_far_from_trigger = 'G',
        self_trade = 'J',
        not_eligible = 'Y'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 24> from_string_map = {{
        {"Disclosed Quantity Not Allowed", enum_type::disclosed_quantity_not_allowed},
        {"Disclosed Quantity Off Lot", enum_type::disclosed_quantity_off_lot},
        {"Disclosed Quantity Too Large", enum_type::disclosed_quantity_too_large},
        {"Disclosed Quantity Under Lot", enum_type::disclosed_quantity_under_lot},
        {"Disclosed Quantity With Ioc", enum_type::disclosed_quantity_with_ioc},
        {"Limit Too Far From Trigger", enum_type::limit_too_far_from_trigger},
        {"Market Not Open", enum_type::market_not_open},
        {"Market Not Traded", enum_type::market_not_traded},
        {"Market Order Locked", enum_type::market_order_locked},
        {"Not Allowed", enum_type::not_allowed},
        {"Not Eligible", enum_type::not_eligible},
        {"Other", enum_type::other},
        {"Price Beyond Protection", enum_type::price_beyond_protection},
        {"Price Off Tick", enum_type::price_off_tick},
        {"Price Out Of Range", enum_type::price_out_of_range},
        {"Quantity Off Lot", enum_type::quantity_off_lot},
        {"Quantity Under Lot", enum_type::quantity_under_lot},
        {"Self Trade", enum_type::self_trade},
        {"Stop Not Allowed", enum_type::stop_not_allowed},
        {"Trading Halt", enum_type::trading_halt},
        {"Trigger Price Off Tick", enum_type::trigger_price_off_tick},
        {"Trigger Price Reached", enum_type::trigger_price_reached},
        {"Trigger Price Worse Than Limit", enum_type::trigger_price_worse_than_limit},
        {"Type Not Allowed", enum_type::type_not_allowed}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::other: return "Other";
            case enum_type::not_allowed: return "Not Allowed";
            case enum_type::market_not_open: return "Market Not Open";
            case enum_type::market_order_locked: return "Market Order Locked";
            case enum_type::type_not_allowed: return "Type Not Allowed";
            case enum_type::trading_halt: return "Trading Halt";
            case enum_type::price_off_tick: return "Price Off Tick";
            case enum_type::price_out_of_range: return "Price Out Of Range";
            case enum_type::disclosed_quantity_not_allowed: return "Disclosed Quantity Not Allowed";
            case enum_type::disclosed_quantity_too_large: return "Disclosed Quantity Too Large";
            case enum_type::stop_not_allowed: return "Stop Not Allowed";
            case enum_type::trigger_price_worse_than_limit: return "Trigger Price Worse Than Limit";
            case enum_type::trigger_price_off_tick: return "Trigger Price Off Tick";
            case enum_type::trigger_price_reached: return "Trigger Price Reached";
            case enum_type::market_not_traded: return "Market Not Traded";
            case enum_type::quantity_off_lot: return "Quantity Off Lot";
            case enum_type::quantity_under_lot: return "Quantity Under Lot";
            case enum_type::disclosed_quantity_off_lot: return "Disclosed Quantity Off Lot";
            case enum_type::disclosed_quantity_under_lot: return "Disclosed Quantity Under Lot";
            case enum_type::disclosed_quantity_with_ioc: return "Disclosed Quantity With Ioc";
            case enum_type::price_beyond_protection: return "Price Beyond Protection";
            case enum_type::limit_too_far_from_trigger: return "Limit Too Far From Trigger";
            case enum_type::self_trade: return "Self Trade";
            case enum_type::not_eligible: return "Not Eligible";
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
            set(enum_type::not_eligible);
    }

  protected:
    enum_type value;
};
}
