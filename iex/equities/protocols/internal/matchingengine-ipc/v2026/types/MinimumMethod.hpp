#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

// minimum_method
struct minimum_method {

    enum class enum_type : char {
        composite = 'C',
        cancel_remaining = 'M',
        all_or_none_remaining = 'A'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"All Or None Remaining", enum_type::all_or_none_remaining},
        {"Cancel Remaining", enum_type::cancel_remaining},
        {"Composite", enum_type::composite}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::composite: return "Composite";
            case enum_type::cancel_remaining: return "Cancel Remaining";
            case enum_type::all_or_none_remaining: return "All Or None Remaining";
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

    static constexpr const char* name = "minimum_method";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<minimum_method::enum_type>;
    using storage_type = result_type;

    constexpr minimum_method()
     : value{ enum_type{} } {}

    constexpr minimum_method(enum_type v)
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
            set(enum_type::all_or_none_remaining);
    }

  protected:
    enum_type value;
};
}
