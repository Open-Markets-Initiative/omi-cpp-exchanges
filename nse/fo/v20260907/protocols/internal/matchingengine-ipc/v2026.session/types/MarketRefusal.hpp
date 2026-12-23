#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// market_refusal
struct market_refusal {

    enum class enum_type : char {
        made = '-',
        unknown_security = 'S',
        unknown_halt = 'H'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Made", enum_type::made},
        {"Unknown Halt", enum_type::unknown_halt},
        {"Unknown Security", enum_type::unknown_security}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::made: return "Made";
            case enum_type::unknown_security: return "Unknown Security";
            case enum_type::unknown_halt: return "Unknown Halt";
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

    static constexpr const char* name = "market_refusal";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<market_refusal::enum_type>;
    using storage_type = result_type;

    constexpr market_refusal()
     : value{ enum_type{} } {}

    constexpr market_refusal(enum_type v)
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
            set(enum_type::unknown_halt);
    }

  protected:
    enum_type value;
};
}
