#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// TradeLiquidityIndicator, FIX tag 9730
struct TradeLiquidityIndicator {

    static constexpr auto name = "TradeLiquidityIndicator";
    static constexpr std::size_t size = 4;
    static constexpr std::uint32_t tag = 9730;
    static constexpr std::size_t text_size = 11;
    using type = std::int32_t;

    // values
    static constexpr type added_liquidity = 1;
    static constexpr type removed_liquidity = 2;
    static constexpr type routed = 3;
    static constexpr type opening_process = 4;
    static constexpr type re_opening_process = 5;
    static constexpr type sum_initiating = 6;
    static constexpr type sum_response = 7;
    static constexpr type sum_unrelated = 8;

    // default constructor
    constexpr TradeLiquidityIndicator()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit TradeLiquidityIndicator(const type &held)
     : value{ held } {}

    // get value of TradeLiquidityIndicator field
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

static_assert(sizeof(TradeLiquidityIndicator) == TradeLiquidityIndicator::size);
static_assert(std::is_trivially_copyable_v<TradeLiquidityIndicator>);
}
