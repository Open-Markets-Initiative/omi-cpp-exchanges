#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>

namespace iexequities::order_entry {

#pragma pack(push, 1)

// SessionRejectReason, FIX tag 373
struct SessionRejectReason {

    static constexpr auto name = "SessionRejectReason";
    static constexpr std::size_t size = 4;
    static constexpr std::uint32_t tag = 373;
    static constexpr std::size_t text_size = 11;
    using type = std::int32_t;

    // values
    static constexpr type invalid_tag_number = 0;
    static constexpr type required_tag_missing = 1;
    static constexpr type sendingtime_accuracy_problem = 10;
    static constexpr type invalid_msgtype = 11;
    static constexpr type tag_not_defined_for_this_message_type = 2;
    static constexpr type undefined_tag = 3;
    static constexpr type tag_specified_without_a_value = 4;
    static constexpr type value_is_incorrect_for_this_tag = 5;
    static constexpr type incorrect_data_format_for_value = 6;
    static constexpr type decryption_problem = 7;
    static constexpr type signature_problem = 8;
    static constexpr type compid_problem = 9;

    // default constructor
    constexpr SessionRejectReason()
     : value{ 0 } {}

    // standard constructor
    constexpr explicit SessionRejectReason(const type &held)
     : value{ held } {}

    // get value of SessionRejectReason field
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

static_assert(sizeof(SessionRejectReason) == SessionRejectReason::size);
static_assert(std::is_trivially_copyable_v<SessionRejectReason>);
}
