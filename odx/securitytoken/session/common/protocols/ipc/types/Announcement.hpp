#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace odx::odxsecuritytoken::matchingengine::ipc::v2026 {

// announcement
struct announcement {

    enum class enum_type : char {
        start_of_messages = 'O',
        end_of_messages = 'C',
        suspended = 'V',
        trading = 'T',
        pre_open = '1',
        pre_open_ncp = '2',
        opening_auction = '3',
        break_value = '4',
        pre_close = '5',
        pre_close_ncp = '6',
        closing_auction = '7',
        closed = '8'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 12> from_string_map = {{
        {"Break", enum_type::break_value},
        {"Closed", enum_type::closed},
        {"Closing Auction", enum_type::closing_auction},
        {"End Of Messages", enum_type::end_of_messages},
        {"Opening Auction", enum_type::opening_auction},
        {"Pre Close", enum_type::pre_close},
        {"Pre Close Ncp", enum_type::pre_close_ncp},
        {"Pre Open", enum_type::pre_open},
        {"Pre Open Ncp", enum_type::pre_open_ncp},
        {"Start Of Messages", enum_type::start_of_messages},
        {"Suspended", enum_type::suspended},
        {"Trading", enum_type::trading}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::start_of_messages: return "Start Of Messages";
            case enum_type::end_of_messages: return "End Of Messages";
            case enum_type::suspended: return "Suspended";
            case enum_type::trading: return "Trading";
            case enum_type::pre_open: return "Pre Open";
            case enum_type::pre_open_ncp: return "Pre Open Ncp";
            case enum_type::opening_auction: return "Opening Auction";
            case enum_type::break_value: return "Break";
            case enum_type::pre_close: return "Pre Close";
            case enum_type::pre_close_ncp: return "Pre Close Ncp";
            case enum_type::closing_auction: return "Closing Auction";
            case enum_type::closed: return "Closed";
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

    static constexpr const char* name = "announcement";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<announcement::enum_type>;
    using storage_type = result_type;

    constexpr announcement()
     : value{ enum_type{} } {}

    constexpr announcement(enum_type v)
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
            set(enum_type::closed);
    }

  protected:
    enum_type value;
};
}
