#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026 {

// order_type
struct order_type {

    enum class enum_type : char {
        limit = 'L',
        market = 'M',
        stop = 'S',
        stop_limit = 'T',
        pegged = 'P',
        random_peak = 'R',
        offset = 'O',
        iceberg = 'I',
        hidden = 'H',
        passive_only = 'A',
        named = 'N'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 11> from_string_map = {{
        {"Hidden", enum_type::hidden},
        {"Iceberg", enum_type::iceberg},
        {"Limit", enum_type::limit},
        {"Market", enum_type::market},
        {"Named", enum_type::named},
        {"Offset", enum_type::offset},
        {"Passive Only", enum_type::passive_only},
        {"Pegged", enum_type::pegged},
        {"Random Peak", enum_type::random_peak},
        {"Stop", enum_type::stop},
        {"Stop Limit", enum_type::stop_limit}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::limit: return "Limit";
            case enum_type::market: return "Market";
            case enum_type::stop: return "Stop";
            case enum_type::stop_limit: return "Stop Limit";
            case enum_type::pegged: return "Pegged";
            case enum_type::random_peak: return "Random Peak";
            case enum_type::offset: return "Offset";
            case enum_type::iceberg: return "Iceberg";
            case enum_type::hidden: return "Hidden";
            case enum_type::passive_only: return "Passive Only";
            case enum_type::named: return "Named";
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

    static constexpr const char* name = "order_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<order_type::enum_type>;
    using storage_type = result_type;

    constexpr order_type()
     : value{ enum_type{} } {}

    constexpr order_type(enum_type v)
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
            set(enum_type::named);
    }

  protected:
    enum_type value;
};
}
