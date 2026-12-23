#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// auto_cancel
struct auto_cancel {

    enum class enum_type : std::uint8_t {
        do_not_cancel = 0,
        conform_to_users_configuration = 1
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 2> from_string_map = {{
        {"Conform To Users Configuration", enum_type::conform_to_users_configuration},
        {"Do Not Cancel", enum_type::do_not_cancel}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::do_not_cancel: return "Do Not Cancel";
            case enum_type::conform_to_users_configuration: return "Conform To Users Configuration";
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

    static constexpr const char* name = "auto_cancel";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<auto_cancel::enum_type>;
    using storage_type = result_type;

    constexpr auto_cancel()
     : value{ enum_type{} } {}

    constexpr auto_cancel(enum_type v)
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
            set(enum_type::conform_to_users_configuration);
    }

  protected:
    enum_type value;
};
}
