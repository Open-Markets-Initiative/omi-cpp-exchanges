#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// BulkAction, FIX tag 20102
struct BulkAction {

    static constexpr auto name = "BulkAction";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 20102;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type cancel_and_block = 'B';
    static constexpr type cancel = 'C';
    static constexpr type unblock = 'U';

    // default constructor
    constexpr BulkAction()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit BulkAction(const type &held)
     : value{ held } {}

    // get value of BulkAction field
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

static_assert(sizeof(BulkAction) == BulkAction::size);
static_assert(std::is_trivially_copyable_v<BulkAction>);
}
