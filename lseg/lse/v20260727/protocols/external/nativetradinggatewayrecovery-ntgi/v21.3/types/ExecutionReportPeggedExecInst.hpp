#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// execution_report_pegged_exec_inst
struct execution_report_pegged_exec_inst {

    enum class enum_type : std::uint8_t {
        permissioned_for_execution_against_mid_priced_pegged_orders = 1,
        not_permissioned_for_execution_against_mid_priced_pegged_orders = 2
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 2> from_string_map = {{
        {"Not Permissioned For Execution Against Mid Priced Pegged Orders", enum_type::not_permissioned_for_execution_against_mid_priced_pegged_orders},
        {"Permissioned For Execution Against Mid Priced Pegged Orders", enum_type::permissioned_for_execution_against_mid_priced_pegged_orders}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::permissioned_for_execution_against_mid_priced_pegged_orders: return "Permissioned For Execution Against Mid Priced Pegged Orders";
            case enum_type::not_permissioned_for_execution_against_mid_priced_pegged_orders: return "Not Permissioned For Execution Against Mid Priced Pegged Orders";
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

    static constexpr const char* name = "execution_report_pegged_exec_inst";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<execution_report_pegged_exec_inst::enum_type>;
    using storage_type = result_type;

    constexpr execution_report_pegged_exec_inst()
     : value{ enum_type{} } {}

    constexpr execution_report_pegged_exec_inst(enum_type v)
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
            set(enum_type::not_permissioned_for_execution_against_mid_priced_pegged_orders);
    }

  protected:
    enum_type value;
};
}
