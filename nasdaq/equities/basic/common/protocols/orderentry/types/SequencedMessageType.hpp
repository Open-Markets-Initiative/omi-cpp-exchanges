#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nasdaq::nsmequities::orders::ouch::v5_0 {

// sequenced_message_type
struct sequenced_message_type {

    enum class enum_type : char {
        system_event_message = 'S',
        order_accepted_message = 'A',
        replaced_message = 'U',
        canceled_message = 'C',
        order_executed_message = 'E',
        rejected_order_message = 'J',
        order_restated_message = 'R',
        mass_cancel_response_message = 'X'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 8> from_string_map = {{
        {"Canceled Message", enum_type::canceled_message},
        {"Mass Cancel Response Message", enum_type::mass_cancel_response_message},
        {"Order Accepted Message", enum_type::order_accepted_message},
        {"Order Executed Message", enum_type::order_executed_message},
        {"Order Restated Message", enum_type::order_restated_message},
        {"Rejected Order Message", enum_type::rejected_order_message},
        {"Replaced Message", enum_type::replaced_message},
        {"System Event Message", enum_type::system_event_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::system_event_message: return "System Event Message";
            case enum_type::order_accepted_message: return "Order Accepted Message";
            case enum_type::replaced_message: return "Replaced Message";
            case enum_type::canceled_message: return "Canceled Message";
            case enum_type::order_executed_message: return "Order Executed Message";
            case enum_type::rejected_order_message: return "Rejected Order Message";
            case enum_type::order_restated_message: return "Order Restated Message";
            case enum_type::mass_cancel_response_message: return "Mass Cancel Response Message";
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
            set(enum_type::mass_cancel_response_message);
    }

  protected:
    enum_type value;
};
}
