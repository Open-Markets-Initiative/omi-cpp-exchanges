#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

// break_reason
struct break_reason {

    enum class enum_type : char {
        request = 'R',
        motion = 'M',
        bands = 'B',
        halt = 'H'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Bands", enum_type::bands},
        {"Halt", enum_type::halt},
        {"Motion", enum_type::motion},
        {"Request", enum_type::request}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::request: return "Request";
            case enum_type::motion: return "Motion";
            case enum_type::bands: return "Bands";
            case enum_type::halt: return "Halt";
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

    static constexpr const char* name = "break_reason";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<break_reason::enum_type>;
    using storage_type = result_type;

    constexpr break_reason()
     : value{ enum_type{} } {}

    constexpr break_reason(enum_type v)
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
            set(enum_type::halt);
    }

  protected:
    enum_type value;
};
}
