#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// ExtendedReasonCode, FIX tag 22204
struct ExtendedReasonCode {

    static constexpr auto name = "ExtendedReasonCode";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 22204;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // default constructor
    constexpr ExtendedReasonCode()
     : value{} {}

    // standard constructor
    constexpr explicit ExtendedReasonCode(const type &held)
     : value{ held } {}

    // text constructor: the characters that fit, the rest null
    constexpr explicit ExtendedReasonCode(std::string_view text)
     : value{} {
        for (std::size_t index = 0; index < size && index < text.size(); ++index) {
            value[index] = text[index];
        }
    }

    // get value of ExtendedReasonCode field: its characters up to the fill (null or space) after the last of them
    [[nodiscard]] constexpr std::string_view get() const {
        return std::string_view{value.data(), length()};
    }

    // runtime length of field
    [[nodiscard]] constexpr std::size_t length() const {
        std::size_t index = size;
        for (; index > 0; --index) {
            if (value[index - 1] != '\0' && value[index - 1] != ' ') {
                break;
            }
        }

        return index;
    }

    // parse the field's FIX text, the characters between its = and SOH: false, and the value kept, where they are more than it holds
    bool parse(std::string_view text) {
        if (text.size() > size) {
            return false;
        }
        std::memcpy(value.data(), text.data(), text.size());
        std::memset(value.data() + text.size(), 0, size - text.size());
        return true;
    }

    // format the field's FIX text into out, which has room for text_size characters: where it ends
    char* format(char* out) const {
        const auto count = length();
        std::memcpy(out, value.data(), count);
        return out + count;
    }

  protected:
    type value;
};

#pragma pack(pop)

static_assert(sizeof(ExtendedReasonCode) == ExtendedReasonCode::size);
static_assert(std::is_trivially_copyable_v<ExtendedReasonCode>);
}
