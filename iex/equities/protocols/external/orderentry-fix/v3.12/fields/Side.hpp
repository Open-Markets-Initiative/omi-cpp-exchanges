#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// Side, FIX tag 54
struct Side {

    static constexpr auto name = "Side";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 54;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type buy = '1';
    static constexpr type sell_long = '2';
    static constexpr type sell_short = '5';
    static constexpr type sell_short_exempt = '6';

    // default constructor
    constexpr Side()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit Side(const type &held)
     : value{ held } {}

    // get value of Side field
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

static_assert(sizeof(Side) == Side::size);
static_assert(std::is_trivially_copyable_v<Side>);
}
