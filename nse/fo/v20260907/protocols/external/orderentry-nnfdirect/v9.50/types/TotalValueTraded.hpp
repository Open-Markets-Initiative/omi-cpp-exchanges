#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// total_value_traded
struct total_value_traded {

    static constexpr const char* name = "total_value_traded";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = false;

    using result_type = required<double>;
    using storage_type = result_type;

    // Its bytes reversed, not its value: the wire holds a big-endian double.
    static double swapped(double v) {
        std::uint64_t bits;
        std::memcpy(&bits, &v, sizeof bits);
        bits = __builtin_bswap64(bits);
        std::memcpy(&v, &bits, sizeof v);
        return v;
    }

    constexpr total_value_traded()
     : value{ 0 } {}

    total_value_traded(double v)
     : value{ swapped(v) } {}

    [[nodiscard]] result_type get() const {
        return result_type{swapped(value)};
    }

    void set(double v) {
        value = swapped(v);
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    double value;
};
}
