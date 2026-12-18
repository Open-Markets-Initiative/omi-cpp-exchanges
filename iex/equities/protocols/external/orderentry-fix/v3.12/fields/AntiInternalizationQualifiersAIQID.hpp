#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// AntiInternalizationQualifiersAIQID, FIX tag 7928
struct AntiInternalizationQualifiersAIQID {

    static constexpr auto name = "AntiInternalizationQualifiersAIQID";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 7928;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // default constructor
    constexpr AntiInternalizationQualifiersAIQID()
     : value{} {}

    // standard constructor
    constexpr explicit AntiInternalizationQualifiersAIQID(const type &held)
     : value{ held } {}

    // text constructor: the characters that fit, the rest null
    constexpr explicit AntiInternalizationQualifiersAIQID(std::string_view text)
     : value{} {
        for (std::size_t index = 0; index < size && index < text.size(); ++index) {
            value[index] = text[index];
        }
    }

    // get value of AntiInternalizationQualifiersAIQID field: its characters up to the fill (null or space) after the last of them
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

static_assert(sizeof(AntiInternalizationQualifiersAIQID) == AntiInternalizationQualifiersAIQID::size);
static_assert(std::is_trivially_copyable_v<AntiInternalizationQualifiersAIQID>);
}
