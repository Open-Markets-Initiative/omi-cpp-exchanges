#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// MPIDFilter, FIX tag 20101
struct MPIDFilter {

    static constexpr auto name = "MPIDFilter";
    static constexpr std::size_t size = 4;
    static constexpr std::uint32_t tag = 20101;
    static constexpr std::size_t text_size = 11;
    using type = std::int32_t;

    // values
    static constexpr type take_bulk_action_explicitly_for_this_mpid_on_this_session = 0;
    static constexpr type take_bulk_action_across_mpids_on_this_session = 1;

    // default constructor
    constexpr MPIDFilter()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit MPIDFilter(const type &held)
     : value{ held } {}

    // get value of MPIDFilter field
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

static_assert(sizeof(MPIDFilter) == MPIDFilter::size);
static_assert(std::is_trivially_copyable_v<MPIDFilter>);
}
