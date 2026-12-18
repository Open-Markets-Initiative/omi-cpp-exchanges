#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// order_number_1
struct order_number_1 {

    static constexpr const char* name = "order_number_1";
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

    constexpr order_number_1()
     : value{ 0 } {}

    order_number_1(double v)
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
