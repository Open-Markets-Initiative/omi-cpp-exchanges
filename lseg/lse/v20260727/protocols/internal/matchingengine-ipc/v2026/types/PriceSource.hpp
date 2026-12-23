#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

// price_source
struct price_source {

    enum class enum_type : char {
        uncross = 'A',
        automated = 'B',
        midpoint = 'C',
        last_automated = 'D',
        last_uncross = 'E',
        reference = 'I'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"Automated", enum_type::automated},
        {"Last Automated", enum_type::last_automated},
        {"Last Uncross", enum_type::last_uncross},
        {"Midpoint", enum_type::midpoint},
        {"Reference", enum_type::reference},
        {"Uncross", enum_type::uncross}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::uncross: return "Uncross";
            case enum_type::automated: return "Automated";
            case enum_type::midpoint: return "Midpoint";
            case enum_type::last_automated: return "Last Automated";
            case enum_type::last_uncross: return "Last Uncross";
            case enum_type::reference: return "Reference";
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

    static constexpr const char* name = "price_source";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<price_source::enum_type>;
    using storage_type = result_type;

    constexpr price_source()
     : value{ enum_type{} } {}

    constexpr price_source(enum_type v)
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
            set(enum_type::reference);
    }

  protected:
    enum_type value;
};
}
