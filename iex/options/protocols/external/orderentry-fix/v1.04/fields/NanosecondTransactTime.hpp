#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include "UtcTimestamp.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// NanosecondTransactTime, FIX tag 20010
struct NanosecondTransactTime {

    static constexpr auto name = "NanosecondTransactTime";
    static constexpr std::size_t size = 8;
    static constexpr std::uint32_t tag = 20010;
    static constexpr std::size_t text_size = 27;
    using type = std::uint64_t;

    // default constructor
    constexpr NanosecondTransactTime()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit NanosecondTransactTime(const type &held)
     : value{ held } {}

    // get value of NanosecondTransactTime field: nanoseconds since the Unix epoch, UTC
    [[nodiscard]] constexpr type get() const {
        return value;
    }

    // parse the field's FIX text, the characters between its = and SOH, a UTCTimestamp
    // (YYYYMMDD-HH:MM:SS, then up to nine digits of the second): false, and the value kept, where they are none
    bool parse(std::string_view text) {
        type parsed{};
        if (!utc_timestamp::parse(text, parsed)) {
            return false;
        }
        value = parsed;
        return true;
    }

    // format the field's FIX text into out, which has room for text_size characters: where it ends.
    // Milliseconds, or as many more digits as the value holds
    char* format(char* out) const {
        return utc_timestamp::format(out, value);
    }

  protected:
    type value;
};

#pragma pack(pop)

static_assert(sizeof(NanosecondTransactTime) == NanosecondTransactTime::size);
static_assert(std::is_trivially_copyable_v<NanosecondTransactTime>);
}
