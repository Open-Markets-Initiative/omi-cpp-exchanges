#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// app_status
struct app_status {

    enum class enum_type : std::uint8_t {
        recovery_service_resumed = 1,
        recovery_service_not_available = 2,
        realtime_channel_to_indicate_service_non_availability_of_a_partition_due_to_order_cache_outage = 3
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Realtime Channel To Indicate Service Non Availability Of A Partition Due To Order Cache Outage", enum_type::realtime_channel_to_indicate_service_non_availability_of_a_partition_due_to_order_cache_outage},
        {"Recovery Service Not Available", enum_type::recovery_service_not_available},
        {"Recovery Service Resumed", enum_type::recovery_service_resumed}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::recovery_service_resumed: return "Recovery Service Resumed";
            case enum_type::recovery_service_not_available: return "Recovery Service Not Available";
            case enum_type::realtime_channel_to_indicate_service_non_availability_of_a_partition_due_to_order_cache_outage: return "Realtime Channel To Indicate Service Non Availability Of A Partition Due To Order Cache Outage";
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

    static constexpr const char* name = "app_status";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<app_status::enum_type>;
    using storage_type = result_type;

    constexpr app_status()
     : value{ enum_type{} } {}

    constexpr app_status(enum_type v)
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
            set(enum_type::realtime_channel_to_indicate_service_non_availability_of_a_partition_due_to_order_cache_outage);
    }

  protected:
    enum_type value;
};
}
