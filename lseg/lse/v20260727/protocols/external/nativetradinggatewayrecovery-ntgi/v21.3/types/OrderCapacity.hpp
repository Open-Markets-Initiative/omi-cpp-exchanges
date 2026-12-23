#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// order_capacity
struct order_capacity {

    enum class enum_type : std::uint8_t {
        matched_principal_mtch = 1,
        dealing_on_own_account_deal = 2,
        any_other_trading_capacity_aotc = 3
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Any Other Trading Capacity Aotc", enum_type::any_other_trading_capacity_aotc},
        {"Dealing On Own Account Deal", enum_type::dealing_on_own_account_deal},
        {"Matched Principal Mtch", enum_type::matched_principal_mtch}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::matched_principal_mtch: return "Matched Principal Mtch";
            case enum_type::dealing_on_own_account_deal: return "Dealing On Own Account Deal";
            case enum_type::any_other_trading_capacity_aotc: return "Any Other Trading Capacity Aotc";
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

    static constexpr const char* name = "order_capacity";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<order_capacity::enum_type>;
    using storage_type = result_type;

    constexpr order_capacity()
     : value{ enum_type{} } {}

    constexpr order_capacity(enum_type v)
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
            set(enum_type::any_other_trading_capacity_aotc);
    }

  protected:
    enum_type value;
};
}
