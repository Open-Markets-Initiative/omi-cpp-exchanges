#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// LiquidityFlag, FIX tag 9882
struct LiquidityFlag {

    static constexpr auto name = "LiquidityFlag";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 9882;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type added_in_the_pre_market = '2';
    static constexpr type removed_in_the_pre_market = '3';
    static constexpr type displayed_liquidity_adding_order_improves_the_nbbo_in_the_pre_market = '5';
    static constexpr type displayed_liquidity_adding_order_improves_the_nbbo = '7';
    static constexpr type displayed_liquidity_adding_order_sets_the_qbbo_while_joining_the_nbbo = '8';
    static constexpr type non_displayed_adding_liquidity_in_the_pre_market = '9';
    static constexpr type added = 'A';
    static constexpr type routed_to_bx = 'B';
    static constexpr type closing_cross = 'C';
    static constexpr type dot = 'D';
    static constexpr type nyse_other = 'E';
    static constexpr type opening_trade_on_nyse = 'F';
    static constexpr type on_close_order_on_nyse = 'G';
    static constexpr type halt_ipo_cross = 'H';
    static constexpr type non_displayed_adding_liquidity = 'J';
    static constexpr type halt_cross = 'K';
    static constexpr type closing_cross_imbalance_only = 'L';
    static constexpr type open_cross_imbalance_only = 'M';
    static constexpr type passive_midpoint_execution = 'N';
    static constexpr type open_cross = 'O';
    static constexpr type routed_to_psx = 'P';
    static constexpr type removed = 'R';
    static constexpr type odd_lot_execution_on_nyse = 'S';
    static constexpr type executed_in_open_close_or_re_open_on_arca = 'T';
    static constexpr type added_liquidity_on_nyse = 'U';
    static constexpr type added_post_only = 'W';
    static constexpr type routed = 'X';
    static constexpr type re_routed_by_nyse = 'Y';
    static constexpr type retail_designated_execution_that_removed_liquidity = 'd';
    static constexpr type retail_designated_execution_that_added_displayed_liquidity = 'e';
    static constexpr type retail_designated_execution_that_added_non_displayed_liquidity = 'f';
    static constexpr type extended_trading_close_execution = 'i';
    static constexpr type rpi_retail_price_improving_order_provides_liquidity = 'j';
    static constexpr type added_liquidity_via_a_midpoint_order = 'k';
    static constexpr type removed_liquidity_at_a_midpoint = 'm';
    static constexpr type midpoint_extended_life_order_execution = 'n';
    static constexpr type retail_order_removes_rpi_liquidity = 'r';
    static constexpr type retail_order_removes_price_improving_non_displayed_liquidity_other_than_rpi_liquidity = 't';
    static constexpr type added_non_displayed_liquidity_via_a_reserve_order = 'u';
    static constexpr type midp_order_executed_on_away_nms_protected_market_center = 'v';
    static constexpr type midp_order_executed_on_off_exchange_venue = 'w';

    // default constructor
    constexpr LiquidityFlag()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit LiquidityFlag(const type &held)
     : value{ held } {}

    // get value of LiquidityFlag field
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

static_assert(sizeof(LiquidityFlag) == LiquidityFlag::size);
static_assert(std::is_trivially_copyable_v<LiquidityFlag>);
}
