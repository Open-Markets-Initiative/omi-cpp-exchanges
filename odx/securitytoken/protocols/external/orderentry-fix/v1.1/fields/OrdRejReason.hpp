#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// OrdRejReason, FIX tag 103
struct OrdRejReason {

    static constexpr auto name = "OrdRejReason";
    static constexpr std::size_t size = 4;
    static constexpr std::uint32_t tag = 103;
    static constexpr std::size_t text_size = 11;
    using type = std::int32_t;

    // values
    static constexpr type unknown_symbol = 1;
    static constexpr type incorrect_quantity = 13;
    static constexpr type price_exceeds_current_price_band = 16;
    static constexpr type duplicate_order_e_g_duplicate_cl_ord_id_11 = 6;
    static constexpr type other = 99;

    // default constructor
    constexpr OrdRejReason()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit OrdRejReason(const type &held)
     : value{ held } {}

    // get value of OrdRejReason field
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

static_assert(sizeof(OrdRejReason) == OrdRejReason::size);
static_assert(std::is_trivially_copyable_v<OrdRejReason>);
}
