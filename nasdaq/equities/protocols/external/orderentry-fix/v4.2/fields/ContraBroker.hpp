#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// ContraBroker, FIX tag 375
struct ContraBroker {

    static constexpr auto name = "ContraBroker";
    static constexpr std::size_t size = 256;
    static constexpr std::uint32_t tag = 375;
    static constexpr std::size_t text_size = 256;
    using type = std::array<char, size>;

    // values
    static constexpr std::string_view routed_to_24_exchange = "24EQ";
    static constexpr std::string_view routed_to_nyse_arca = "ARCX";
    static constexpr std::string_view routed_to_bats = "BATS";
    static constexpr std::string_view routed_to_bats_y = "BATY";
    static constexpr std::string_view routed_to_edga = "EDGA";
    static constexpr std::string_view routed_to_edgx = "EDGX";
    static constexpr std::string_view routed_to_miax_pearl_equities = "EPRL";
    static constexpr std::string_view routed_to_iex = "IEXG";
    static constexpr std::string_view routed_to_long_term_stock_exchange = "LTSE";
    static constexpr std::string_view routed_to_members_exchange = "MEMX";
    static constexpr std::string_view routed_to_nyse_american = "XASE";
    static constexpr std::string_view routed_to_nasdaq_bx = "XBOS";
    static constexpr std::string_view routed_to_nyse_chicago = "XCHI";
    static constexpr std::string_view routed_to_nyse_national = "XCIS";
    static constexpr std::string_view routed_to_nasdaq_stock_market = "XNAS";
    static constexpr std::string_view routed_to_nyse = "XNYS";
    static constexpr std::string_view routed_to_nasdaq_psx = "XPSX";
    static constexpr std::string_view routed_to_non_reg_nms_protected_venue = "offX";

    // default constructor
    constexpr ContraBroker()
     : value{} {}

    // standard constructor
    constexpr explicit ContraBroker(const type &held)
     : value{ held } {}

    // text constructor: the characters that fit, the rest null
    constexpr explicit ContraBroker(std::string_view text)
     : value{} {
        for (std::size_t index = 0; index < size && index < text.size(); ++index) {
            value[index] = text[index];
        }
    }

    // get value of ContraBroker field: its characters up to the fill (null or space) after the last of them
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

static_assert(sizeof(ContraBroker) == ContraBroker::size);
static_assert(std::is_trivially_copyable_v<ContraBroker>);
}
