#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// HeartBtInt, FIX tag 108
struct HeartBtInt {

    static constexpr auto name = "HeartBtInt";
    static constexpr std::size_t size = 4;
    static constexpr std::uint32_t tag = 108;
    static constexpr std::size_t text_size = 11;
    using type = std::int32_t;

    // default constructor
    constexpr HeartBtInt()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit HeartBtInt(const type &held)
     : value{ held } {}

    // get value of HeartBtInt field
    [[nodiscard]] constexpr type get() const {
        return value;
    }

    // parse the field's FIX text, the characters between its = and SOH: false, and the value kept, where they are no whole number it holds
    bool parse(std::string_view text) {
        type parsed{};
        const auto read = std::from_chars(text.data(), text.data() + text.size(), parsed);
        if (read.ec != std::errc{} || read.ptr != text.data() + text.size()) {
            return false;
        }
        value = parsed;
        return true;
    }

    // format the field's FIX text into out, which has room for text_size characters: where it ends
    char* format(char* out) const {
        return std::to_chars(out, out + text_size, value).ptr;
    }

  protected:
    type value;
};

#pragma pack(pop)

static_assert(sizeof(HeartBtInt) == HeartBtInt::size);
static_assert(std::is_trivially_copyable_v<HeartBtInt>);
}
