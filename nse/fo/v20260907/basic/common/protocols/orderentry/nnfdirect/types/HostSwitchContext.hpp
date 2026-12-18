#pragma once

#include <cstddef>
#include <optional>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// host_switch_context
struct host_switch_context {

    static constexpr const char* name = "host_switch_context";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = true;

    using result_type = std::optional<char>;
    using storage_type = result_type;

    constexpr host_switch_context()
     : value{ 0 } {}

    constexpr host_switch_context(char v)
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
