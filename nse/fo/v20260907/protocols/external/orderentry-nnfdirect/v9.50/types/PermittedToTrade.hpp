#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <type_traits>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// permitted_to_trade
struct permitted_to_trade {

    enum class enum_type : std::int16_t {
        listed_but_not_permitted_to_trade = 0,
        permitted_to_trade = 1,
        bse_listed = 2
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 3> from_string_map = {{
        {"Bse Listed", enum_type::bse_listed},
        {"Listed But Not Permitted To Trade", enum_type::listed_but_not_permitted_to_trade},
        {"Permitted To Trade", enum_type::permitted_to_trade}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::listed_but_not_permitted_to_trade: return "Listed But Not Permitted To Trade";
            case enum_type::permitted_to_trade: return "Permitted To Trade";
            case enum_type::bse_listed: return "Bse Listed";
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

    static constexpr const char* name = "permitted_to_trade";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<permitted_to_trade::enum_type>;
    using storage_type = result_type;

    permitted_to_trade()
     : value{ enum_type{} } {}

    permitted_to_trade(enum_type v)
     : value{ static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(v))) } {}

    [[nodiscard]] result_type get() const {
        return result_type{static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(value)))};
    }

    void set(enum_type v) {
        value = static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(v)));
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::bse_listed);
    }

  protected:
    enum_type value;
};
}
