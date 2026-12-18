#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// ExtendedExecInst, FIX tag 9416
struct ExtendedExecInst {

    static constexpr auto name = "ExtendedExecInst";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 9416;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type fixed_midpoint_peg = 'F';
    static constexpr type retail = 'R';
    static constexpr type retail_liquidity_provider = 'T';

    // default constructor
    constexpr ExtendedExecInst()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit ExtendedExecInst(const type &held)
     : value{ held } {}

    // get value of ExtendedExecInst field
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

static_assert(sizeof(ExtendedExecInst) == ExtendedExecInst::size);
static_assert(std::is_trivially_copyable_v<ExtendedExecInst>);
}
