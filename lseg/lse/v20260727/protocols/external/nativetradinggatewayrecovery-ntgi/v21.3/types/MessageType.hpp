#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// message_type
struct message_type {

    enum class enum_type : char {
        logon_message = 'A',
        logon_reply_message = 'B',
        logout_message = '5',
        heartbeat_message = '0',
        missed_message_request_message = 'M',
        missed_message_request_ack_message = 'N',
        missed_message_report_message = 'P',
        reject_message = '3',
        system_status_message = 'n',
        execution_report_message = '8',
        order_mass_cancel_report_message = 'r',
        quote_request_message = 'a',
        quote_status_report_message = 'c',
        quote_request_reject_message = 'b',
        rfq_quote_message = 'd',
        quote_ack_message = 'e',
        quote_response_message = 'f',
        rfq_execution_report_message = 'g'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 18> from_string_map = {{
        {"Execution Report Message", enum_type::execution_report_message},
        {"Heartbeat Message", enum_type::heartbeat_message},
        {"Logon Message", enum_type::logon_message},
        {"Logon Reply Message", enum_type::logon_reply_message},
        {"Logout Message", enum_type::logout_message},
        {"Missed Message Report Message", enum_type::missed_message_report_message},
        {"Missed Message Request Ack Message", enum_type::missed_message_request_ack_message},
        {"Missed Message Request Message", enum_type::missed_message_request_message},
        {"Order Mass Cancel Report Message", enum_type::order_mass_cancel_report_message},
        {"Quote Ack Message", enum_type::quote_ack_message},
        {"Quote Request Message", enum_type::quote_request_message},
        {"Quote Request Reject Message", enum_type::quote_request_reject_message},
        {"Quote Response Message", enum_type::quote_response_message},
        {"Quote Status Report Message", enum_type::quote_status_report_message},
        {"Reject Message", enum_type::reject_message},
        {"Rfq Execution Report Message", enum_type::rfq_execution_report_message},
        {"Rfq Quote Message", enum_type::rfq_quote_message},
        {"System Status Message", enum_type::system_status_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::logon_message: return "Logon Message";
            case enum_type::logon_reply_message: return "Logon Reply Message";
            case enum_type::logout_message: return "Logout Message";
            case enum_type::heartbeat_message: return "Heartbeat Message";
            case enum_type::missed_message_request_message: return "Missed Message Request Message";
            case enum_type::missed_message_request_ack_message: return "Missed Message Request Ack Message";
            case enum_type::missed_message_report_message: return "Missed Message Report Message";
            case enum_type::reject_message: return "Reject Message";
            case enum_type::system_status_message: return "System Status Message";
            case enum_type::execution_report_message: return "Execution Report Message";
            case enum_type::order_mass_cancel_report_message: return "Order Mass Cancel Report Message";
            case enum_type::quote_request_message: return "Quote Request Message";
            case enum_type::quote_status_report_message: return "Quote Status Report Message";
            case enum_type::quote_request_reject_message: return "Quote Request Reject Message";
            case enum_type::rfq_quote_message: return "Rfq Quote Message";
            case enum_type::quote_ack_message: return "Quote Ack Message";
            case enum_type::quote_response_message: return "Quote Response Message";
            case enum_type::rfq_execution_report_message: return "Rfq Execution Report Message";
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
            set(enum_type::rfq_execution_report_message);
    }

  protected:
    enum_type value;
};
}
