#pragma once

#include <cstddef>
#include <array>
#include <span>
#include <algorithm>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// third_reserved_16
struct third_reserved_16 {

    static constexpr const char* name = "third_reserved_16";
    static constexpr std::size_t size = 16;
    static constexpr bool is_optional = false;

    using result_type = required<const std::array<std::uint8_t, 16>&>;
    using storage_type = result_type;

    constexpr third_reserved_16()
     : value{} {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(std::span<const std::uint8_t> src) {
        auto len = std::min(src.size(), value.size());
        std::copy_n(src.begin(), len, value.begin());
    }

    constexpr void set(result_type v) {
        if (v.has_value())
            set(std::span<const std::uint8_t>(v.value().data(), v.value().size()));
    }

  protected:
    std::array<std::uint8_t, 16> value;
};
}
