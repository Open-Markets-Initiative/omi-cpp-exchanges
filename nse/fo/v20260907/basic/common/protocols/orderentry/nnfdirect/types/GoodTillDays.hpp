#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// good_till_days
struct good_till_days {

    static constexpr const char* name = "good_till_days";
    static constexpr std::size_t size = 4;
    static constexpr bool is_optional = true;
    static constexpr std::int32_t null_value = 0;

    using result_type = std::optional<std::int32_t>;
    using storage_type = result_type;

    good_till_days()
     : value{ static_cast<std::int32_t>(__builtin_bswap32(null_value)) } {}

    good_till_days(std::int32_t v)
     : value{ static_cast<std::int32_t>(__builtin_bswap32(v)) } {}

    [[nodiscard]] result_type get() const {
        auto host = static_cast<std::int32_t>(__builtin_bswap32(value));
        return host == null_value ? std::nullopt : result_type{host};
    }

    void set(std::int32_t v) {
        value = __builtin_bswap32(v);
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(null_value);
    }

    void set_null() {
        value = static_cast<std::int32_t>(__builtin_bswap32(null_value));
    }

  protected:
    std::int32_t value;
};
}
