#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

// trading_status
struct trading_status {

    enum class enum_type : std::int8_t {
        halted = 0,
        pre_opening = 1,
        opening_process = 2,
        continuous_trading = 3,
        re_opening_process = 4,
        suspended = 5,
        queueing = 6
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 7> from_string_map = {{
        {"Continuous Trading", enum_type::continuous_trading},
        {"Halted", enum_type::halted},
        {"Opening Process", enum_type::opening_process},
        {"Pre Opening", enum_type::pre_opening},
        {"Queueing", enum_type::queueing},
        {"Re Opening Process", enum_type::re_opening_process},
        {"Suspended", enum_type::suspended}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::halted: return "Halted";
            case enum_type::pre_opening: return "Pre Opening";
            case enum_type::opening_process: return "Opening Process";
            case enum_type::continuous_trading: return "Continuous Trading";
            case enum_type::re_opening_process: return "Re Opening Process";
            case enum_type::suspended: return "Suspended";
            case enum_type::queueing: return "Queueing";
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

    static constexpr const char* name = "trading_status";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<trading_status::enum_type>;
    using storage_type = result_type;

    constexpr trading_status()
     : value{ enum_type{} } {}

    constexpr trading_status(enum_type v)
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
            set(enum_type::queueing);
    }

  protected:
    enum_type value;
};
}
