#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// CxlRejResponseTo, FIX tag 434
struct CxlRejResponseTo {

    static constexpr auto name = "CxlRejResponseTo";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 434;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type order_cancel_request = '1';
    static constexpr type order_cancel_replace_request = '2';

    // default constructor
    constexpr CxlRejResponseTo()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit CxlRejResponseTo(const type &held)
     : value{ held } {}

    // get value of CxlRejResponseTo field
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

static_assert(sizeof(CxlRejResponseTo) == CxlRejResponseTo::size);
static_assert(std::is_trivially_copyable_v<CxlRejResponseTo>);
}
