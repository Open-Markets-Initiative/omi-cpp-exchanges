#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

// phase_change
struct phase_change {

    enum class enum_type : char {
        opening_call = 'A',
        regular_trading = 'T',
        closing_call = 'D',
        closing_crossing = 'U',
        post_close = 'B',
        end = 'X'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"Closing Call", enum_type::closing_call},
        {"Closing Crossing", enum_type::closing_crossing},
        {"End", enum_type::end},
        {"Opening Call", enum_type::opening_call},
        {"Post Close", enum_type::post_close},
        {"Regular Trading", enum_type::regular_trading}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::opening_call: return "Opening Call";
            case enum_type::regular_trading: return "Regular Trading";
            case enum_type::closing_call: return "Closing Call";
            case enum_type::closing_crossing: return "Closing Crossing";
            case enum_type::post_close: return "Post Close";
            case enum_type::end: return "End";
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

    static constexpr const char* name = "phase_change";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<phase_change::enum_type>;
    using storage_type = result_type;

    constexpr phase_change()
     : value{ enum_type{} } {}

    constexpr phase_change(enum_type v)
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
            set(enum_type::end);
    }

  protected:
    enum_type value;
};
}
