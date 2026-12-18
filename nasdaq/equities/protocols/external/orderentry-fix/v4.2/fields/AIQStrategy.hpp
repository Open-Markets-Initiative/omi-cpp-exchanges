#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// AIQStrategy, FIX tag 7928
struct AIQStrategy {

    static constexpr auto name = "AIQStrategy";
    static constexpr std::size_t size = 1;
    static constexpr std::uint32_t tag = 7928;
    static constexpr std::size_t text_size = 1;
    using type = char;

    // values
    static constexpr type use_port_default = '*';
    static constexpr type match_any_level_decrement_both_no_details = '0';
    static constexpr type match_any_level_decrement_both = '1';
    static constexpr type match_any_level_cancel_oldest = '2';
    static constexpr type match_any_level_cancel_newest = '4';
    static constexpr type match_any_level_use_remover = '5';
    static constexpr type firm_level_decrement_both = 'D';
    static constexpr type affiliate_level_decrement_both = 'E';
    static constexpr type disabled = 'N';
    static constexpr type firm_level_cancel_oldest = 'O';
    static constexpr type affiliate_level_cancel_oldest = 'P';
    static constexpr type firm_level_use_remover = 'R';
    static constexpr type affiliate_level_use_remover = 'S';
    static constexpr type firm_level_cancel_newest = 'W';
    static constexpr type affiliate_level_cancel_newest = 'X';
    static constexpr type firm_level_decrement_both_no_details = 'Y';
    static constexpr type affiliate_level_decrement_both_no_details = 'Z';
    static constexpr type organization_level_decrement_both = 'd';
    static constexpr type organization_level_cancel_oldest = 'o';
    static constexpr type organization_level_use_remover = 'r';
    static constexpr type organization_level_cancel_newest = 'w';
    static constexpr type organization_level_decrement_both_no_details = 'y';

    // default constructor
    constexpr AIQStrategy()
     : value{ '\0' } {}

    // standard constructor
    constexpr explicit AIQStrategy(const type &held)
     : value{ held } {}

    // get value of AIQStrategy field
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

static_assert(sizeof(AIQStrategy) == AIQStrategy::size);
static_assert(std::is_trivially_copyable_v<AIQStrategy>);
}
