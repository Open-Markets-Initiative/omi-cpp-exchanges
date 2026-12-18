#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// CxlPxBack, FIX tag 20050
struct CxlPxBack {

    static constexpr auto name = "CxlPxBack";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 20050;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type cancel_order = 'C';
    static constexpr type no_action = 'N';
    static constexpr type re_price_to_the_less_aggressive_of_the_order_s_limit_price_or_the_nbb_for_buys_nbo_for_sells = 'U';

    // default constructor
    constexpr CxlPxBack()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit CxlPxBack(const type &held)
     : value{ held } {}

    // get value of CxlPxBack field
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

static_assert(sizeof(CxlPxBack) == CxlPxBack::size);
static_assert(std::is_trivially_copyable_v<CxlPxBack>);
}
