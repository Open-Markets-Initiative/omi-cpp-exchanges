#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

// open_interest_double
struct open_interest_double {

    static constexpr const char* name = "open_interest_double";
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

    constexpr open_interest_double()
     : value{ 0 } {}

    open_interest_double(double v)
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
