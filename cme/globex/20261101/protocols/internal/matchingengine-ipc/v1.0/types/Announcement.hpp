#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace cme::matchingengine::v0 {

// announcement
struct announcement {

    enum class enum_type : char {
        pre_open = 'P',
        no_cancel = 'N',
        opening = 'O',
        open = 'T',
        pause = 'H',
        close_not_final = 'F',
        close = 'C'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 7> from_string_map = {{
        {"Close", enum_type::close},
        {"Close Not Final", enum_type::close_not_final},
        {"No Cancel", enum_type::no_cancel},
        {"Open", enum_type::open},
        {"Opening", enum_type::opening},
        {"Pause", enum_type::pause},
        {"Pre Open", enum_type::pre_open}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::pre_open: return "Pre Open";
            case enum_type::no_cancel: return "No Cancel";
            case enum_type::opening: return "Opening";
            case enum_type::open: return "Open";
            case enum_type::pause: return "Pause";
            case enum_type::close_not_final: return "Close Not Final";
            case enum_type::close: return "Close";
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

    static constexpr const char* name = "announcement";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<announcement::enum_type>;
    using storage_type = result_type;

    constexpr announcement()
     : value{ enum_type{} } {}

    constexpr announcement(enum_type v)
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
            set(enum_type::close);
    }

  protected:
    enum_type value;
};
}
