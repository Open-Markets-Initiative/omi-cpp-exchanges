#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// app_id
struct app_id {

    enum class enum_type : std::uint8_t {
        system_suspended_unknown_instrument = 0,
        partition_1 = 1,
        partition_2 = 2,
        partition_3 = 3,
        partition_4 = 4
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Partition 1", enum_type::partition_1},
        {"Partition 2", enum_type::partition_2},
        {"Partition 3", enum_type::partition_3},
        {"Partition 4", enum_type::partition_4},
        {"System Suspended Unknown Instrument", enum_type::system_suspended_unknown_instrument}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::system_suspended_unknown_instrument: return "System Suspended Unknown Instrument";
            case enum_type::partition_1: return "Partition 1";
            case enum_type::partition_2: return "Partition 2";
            case enum_type::partition_3: return "Partition 3";
            case enum_type::partition_4: return "Partition 4";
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

    static constexpr const char* name = "app_id";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<app_id::enum_type>;
    using storage_type = result_type;

    constexpr app_id()
     : value{ enum_type{} } {}

    constexpr app_id(enum_type v)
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
            set(enum_type::partition_4);
    }

  protected:
    enum_type value;
};
}
