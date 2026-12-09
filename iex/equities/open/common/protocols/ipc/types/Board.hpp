#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

// board
struct board {

    enum class enum_type : char {
        iex_listed = 'L',
        non_iex_listed = 'N',
        every = 'A'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Every", enum_type::every},
        {"Iex Listed", enum_type::iex_listed},
        {"Non Iex Listed", enum_type::non_iex_listed}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::iex_listed: return "Iex Listed";
            case enum_type::non_iex_listed: return "Non Iex Listed";
            case enum_type::every: return "Every";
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

    static constexpr const char* name = "board";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<board::enum_type>;
    using storage_type = result_type;

    constexpr board()
     : value{ enum_type{} } {}

    constexpr board(enum_type v)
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
            set(enum_type::every);
    }

  protected:
    enum_type value;
};
}
