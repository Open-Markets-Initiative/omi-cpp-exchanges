#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::complete::v20260907::matchingenginennfdirectgateway::ipc::v2026 {

// elimination_reason
struct elimination_reason {

    enum class enum_type : char {
        none = 'N',
        withdrawn = 'W',
        beyond_market_bound = 'B',
        price_beyond_protection = 'P',
        expired = 'E',
        price_out_of_range = 'R'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"Beyond Market Bound", enum_type::beyond_market_bound},
        {"Expired", enum_type::expired},
        {"None", enum_type::none},
        {"Price Beyond Protection", enum_type::price_beyond_protection},
        {"Price Out Of Range", enum_type::price_out_of_range},
        {"Withdrawn", enum_type::withdrawn}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::none: return "None";
            case enum_type::withdrawn: return "Withdrawn";
            case enum_type::beyond_market_bound: return "Beyond Market Bound";
            case enum_type::price_beyond_protection: return "Price Beyond Protection";
            case enum_type::expired: return "Expired";
            case enum_type::price_out_of_range: return "Price Out Of Range";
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
            set(enum_type::price_out_of_range);
    }

  protected:
    enum_type value;
};
}
