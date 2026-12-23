#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// missed_message_request_ack_response_type
struct missed_message_request_ack_response_type {

    enum class enum_type : std::uint8_t {
        successful = 0,
        recovery_request_limit_reached = 1,
        invalid_app_id = 2,
        service_unavailable = 3
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Invalid App Id", enum_type::invalid_app_id},
        {"Recovery Request Limit Reached", enum_type::recovery_request_limit_reached},
        {"Service Unavailable", enum_type::service_unavailable},
        {"Successful", enum_type::successful}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::successful: return "Successful";
            case enum_type::recovery_request_limit_reached: return "Recovery Request Limit Reached";
            case enum_type::invalid_app_id: return "Invalid App Id";
            case enum_type::service_unavailable: return "Service Unavailable";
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

    static constexpr const char* name = "missed_message_request_ack_response_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<missed_message_request_ack_response_type::enum_type>;
    using storage_type = result_type;

    constexpr missed_message_request_ack_response_type()
     : value{ enum_type{} } {}

    constexpr missed_message_request_ack_response_type(enum_type v)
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
            set(enum_type::service_unavailable);
    }

  protected:
    enum_type value;
};
}
