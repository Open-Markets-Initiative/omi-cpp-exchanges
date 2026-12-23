#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// exec_type
struct exec_type {

    enum class enum_type : char {
        new_value = '0',
        cancelled = '4',
        replaced = '5',
        rejected = '8',
        expired = 'C',
        restated = 'D',
        trade = 'F',
        trade_cancel = 'H',
        suspended = '9'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 9> from_string_map = {{
        {"Cancelled", enum_type::cancelled},
        {"Expired", enum_type::expired},
        {"New", enum_type::new_value},
        {"Rejected", enum_type::rejected},
        {"Replaced", enum_type::replaced},
        {"Restated", enum_type::restated},
        {"Suspended", enum_type::suspended},
        {"Trade", enum_type::trade},
        {"Trade Cancel", enum_type::trade_cancel}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::new_value: return "New";
            case enum_type::cancelled: return "Cancelled";
            case enum_type::replaced: return "Replaced";
            case enum_type::rejected: return "Rejected";
            case enum_type::expired: return "Expired";
            case enum_type::restated: return "Restated";
            case enum_type::trade: return "Trade";
            case enum_type::trade_cancel: return "Trade Cancel";
            case enum_type::suspended: return "Suspended";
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

    static constexpr const char* name = "exec_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<exec_type::enum_type>;
    using storage_type = result_type;

    constexpr exec_type()
     : value{ enum_type{} } {}

    constexpr exec_type(enum_type v)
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
            set(enum_type::suspended);
    }

  protected:
    enum_type value;
};
}
