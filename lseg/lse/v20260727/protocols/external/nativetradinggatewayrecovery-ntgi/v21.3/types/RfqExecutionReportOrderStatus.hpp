#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// rfq_execution_report_order_status
struct rfq_execution_report_order_status {

    enum class enum_type : std::uint8_t {
        p_fill = 1,
        fill = 2,
        cancelled = 4,
        expired = 6
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Cancelled", enum_type::cancelled},
        {"Expired", enum_type::expired},
        {"Fill", enum_type::fill},
        {"P Fill", enum_type::p_fill}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::p_fill: return "P Fill";
            case enum_type::fill: return "Fill";
            case enum_type::cancelled: return "Cancelled";
            case enum_type::expired: return "Expired";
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

    static constexpr const char* name = "rfq_execution_report_order_status";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<rfq_execution_report_order_status::enum_type>;
    using storage_type = result_type;

    constexpr rfq_execution_report_order_status()
     : value{ enum_type{} } {}

    constexpr rfq_execution_report_order_status(enum_type v)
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
            set(enum_type::expired);
    }

  protected:
    enum_type value;
};
}
