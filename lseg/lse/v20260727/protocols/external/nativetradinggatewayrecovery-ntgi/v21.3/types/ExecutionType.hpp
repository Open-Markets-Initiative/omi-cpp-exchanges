#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// execution_type
struct execution_type {

    enum class enum_type : char {
        cancelled = '4',
        expired = 'C',
        restated = 'D',
        trade = 'F',
        trade_cancel = 'H'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Cancelled", enum_type::cancelled},
        {"Expired", enum_type::expired},
        {"Restated", enum_type::restated},
        {"Trade", enum_type::trade},
        {"Trade Cancel", enum_type::trade_cancel}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::cancelled: return "Cancelled";
            case enum_type::expired: return "Expired";
            case enum_type::restated: return "Restated";
            case enum_type::trade: return "Trade";
            case enum_type::trade_cancel: return "Trade Cancel";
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

    static constexpr const char* name = "execution_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<execution_type::enum_type>;
    using storage_type = result_type;

    constexpr execution_type()
     : value{ enum_type{} } {}

    constexpr execution_type(enum_type v)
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
            set(enum_type::trade_cancel);
    }

  protected:
    enum_type value;
};
}
