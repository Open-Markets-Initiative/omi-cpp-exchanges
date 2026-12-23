#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

// passive_only_order
struct passive_only_order {

    enum class enum_type : std::uint8_t {
        no_constraint = 0,
        only_accept_order_if_it_will_not_match_with_visible_contra_order_otherwise_expire_order = 99,
        only_accept_order_if_setting_new_visible_bbo_otherwise_expire_order = 100,
        only_accept_order_if_setting_new_bbo_or_joining_existing_bbo_otherwise_expire_order = 1,
        only_accept_order_if_will_be_at_bbo_or_within_one_visible_price_point_otherwise_expire_order = 2,
        only_accept_order_if_will_be_at_bbo_or_within_two_visible_price_points_otherwise_expire_order = 3
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 6> from_string_map = {{
        {"No Constraint", enum_type::no_constraint},
        {"Only Accept Order If It Will Not Match With Visible Contra Order Otherwise Expire Order", enum_type::only_accept_order_if_it_will_not_match_with_visible_contra_order_otherwise_expire_order},
        {"Only Accept Order If Setting New Bbo Or Joining Existing Bbo Otherwise Expire Order", enum_type::only_accept_order_if_setting_new_bbo_or_joining_existing_bbo_otherwise_expire_order},
        {"Only Accept Order If Setting New Visible Bbo Otherwise Expire Order", enum_type::only_accept_order_if_setting_new_visible_bbo_otherwise_expire_order},
        {"Only Accept Order If Will Be At Bbo Or Within One Visible Price Point Otherwise Expire Order", enum_type::only_accept_order_if_will_be_at_bbo_or_within_one_visible_price_point_otherwise_expire_order},
        {"Only Accept Order If Will Be At Bbo Or Within Two Visible Price Points Otherwise Expire Order", enum_type::only_accept_order_if_will_be_at_bbo_or_within_two_visible_price_points_otherwise_expire_order}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::no_constraint: return "No Constraint";
            case enum_type::only_accept_order_if_it_will_not_match_with_visible_contra_order_otherwise_expire_order: return "Only Accept Order If It Will Not Match With Visible Contra Order Otherwise Expire Order";
            case enum_type::only_accept_order_if_setting_new_visible_bbo_otherwise_expire_order: return "Only Accept Order If Setting New Visible Bbo Otherwise Expire Order";
            case enum_type::only_accept_order_if_setting_new_bbo_or_joining_existing_bbo_otherwise_expire_order: return "Only Accept Order If Setting New Bbo Or Joining Existing Bbo Otherwise Expire Order";
            case enum_type::only_accept_order_if_will_be_at_bbo_or_within_one_visible_price_point_otherwise_expire_order: return "Only Accept Order If Will Be At Bbo Or Within One Visible Price Point Otherwise Expire Order";
            case enum_type::only_accept_order_if_will_be_at_bbo_or_within_two_visible_price_points_otherwise_expire_order: return "Only Accept Order If Will Be At Bbo Or Within Two Visible Price Points Otherwise Expire Order";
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

    static constexpr const char* name = "passive_only_order";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<passive_only_order::enum_type>;
    using storage_type = result_type;

    constexpr passive_only_order()
     : value{ enum_type{} } {}

    constexpr passive_only_order(enum_type v)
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
            set(enum_type::only_accept_order_if_will_be_at_bbo_or_within_two_visible_price_points_otherwise_expire_order);
    }

  protected:
    enum_type value;
};
}
