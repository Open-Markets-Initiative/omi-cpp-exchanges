#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// DisplayInst, FIX tag 9140
struct DisplayInst {

    static constexpr auto name = "DisplayInst";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 9140;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type attributable_price_to_display = 'A';
    static constexpr type m_elo_and_continuous_book_midpoint = 'B';
    static constexpr type imbalance_only = 'I';
    static constexpr type post_only_and_attributable_price_to_display = 'L';
    static constexpr type mid_point_peg_tag_18_must_be_n = 'M';
    static constexpr type non_display_required_for_midpoint_orders = 'N';
    static constexpr type retail_order_type_1 = 'O';
    static constexpr type post_only = 'P';
    static constexpr type retail_price_improvement_order = 'Q';
    static constexpr type retail_order_type_2 = 'T';
    static constexpr type mid_point_peg_post_only = 'W';
    static constexpr type anonymous_price_to_comply = 'Y';
    static constexpr type direct_listing_capital_raise = 'd';
    static constexpr type mid_point_peg_and_trade_now = 'm';
    static constexpr type non_display_and_trade_now = 'n';

    // default constructor
    constexpr DisplayInst()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit DisplayInst(const type &held)
     : value{ held } {}

    // get value of DisplayInst field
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

static_assert(sizeof(DisplayInst) == DisplayInst::size);
static_assert(std::is_trivially_copyable_v<DisplayInst>);
}
