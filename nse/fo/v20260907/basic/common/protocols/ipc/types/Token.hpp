#pragma once

#include <cstddef>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::basicmatchingengine::ipc::v2026_basic {

// token
struct token {

    static constexpr const char* name = "token";
    static constexpr std::size_t size = 4;
    static constexpr bool is_optional = false;

    using result_type = required<std::int32_t>;
    using storage_type = result_type;

    constexpr token()
     : value{ 0 } {}

    constexpr token(std::int32_t v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(std::int32_t v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    std::int32_t value;
};
}
