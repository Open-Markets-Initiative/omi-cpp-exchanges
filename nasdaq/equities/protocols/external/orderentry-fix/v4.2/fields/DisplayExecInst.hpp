#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// DisplayExecInst, FIX tag 9391
struct DisplayExecInst {

    static constexpr auto name = "DisplayExecInst";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 9391;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type inav_peg = 'I';
    static constexpr type mid_peg = 'M';
    static constexpr type market_peg = 'P';
    static constexpr type quoting_peg = 'Q';
    static constexpr type primary_peg = 'R';

    // default constructor
    constexpr DisplayExecInst()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit DisplayExecInst(const type &held)
     : value{ held } {}

    // get value of DisplayExecInst field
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

static_assert(sizeof(DisplayExecInst) == DisplayExecInst::size);
static_assert(std::is_trivially_copyable_v<DisplayExecInst>);
}
