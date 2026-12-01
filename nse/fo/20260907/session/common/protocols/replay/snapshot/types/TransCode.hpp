#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nse::nsefo::snapshot::tbt::v7_1 {

// trans_code
struct trans_code {

    enum class enum_type : std::int16_t {
        order_book_snapshot = 10501
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 1> from_string_map = {{
        {"Order Book Snapshot", enum_type::order_book_snapshot}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::order_book_snapshot: return "Order Book Snapshot";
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

    static constexpr const char* name = "trans_code";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<trans_code::enum_type>;
    using storage_type = result_type;

    constexpr trans_code()
     : value{ enum_type{} } {}

    constexpr trans_code(enum_type v)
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
            set(enum_type::order_book_snapshot);
    }

  protected:
    enum_type value;
};
}
