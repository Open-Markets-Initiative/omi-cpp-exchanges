#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// TradingSessionID, FIX tag 336
struct TradingSessionID {

    static constexpr auto name = "TradingSessionID";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 336;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // values
    static constexpr std::string_view real_estate_st = "1";
    static constexpr std::string_view bonds_st = "2";

    // default constructor
    constexpr TradingSessionID()
     : value{} {}

    // standard constructor
    constexpr explicit TradingSessionID(const type &held)
     : value{ held } {}

    // text constructor: the characters that fit, the rest null
    constexpr explicit TradingSessionID(std::string_view text)
     : value{} {
        for (std::size_t index = 0; index < size && index < text.size(); ++index) {
            value[index] = text[index];
        }
    }

    // get value of TradingSessionID field: its characters up to the fill (null or space) after the last of them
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

static_assert(sizeof(TradingSessionID) == TradingSessionID::size);
static_assert(std::is_trivially_copyable_v<TradingSessionID>);
}
