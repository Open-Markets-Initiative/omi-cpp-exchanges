#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// phase_change
struct phase_change {

    enum class enum_type : char {
        start = 'S',
        pre_open = 'P',
        limit_only = 'L',
        entry_close = 'X',
        order_matching = 'M',
        open = 'O',
        closing_range_half_hour = 'G',
        closing_range_window = 'W',
        last_half_hour = 'F',
        closing_range = 'B',
        halt = 'H',
        resume = 'R',
        close = 'C',
        end = 'E'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 14> from_string_map = {{
        {"Close", enum_type::close},
        {"Closing Range", enum_type::closing_range},
        {"Closing Range Half Hour", enum_type::closing_range_half_hour},
        {"Closing Range Window", enum_type::closing_range_window},
        {"End", enum_type::end},
        {"Entry Close", enum_type::entry_close},
        {"Halt", enum_type::halt},
        {"Last Half Hour", enum_type::last_half_hour},
        {"Limit Only", enum_type::limit_only},
        {"Open", enum_type::open},
        {"Order Matching", enum_type::order_matching},
        {"Pre Open", enum_type::pre_open},
        {"Resume", enum_type::resume},
        {"Start", enum_type::start}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::start: return "Start";
            case enum_type::pre_open: return "Pre Open";
            case enum_type::limit_only: return "Limit Only";
            case enum_type::entry_close: return "Entry Close";
            case enum_type::order_matching: return "Order Matching";
            case enum_type::open: return "Open";
            case enum_type::closing_range_half_hour: return "Closing Range Half Hour";
            case enum_type::closing_range_window: return "Closing Range Window";
            case enum_type::last_half_hour: return "Last Half Hour";
            case enum_type::closing_range: return "Closing Range";
            case enum_type::halt: return "Halt";
            case enum_type::resume: return "Resume";
            case enum_type::close: return "Close";
            case enum_type::end: return "End";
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

    static constexpr const char* name = "phase_change";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<phase_change::enum_type>;
    using storage_type = result_type;

    constexpr phase_change()
     : value{ enum_type{} } {}

    constexpr phase_change(enum_type v)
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
            set(enum_type::end);
    }

  protected:
    enum_type value;
};
}
