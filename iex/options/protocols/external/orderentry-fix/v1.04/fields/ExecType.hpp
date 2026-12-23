#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// ExecType, FIX tag 150
struct ExecType {

    static constexpr auto name = "ExecType";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 150;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type new_value = '0';
    static constexpr type partially_filled = '1';
    static constexpr type filled = '2';
    static constexpr type canceled = '4';
    static constexpr type replaced = '5';
    static constexpr type pending_cancel = '6';
    static constexpr type rejected = '8';
    static constexpr type restated = 'D';
    static constexpr type pending_replace = 'E';
    static constexpr type mass_cancel = 'M';

    // default constructor
    constexpr ExecType()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit ExecType(const type &held)
     : value{ held } {}

    // get value of ExecType field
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

static_assert(sizeof(ExecType) == ExecType::size);
static_assert(std::is_trivially_copyable_v<ExecType>);
}
