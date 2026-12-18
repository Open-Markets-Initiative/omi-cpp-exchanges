#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// IntradayIndicativePrice, FIX tag 20007
struct IntradayIndicativePrice {

    static constexpr auto name = "IntradayIndicativePrice";
    static constexpr std::size_t size = 8;
    static constexpr std::uint32_t tag = 20007;
    static constexpr std::size_t text_size = 31;
    using type = double;

    // default constructor
    constexpr IntradayIndicativePrice()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit IntradayIndicativePrice(const type &held)
     : value{ held } {}

    // get value of IntradayIndicativePrice field
    [[nodiscard]] constexpr type get() const {
        return value;
    }

    // parse the field's FIX text, the characters between its = and SOH: false, and the value kept, where they are no decimal
    bool parse(std::string_view text) {
        type parsed{};
        const auto read = std::from_chars(text.data(), text.data() + text.size(), parsed);
        if (read.ec != std::errc{} || read.ptr != text.data() + text.size()) {
            return false;
        }
        value = parsed;
        return true;
    }

    // format the field's FIX text into out, which has room for text_size characters: where it ends.
    // Eight significant digits, as %.8g writes them
    char* format(char* out) const {
        char text[text_size + 1];
        const int written = std::snprintf(text, sizeof text, "%.8g", value);
        const auto length = written < 0 ? std::size_t{0} : static_cast<std::size_t>(written) < text_size ? static_cast<std::size_t>(written) : text_size;
        std::memcpy(out, text, length);
        return out + length;
    }

  protected:
    type value;
};

#pragma pack(pop)

static_assert(sizeof(IntradayIndicativePrice) == IntradayIndicativePrice::size);
static_assert(std::is_trivially_copyable_v<IntradayIndicativePrice>);
}
