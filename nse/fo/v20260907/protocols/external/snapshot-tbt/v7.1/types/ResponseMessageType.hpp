#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::snapshot::tbt::v7_1 {

// response_message_type
struct response_message_type {

    enum class enum_type : char {
        order_book_snapshot_recovery_response_message = 'B'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 1> from_string_map = {{
        {"Order Book Snapshot Recovery Response Message", enum_type::order_book_snapshot_recovery_response_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::order_book_snapshot_recovery_response_message: return "Order Book Snapshot Recovery Response Message";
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

    static constexpr const char* name = "response_message_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<response_message_type::enum_type>;
    using storage_type = result_type;

    constexpr response_message_type()
     : value{ enum_type{} } {}

    constexpr response_message_type(enum_type v)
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
            set(enum_type::order_book_snapshot_recovery_response_message);
    }

  protected:
    enum_type value;
};
}
