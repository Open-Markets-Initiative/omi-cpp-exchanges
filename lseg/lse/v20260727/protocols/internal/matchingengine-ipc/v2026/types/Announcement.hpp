#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

// announcement
struct announcement {

    enum class enum_type : char {
        start_of_messages = 'O',
        start_of_system_hours = 'S',
        start_of_market_hours = 'Q',
        end_of_market_hours = 'M',
        end_of_system_hours = 'E',
        end_of_messages = 'C',
        suspended = 'V',
        trading = 'T',
        opening_call_started = 'A',
        closing_call_started = 'D',
        closing_crossing_started = 'U',
        post_close_started = 'B',
        post_close_ended = 'X',
        opening_call_extended = 'F',
        closing_call_extended = 'G',
        opening_call_extended_for_market_orders = 'H',
        closing_call_extended_for_market_orders = 'I',
        aesp_call_started = 'P'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 18> from_string_map = {{
        {"Aesp Call Started", enum_type::aesp_call_started},
        {"Closing Call Extended", enum_type::closing_call_extended},
        {"Closing Call Extended For Market Orders", enum_type::closing_call_extended_for_market_orders},
        {"Closing Call Started", enum_type::closing_call_started},
        {"Closing Crossing Started", enum_type::closing_crossing_started},
        {"End Of Market Hours", enum_type::end_of_market_hours},
        {"End Of Messages", enum_type::end_of_messages},
        {"End Of System Hours", enum_type::end_of_system_hours},
        {"Opening Call Extended", enum_type::opening_call_extended},
        {"Opening Call Extended For Market Orders", enum_type::opening_call_extended_for_market_orders},
        {"Opening Call Started", enum_type::opening_call_started},
        {"Post Close Ended", enum_type::post_close_ended},
        {"Post Close Started", enum_type::post_close_started},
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
            case enum_type::suspended: return "Suspended";
            case enum_type::trading: return "Trading";
            case enum_type::opening_call_started: return "Opening Call Started";
            case enum_type::closing_call_started: return "Closing Call Started";
            case enum_type::closing_crossing_started: return "Closing Crossing Started";
            case enum_type::post_close_started: return "Post Close Started";
            case enum_type::post_close_ended: return "Post Close Ended";
            case enum_type::opening_call_extended: return "Opening Call Extended";
            case enum_type::closing_call_extended: return "Closing Call Extended";
            case enum_type::opening_call_extended_for_market_orders: return "Opening Call Extended For Market Orders";
            case enum_type::closing_call_extended_for_market_orders: return "Closing Call Extended For Market Orders";
            case enum_type::aesp_call_started: return "Aesp Call Started";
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
            set(enum_type::aesp_call_started);
    }

  protected:
    enum_type value;
};
}
