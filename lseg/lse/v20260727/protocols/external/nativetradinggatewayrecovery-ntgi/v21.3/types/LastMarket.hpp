#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// last_market
struct last_market {

    enum class enum_type : std::uint8_t {
        xlon_on_exchange_lse_rm = 21,
        xlom_on_exchange_non_aim_mtf = 22,
        aimx_on_exchange_aim_mtf = 23
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Aimx On Exchange Aim Mtf", enum_type::aimx_on_exchange_aim_mtf},
        {"Xlom On Exchange Non Aim Mtf", enum_type::xlom_on_exchange_non_aim_mtf},
        {"Xlon On Exchange Lse Rm", enum_type::xlon_on_exchange_lse_rm}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::xlon_on_exchange_lse_rm: return "Xlon On Exchange Lse Rm";
            case enum_type::xlom_on_exchange_non_aim_mtf: return "Xlom On Exchange Non Aim Mtf";
            case enum_type::aimx_on_exchange_aim_mtf: return "Aimx On Exchange Aim Mtf";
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

    static constexpr const char* name = "last_market";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<last_market::enum_type>;
    using storage_type = result_type;

    constexpr last_market()
     : value{ enum_type{} } {}

    constexpr last_market(enum_type v)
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
            set(enum_type::aimx_on_exchange_aim_mtf);
    }

  protected:
    enum_type value;
};
}
