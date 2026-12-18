#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// TimeInForce, FIX tag 59
struct TimeInForce {

    static constexpr auto name = "TimeInForce";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 59;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type market_hours_day = '0';
    static constexpr type extended_hours_order = '1';
    static constexpr type on_open = '2';
    static constexpr type immediate_or_cancel = '3';
    static constexpr type good_till_time = '6';
    static constexpr type on_close = '7';
    static constexpr type extended_trading_close = 'E';

    // default constructor
    constexpr TimeInForce()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit TimeInForce(const type &held)
     : value{ held } {}

    // get value of TimeInForce field
    [[nodiscard]] constexpr type get() const {
        return value;
    }

    // parse the field's FIX text, the characters between its = and SOH: false, and the value kept, where they are not one character
    bool parse(std::string_view text) {
        if (text.size() != 1) {
            return false;
        }
        value = text.front();
        return true;
    }

    // format the field's FIX text into out, which has room for text_size characters: where it ends
    char* format(char* out) const {
        *out = value;
        return out + 1;
    }

  protected:
    type value;
};

#pragma pack(pop)

static_assert(sizeof(TimeInForce) == TimeInForce::size);
static_assert(std::is_trivially_copyable_v<TimeInForce>);
}
