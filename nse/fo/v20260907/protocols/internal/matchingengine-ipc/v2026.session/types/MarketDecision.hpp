#pragma once

#include <cstddef>
#include <cstdint>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

// market_decision
struct market_decision {

    static constexpr const char* name = "market_decision";
    static constexpr std::size_t size = 8;
    static constexpr bool is_optional = false;

    using result_type = required<std::uint64_t>;
    using storage_type = result_type;

    constexpr market_decision()
     : value{ 0 } {}

    constexpr market_decision(std::uint64_t v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(std::uint64_t v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(0);
    }

  protected:
    std::uint64_t value;
};
}
