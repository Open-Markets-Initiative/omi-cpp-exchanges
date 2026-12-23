#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// AckStyle, FIX tag 20100
struct AckStyle {

    static constexpr auto name = "AckStyle";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 20100;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type order_canceled_messages_and_mass_cancel_acknowledgement = 'B';
    static constexpr type single_mass_cancel_acknowledgement = 'S';

    // default constructor
    constexpr AckStyle()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit AckStyle(const type &held)
     : value{ held } {}

    // get value of AckStyle field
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

static_assert(sizeof(AckStyle) == AckStyle::size);
static_assert(std::is_trivially_copyable_v<AckStyle>);
}
