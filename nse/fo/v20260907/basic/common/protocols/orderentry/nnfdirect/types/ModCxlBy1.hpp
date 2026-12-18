#pragma once

#include <cstddef>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// mod_cxl_by_1
struct mod_cxl_by_1 {

    static constexpr const char* name = "mod_cxl_by_1";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<char>;
    using storage_type = result_type;

    constexpr mod_cxl_by_1()
     : value{ 0 } {}

    constexpr mod_cxl_by_1(char v)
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
