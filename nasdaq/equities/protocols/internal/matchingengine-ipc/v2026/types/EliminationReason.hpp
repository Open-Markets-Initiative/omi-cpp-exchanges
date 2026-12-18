#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nasdaq::nsmequities::matchingengine::ipc::v2026 {

// elimination_reason
struct elimination_reason {

    enum class enum_type : char {
        none = 'N',
        halted = 'H',
        supervisory = 'S',
        open_protection = 'X',
        system_cancel = 'Z',
        regulatory_restriction = 'D'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"Halted", enum_type::halted},
        {"None", enum_type::none},
        {"Open Protection", enum_type::open_protection},
        {"Regulatory Restriction", enum_type::regulatory_restriction},
        {"Supervisory", enum_type::supervisory},
        {"System Cancel", enum_type::system_cancel}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::none: return "None";
            case enum_type::halted: return "Halted";
            case enum_type::supervisory: return "Supervisory";
            case enum_type::open_protection: return "Open Protection";
            case enum_type::system_cancel: return "System Cancel";
            case enum_type::regulatory_restriction: return "Regulatory Restriction";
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

    static constexpr const char* name = "elimination_reason";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<elimination_reason::enum_type>;
    using storage_type = result_type;

    constexpr elimination_reason()
     : value{ enum_type{} } {}

    constexpr elimination_reason(enum_type v)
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
            set(enum_type::regulatory_restriction);
    }

  protected:
    enum_type value;
};
}
