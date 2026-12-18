#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// announcement
struct announcement {

    enum class enum_type : char {
        start_of_messages = 'O',
        start_of_system_hours = 'S',
        start_of_market_hours = 'Q',
        end_of_market_hours = 'M',
        end_of_system_hours = 'E',
        end_of_messages = 'C',
        pre_open_started = 'P',
        market_orders_restricted = 'R',
        pre_open_ended = 'N',
        suspended = 'V',
        trading = 'T'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 11> from_string_map = {{
        {"End Of Market Hours", enum_type::end_of_market_hours},
        {"End Of Messages", enum_type::end_of_messages},
        {"End Of System Hours", enum_type::end_of_system_hours},
        {"Market Orders Restricted", enum_type::market_orders_restricted},
        {"Pre Open Ended", enum_type::pre_open_ended},
        {"Pre Open Started", enum_type::pre_open_started},
        {"Start Of Market Hours", enum_type::start_of_market_hours},
        {"Start Of Messages", enum_type::start_of_messages},
        {"Start Of System Hours", enum_type::start_of_system_hours},
        {"Suspended", enum_type::suspended},
        {"Trading", enum_type::trading}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::start_of_messages: return "Start Of Messages";
            case enum_type::start_of_system_hours: return "Start Of System Hours";
            case enum_type::start_of_market_hours: return "Start Of Market Hours";
            case enum_type::end_of_market_hours: return "End Of Market Hours";
            case enum_type::end_of_system_hours: return "End Of System Hours";
            case enum_type::end_of_messages: return "End Of Messages";
            case enum_type::pre_open_started: return "Pre Open Started";
            case enum_type::market_orders_restricted: return "Market Orders Restricted";
            case enum_type::pre_open_ended: return "Pre Open Ended";
            case enum_type::suspended: return "Suspended";
            case enum_type::trading: return "Trading";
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

    static constexpr const char* name = "announcement";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<announcement::enum_type>;
    using storage_type = result_type;

    constexpr announcement()
     : value{ enum_type{} } {}

    constexpr announcement(enum_type v)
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
            set(enum_type::trading);
    }

  protected:
    enum_type value;
};
}
