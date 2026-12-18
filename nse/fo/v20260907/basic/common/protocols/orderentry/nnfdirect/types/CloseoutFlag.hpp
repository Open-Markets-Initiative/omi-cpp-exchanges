#pragma once

#include <cstddef>
#include <optional>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// closeout_flag
struct closeout_flag {

    static constexpr const char* name = "closeout_flag";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = true;

    using result_type = std::optional<char>;
    using storage_type = result_type;

    constexpr closeout_flag()
     : value{ 0 } {}

    constexpr closeout_flag(char v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(char v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    char value;
};
}
