#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// CustomerType, FIX tag 20006
struct CustomerType {

    static constexpr auto name = "CustomerType";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 20006;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type not_a_retail_designated_order_default = 'N';
    static constexpr type retail_designated_order = 'R';

    // default constructor
    constexpr CustomerType()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit CustomerType(const type &held)
     : value{ held } {}

    // get value of CustomerType field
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

static_assert(sizeof(CustomerType) == CustomerType::size);
static_assert(std::is_trivially_copyable_v<CustomerType>);
}
