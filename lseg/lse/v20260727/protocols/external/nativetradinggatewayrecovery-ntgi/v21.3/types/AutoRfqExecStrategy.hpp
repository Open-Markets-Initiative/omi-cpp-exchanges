#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// auto_rfq_exec_strategy
struct auto_rfq_exec_strategy {

    enum class enum_type : std::uint8_t {
        sub_lis_auction = 1,
        lis_winner_takes_all = 4
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 2> from_string_map = {{
        {"Lis Winner Takes All", enum_type::lis_winner_takes_all},
        {"Sub Lis Auction", enum_type::sub_lis_auction}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::sub_lis_auction: return "Sub Lis Auction";
            case enum_type::lis_winner_takes_all: return "Lis Winner Takes All";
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

    static constexpr const char* name = "auto_rfq_exec_strategy";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<auto_rfq_exec_strategy::enum_type>;
    using storage_type = result_type;

    constexpr auto_rfq_exec_strategy()
     : value{ enum_type{} } {}

    constexpr auto_rfq_exec_strategy(enum_type v)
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
            set(enum_type::lis_winner_takes_all);
    }

  protected:
    enum_type value;
};
}
