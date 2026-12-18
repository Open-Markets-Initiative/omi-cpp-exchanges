#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// CrossTradeFlag, FIX tag 9355
struct CrossTradeFlag {

    static constexpr auto name = "CrossTradeFlag";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 9355;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type extended_trading_close = 'A';
    static constexpr type closing_cross = 'C';
    static constexpr type extended_life = 'E';
    static constexpr type opening_cross = 'O';

    // default constructor
    constexpr CrossTradeFlag()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit CrossTradeFlag(const type &held)
     : value{ held } {}

    // get value of CrossTradeFlag field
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

static_assert(sizeof(CrossTradeFlag) == CrossTradeFlag::size);
static_assert(std::is_trivially_copyable_v<CrossTradeFlag>);
}
