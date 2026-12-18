#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// ExecInst, FIX tag 18
struct ExecInst {

    static constexpr auto name = "ExecInst";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 18;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // values
    static constexpr std::string_view trade_now = "B";
    static constexpr std::string_view inav_pegging = "I";
    static constexpr std::string_view midpoint_peg = "M";
    static constexpr std::string_view no_peg = "N";
    static constexpr std::string_view market_peg = "P";
    static constexpr std::string_view quoting_peg_market_makers_only = "Q";
    static constexpr std::string_view primary_peg = "R";
    static constexpr std::string_view trade_now_opt_out = "b";
    static constexpr std::string_view inter_market_sweep_order_iso = "f";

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
