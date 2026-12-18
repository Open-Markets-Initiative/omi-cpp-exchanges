#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// LastMkt, FIX tag 30
struct LastMkt {

    static constexpr auto name = "LastMkt";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 30;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // values
    static constexpr std::string_view field24x_national_exchange = "24EQ";
    static constexpr std::string_view nyse_arca = "ARCX";
    static constexpr std::string_view cboe_bzx_exchange = "BATS";
    static constexpr std::string_view cboe_byx_exchange = "BATY";
    static constexpr std::string_view cboe_edga_exchange = "EDGA";
    static constexpr std::string_view cboe_edgx_exchange = "EDGX";
    static constexpr std::string_view miax_pearl_equities = "EPRL";
    static constexpr std::string_view investors_exchange = "IEXG";
    static constexpr std::string_view long_term_stock_exchange = "LTSE";
    static constexpr std::string_view memx_llc = "MEMX";
    static constexpr std::string_view texas_stock_exchange = "TXSE";
    static constexpr std::string_view nyse_american = "XASE";
    static constexpr std::string_view nasdaq_bx = "XBOS";
    static constexpr std::string_view nyse_chicago = "XCHI";
    static constexpr std::string_view nyse_national = "XCIS";
    static constexpr std::string_view nasdaq_stock_exchange = "XNGS";
    static constexpr std::string_view new_york_stock_exchange = "XNYS";
    static constexpr std::string_view nasdaq_psx = "XPHL";

    // default constructor
    constexpr LastMkt()
     : value{} {}

    // standard constructor
    constexpr explicit LastMkt(const type &held)
     : value{ held } {}

    // text constructor: the characters that fit, the rest null
    constexpr explicit LastMkt(std::string_view text)
     : value{} {
        for (std::size_t index = 0; index < size && index < text.size(); ++index) {
            value[index] = text[index];
        }
    }

    // get value of LastMkt field: its characters up to the fill (null or space) after the last of them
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

static_assert(sizeof(LastMkt) == LastMkt::size);
static_assert(std::is_trivially_copyable_v<LastMkt>);
}
