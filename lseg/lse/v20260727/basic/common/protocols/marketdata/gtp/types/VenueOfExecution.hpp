#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::level2incremental::gtp::v27_3 {

// venue_of_execution
struct venue_of_execution {

    enum class enum_type : std::uint8_t {
        xlon_on_exchange_lse_rm = 21,
        xlom_on_exchange_non_aim_mft = 22,
        aimx_on_exchange_aim_mft = 23,
        xpvt_on_exchange_private_security_market = 24,
        xlox_on_exchange_mid_priced_executions = 25
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 5> from_string_map = {{
        {"Aimx On Exchange Aim Mft", enum_type::aimx_on_exchange_aim_mft},
        {"Xlom On Exchange Non Aim Mft", enum_type::xlom_on_exchange_non_aim_mft},
        {"Xlon On Exchange Lse Rm", enum_type::xlon_on_exchange_lse_rm},
        {"Xlox On Exchange Mid Priced Executions", enum_type::xlox_on_exchange_mid_priced_executions},
        {"Xpvt On Exchange Private Security Market", enum_type::xpvt_on_exchange_private_security_market}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::xlon_on_exchange_lse_rm: return "Xlon On Exchange Lse Rm";
            case enum_type::xlom_on_exchange_non_aim_mft: return "Xlom On Exchange Non Aim Mft";
            case enum_type::aimx_on_exchange_aim_mft: return "Aimx On Exchange Aim Mft";
            case enum_type::xpvt_on_exchange_private_security_market: return "Xpvt On Exchange Private Security Market";
            case enum_type::xlox_on_exchange_mid_priced_executions: return "Xlox On Exchange Mid Priced Executions";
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

    static constexpr const char* name = "venue_of_execution";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<venue_of_execution::enum_type>;
    using storage_type = result_type;

    constexpr venue_of_execution()
     : value{ enum_type{} } {}

    constexpr venue_of_execution(enum_type v)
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
            set(enum_type::xlox_on_exchange_mid_priced_executions);
    }

  protected:
    enum_type value;
};
}
