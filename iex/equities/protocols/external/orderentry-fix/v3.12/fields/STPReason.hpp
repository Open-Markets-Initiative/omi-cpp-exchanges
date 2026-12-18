#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// STPReason, FIX tag 21004
struct STPReason {

    static constexpr auto name = "STPReason";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 21004;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type cancel_both = 'B';
    static constexpr type decrement_larger_original_order_quantity_and_cancel_smaller = 'D';
    static constexpr type cancel_newest = 'N';
    static constexpr type cancel_oldest = 'O';
    static constexpr type cancel_smaller = 'S';

    // default constructor
    constexpr STPReason()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit STPReason(const type &held)
     : value{ held } {}

    // get value of STPReason field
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

static_assert(sizeof(STPReason) == STPReason::size);
static_assert(std::is_trivially_copyable_v<STPReason>);
}
