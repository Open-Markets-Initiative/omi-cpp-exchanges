#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

// message_type
struct message_type {

    enum class enum_type : char {
        logon_message = 'A',
        logon_reply_message = 'B',
        logout_message = '5',
        heartbeat_message = '0',
        reject_message = '3',
        new_order_message = 'D',
        order_cancel_replace_request_message = 'G',
        order_cancel_request_message = 'F',
        execution_report_message = '8',
        order_cancel_reject_message = '9',
        business_reject_message = 'j'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 11> from_string_map = {{
        {"Business Reject Message", enum_type::business_reject_message},
        {"Execution Report Message", enum_type::execution_report_message},
        {"Heartbeat Message", enum_type::heartbeat_message},
        {"Logon Message", enum_type::logon_message},
        {"Logon Reply Message", enum_type::logon_reply_message},
        {"Logout Message", enum_type::logout_message},
        {"New Order Message", enum_type::new_order_message},
        {"Order Cancel Reject Message", enum_type::order_cancel_reject_message},
        {"Order Cancel Replace Request Message", enum_type::order_cancel_replace_request_message},
        {"Order Cancel Request Message", enum_type::order_cancel_request_message},
        {"Reject Message", enum_type::reject_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::logon_message: return "Logon Message";
            case enum_type::logon_reply_message: return "Logon Reply Message";
            case enum_type::logout_message: return "Logout Message";
            case enum_type::heartbeat_message: return "Heartbeat Message";
            case enum_type::reject_message: return "Reject Message";
            case enum_type::new_order_message: return "New Order Message";
            case enum_type::order_cancel_replace_request_message: return "Order Cancel Replace Request Message";
            case enum_type::order_cancel_request_message: return "Order Cancel Request Message";
            case enum_type::execution_report_message: return "Execution Report Message";
            case enum_type::order_cancel_reject_message: return "Order Cancel Reject Message";
            case enum_type::business_reject_message: return "Business Reject Message";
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

    static constexpr const char* name = "message_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<message_type::enum_type>;
    using storage_type = result_type;

    constexpr message_type()
     : value{ enum_type{} } {}

    constexpr message_type(enum_type v)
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
            set(enum_type::business_reject_message);
    }

  protected:
    enum_type value;
};
}
