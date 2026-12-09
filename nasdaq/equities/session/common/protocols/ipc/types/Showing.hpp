#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nasdaq::nsmequities::sessionmatchingengine::ipc::v2026 {

// showing
struct showing {

    enum class enum_type : char {
        continued = 'C',
        withdrawn = 'W',
        added = 'A',
        moved = 'M',
        unshown = 'U'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Added", enum_type::added},
        {"Continued", enum_type::continued},
        {"Moved", enum_type::moved},
        {"Unshown", enum_type::unshown},
        {"Withdrawn", enum_type::withdrawn}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::continued: return "Continued";
            case enum_type::withdrawn: return "Withdrawn";
            case enum_type::added: return "Added";
            case enum_type::moved: return "Moved";
            case enum_type::unshown: return "Unshown";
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

    static constexpr const char* name = "showing";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<showing::enum_type>;
    using storage_type = result_type;

    constexpr showing()
     : value{ enum_type{} } {}

    constexpr showing(enum_type v)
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
            set(enum_type::unshown);
    }

  protected:
    enum_type value;
};
}
