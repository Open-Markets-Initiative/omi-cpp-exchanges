#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// self_match_action
struct self_match_action {

    enum class enum_type : char {
        no_action = 'N',
        cancel_active = 'W',
        cancel_passive = 'O'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Cancel Active", enum_type::cancel_active},
        {"Cancel Passive", enum_type::cancel_passive},
        {"No Action", enum_type::no_action}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::no_action: return "No Action";
            case enum_type::cancel_active: return "Cancel Active";
            case enum_type::cancel_passive: return "Cancel Passive";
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

    static constexpr const char* name = "self_match_action";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<self_match_action::enum_type>;
    using storage_type = result_type;

    constexpr self_match_action()
     : value{ enum_type{} } {}

    constexpr self_match_action(enum_type v)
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
            set(enum_type::cancel_passive);
    }

  protected:
    enum_type value;
};
}
