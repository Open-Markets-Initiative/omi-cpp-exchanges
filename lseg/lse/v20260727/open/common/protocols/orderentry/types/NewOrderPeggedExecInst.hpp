#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

// new_order_pegged_exec_inst
struct new_order_pegged_exec_inst {

    enum class enum_type : std::uint8_t {
        default_value = 0,
        where_any_incoming_order_is_permitted_to_execute_against_mid_priced_pegged_orders_in_addition_to_all_other_order_types = 1,
        not_permitted_to_execute_against_mid_priced_pegged_orders = 2
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Default", enum_type::default_value},
        {"Not Permitted To Execute Against Mid Priced Pegged Orders", enum_type::not_permitted_to_execute_against_mid_priced_pegged_orders},
        {"Where Any Incoming Order Is Permitted To Execute Against Mid Priced Pegged Orders In Addition To All Other Order Types", enum_type::where_any_incoming_order_is_permitted_to_execute_against_mid_priced_pegged_orders_in_addition_to_all_other_order_types}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::default_value: return "Default";
            case enum_type::where_any_incoming_order_is_permitted_to_execute_against_mid_priced_pegged_orders_in_addition_to_all_other_order_types: return "Where Any Incoming Order Is Permitted To Execute Against Mid Priced Pegged Orders In Addition To All Other Order Types";
            case enum_type::not_permitted_to_execute_against_mid_priced_pegged_orders: return "Not Permitted To Execute Against Mid Priced Pegged Orders";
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

    static constexpr const char* name = "new_order_pegged_exec_inst";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<new_order_pegged_exec_inst::enum_type>;
    using storage_type = result_type;

    constexpr new_order_pegged_exec_inst()
     : value{ enum_type{} } {}

    constexpr new_order_pegged_exec_inst(enum_type v)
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
            set(enum_type::not_permitted_to_execute_against_mid_priced_pegged_orders);
    }

  protected:
    enum_type value;
};
}
