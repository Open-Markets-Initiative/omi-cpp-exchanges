#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// quote_resp_type
struct quote_resp_type {

    enum class enum_type : std::uint8_t {
        hit_lift = 1,
        expired = 3,
        end_trade = 7,
        timed_out = 8,
        cancelled = 11,
        replace = 100,
        executable = 101,
        make_rfq_quotes_public = 102
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 8> from_string_map = {{
        {"Cancelled", enum_type::cancelled},
        {"End Trade", enum_type::end_trade},
        {"Executable", enum_type::executable},
        {"Expired", enum_type::expired},
        {"Hit Lift", enum_type::hit_lift},
        {"Make Rfq Quotes Public", enum_type::make_rfq_quotes_public},
        {"Replace", enum_type::replace},
        {"Timed Out", enum_type::timed_out}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::hit_lift: return "Hit Lift";
            case enum_type::expired: return "Expired";
            case enum_type::end_trade: return "End Trade";
            case enum_type::timed_out: return "Timed Out";
            case enum_type::cancelled: return "Cancelled";
            case enum_type::replace: return "Replace";
            case enum_type::executable: return "Executable";
            case enum_type::make_rfq_quotes_public: return "Make Rfq Quotes Public";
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

    static constexpr const char* name = "quote_resp_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<quote_resp_type::enum_type>;
    using storage_type = result_type;

    constexpr quote_resp_type()
     : value{ enum_type{} } {}

    constexpr quote_resp_type(enum_type v)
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
            set(enum_type::make_rfq_quotes_public);
    }

  protected:
    enum_type value;
};
}
