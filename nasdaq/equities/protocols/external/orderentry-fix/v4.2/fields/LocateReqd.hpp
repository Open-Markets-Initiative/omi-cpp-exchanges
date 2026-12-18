#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// LocateReqd, FIX tag 114
struct LocateReqd {

    static constexpr auto name = "LocateReqd";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 114;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type broker_not_required_to_locate = 'N';
    static constexpr type broker_responsible_for_locating = 'Y';

    // default constructor
    constexpr LocateReqd()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit LocateReqd(const type &held)
     : value{ held } {}

    // get value of LocateReqd field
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

static_assert(sizeof(LocateReqd) == LocateReqd::size);
static_assert(std::is_trivially_copyable_v<LocateReqd>);
}
