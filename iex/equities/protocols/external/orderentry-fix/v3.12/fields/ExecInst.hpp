#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// ExecInst, FIX tag 18
struct ExecInst {

    static constexpr auto name = "ExecInst";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 18;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // values
    static constexpr std::string_view automated_execution_order_private_no_broker_intervention = "1";
    static constexpr std::string_view midpoint_peg = "M";
    static constexpr std::string_view market_peg = "P";
    static constexpr std::string_view market_maker_peg = "Q";
    static constexpr std::string_view primary_peg = "R";
    static constexpr std::string_view discretionary_peg = "d";
    static constexpr std::string_view iso = "f";
    static constexpr std::string_view iex_only = "i";
    static constexpr std::string_view discretionary_limit = "j";
    static constexpr std::string_view offset_peg = "o";
    static constexpr std::string_view router_r_taken_as_u = "r";
    static constexpr std::string_view router_s_taken_as_u = "s";
    static constexpr std::string_view router_t_taken_as_u = "t";
    static constexpr std::string_view router = "u";
    static constexpr std::string_view trade_at_iso = "y";
    static constexpr std::string_view corporate_d_peg = "z";

    // default constructor
    constexpr ExecInst()
     : value{} {}

    // standard constructor
    constexpr explicit ExecInst(const type &held)
     : value{ held } {}

    // text constructor: the characters that fit, the rest null
    constexpr explicit ExecInst(std::string_view text)
     : value{} {
        for (std::size_t index = 0; index < size && index < text.size(); ++index) {
            value[index] = text[index];
        }
    }

    // get value of ExecInst field: its characters up to the fill (null or space) after the last of them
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

static_assert(sizeof(ExecInst) == ExecInst::size);
static_assert(std::is_trivially_copyable_v<ExecInst>);
}
