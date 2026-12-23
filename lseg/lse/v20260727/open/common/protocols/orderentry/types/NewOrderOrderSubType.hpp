#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

// new_order_order_sub_type
struct new_order_order_sub_type {

    enum class enum_type : std::uint8_t {
        order = 0,
        pegged_order = 5,
        random_peak_size = 51,
        offset = 55
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Offset", enum_type::offset},
        {"Order", enum_type::order},
        {"Pegged Order", enum_type::pegged_order},
        {"Random Peak Size", enum_type::random_peak_size}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::order: return "Order";
            case enum_type::pegged_order: return "Pegged Order";
            case enum_type::random_peak_size: return "Random Peak Size";
            case enum_type::offset: return "Offset";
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

    static constexpr const char* name = "new_order_order_sub_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<new_order_order_sub_type::enum_type>;
    using storage_type = result_type;

    constexpr new_order_order_sub_type()
     : value{ enum_type{} } {}

    constexpr new_order_order_sub_type(enum_type v)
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
            set(enum_type::offset);
    }

  protected:
    enum_type value;
};
}
