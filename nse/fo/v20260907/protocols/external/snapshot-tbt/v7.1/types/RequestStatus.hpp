#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::snapshot::tbt::v7_1 {

// request_status
struct request_status {

    enum class enum_type : char {
        success = 'S',
        error = 'E'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 2> from_string_map = {{
        {"Error", enum_type::error},
        {"Success", enum_type::success}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::success: return "Success";
            case enum_type::error: return "Error";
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

    static constexpr const char* name = "request_status";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<request_status::enum_type>;
    using storage_type = result_type;

    constexpr request_status()
     : value{ enum_type{} } {}

    constexpr request_status(enum_type v)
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
            set(enum_type::error);
    }

  protected:
    enum_type value;
};
}
