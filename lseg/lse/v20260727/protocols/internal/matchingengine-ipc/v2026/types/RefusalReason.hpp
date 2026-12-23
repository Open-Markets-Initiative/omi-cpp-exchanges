#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

// refusal_reason
struct refusal_reason {

    enum class enum_type : char {
        other = 'O',
        not_allowed = 'R',
        trading_halt = 'H',
        invalid_side = 'S',
        invalid_type = 'T',
        invalid_quantity = 'Q',
        invalid_price = 'P',
        not_open = 'U',
        not_found = 'G',
        not_closing_price = 'C',
        invalid_tick = 'K',
        past_collar = 'B',
        past_maximum_value = 'W',
        expire_time_elapsed = 'E'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 14> from_string_map = {{
        {"Expire Time Elapsed", enum_type::expire_time_elapsed},
        {"Invalid Price", enum_type::invalid_price},
        {"Invalid Quantity", enum_type::invalid_quantity},
        {"Invalid Side", enum_type::invalid_side},
        {"Invalid Tick", enum_type::invalid_tick},
        {"Invalid Type", enum_type::invalid_type},
        {"Not Allowed", enum_type::not_allowed},
        {"Not Closing Price", enum_type::not_closing_price},
        {"Not Found", enum_type::not_found},
        {"Not Open", enum_type::not_open},
        {"Other", enum_type::other},
        {"Past Collar", enum_type::past_collar},
        {"Past Maximum Value", enum_type::past_maximum_value},
        {"Trading Halt", enum_type::trading_halt}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::other: return "Other";
            case enum_type::not_allowed: return "Not Allowed";
            case enum_type::trading_halt: return "Trading Halt";
            case enum_type::invalid_side: return "Invalid Side";
            case enum_type::invalid_type: return "Invalid Type";
            case enum_type::invalid_quantity: return "Invalid Quantity";
            case enum_type::invalid_price: return "Invalid Price";
            case enum_type::not_open: return "Not Open";
            case enum_type::not_found: return "Not Found";
            case enum_type::not_closing_price: return "Not Closing Price";
            case enum_type::invalid_tick: return "Invalid Tick";
            case enum_type::past_collar: return "Past Collar";
            case enum_type::past_maximum_value: return "Past Maximum Value";
            case enum_type::expire_time_elapsed: return "Expire Time Elapsed";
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

    static constexpr const char* name = "refusal_reason";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<refusal_reason::enum_type>;
    using storage_type = result_type;

    constexpr refusal_reason()
     : value{ enum_type{} } {}

    constexpr refusal_reason(enum_type v)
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
            set(enum_type::expire_time_elapsed);
    }

  protected:
    enum_type value;
};
}
