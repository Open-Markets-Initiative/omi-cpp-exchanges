#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdint>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// party_role_qualifiers
struct party_role_qualifiers {

    using type = uint8_t;

    static constexpr type client_id_qualifier = type{0x3} << 0;
    static constexpr type investor_information_qualifier = type{0x3} << 2;
    static constexpr type executing_trader_qualifier = type{0x3} << 4;

    static constexpr const char* name = "party_role_qualifiers";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<uint8_t>;
    using storage_type = result_type;

    constexpr party_role_qualifiers()
     : value{ 0 } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(uint8_t v) {
        value = v;
    }

    constexpr void set(result_type v) {
        if (v.has_value())
            set(v.value());
        else
            set(type{0});
    }

    [[nodiscard]] constexpr bool has(type bit) const { return (value & bit) != 0; }
    constexpr void set(type bit, bool enabled) { if (enabled) value |= bit; else value &= static_cast<type>(~bit); }

    [[nodiscard]] constexpr type get_client_id_qualifier() const { return static_cast<type>((value & client_id_qualifier) >> 0); }
    [[nodiscard]] constexpr type get_investor_information_qualifier() const { return static_cast<type>((value & investor_information_qualifier) >> 2); }
    [[nodiscard]] constexpr type get_executing_trader_qualifier() const { return static_cast<type>((value & executing_trader_qualifier) >> 4); }

    constexpr void set_client_id_qualifier(type v) { const type held = static_cast<type>((value & static_cast<type>(~client_id_qualifier)) | ((v << 0) & client_id_qualifier)); value = held; }
    constexpr void set_investor_information_qualifier(type v) { const type held = static_cast<type>((value & static_cast<type>(~investor_information_qualifier)) | ((v << 2) & investor_information_qualifier)); value = held; }
    constexpr void set_executing_trader_qualifier(type v) { const type held = static_cast<type>((value & static_cast<type>(~executing_trader_qualifier)) | ((v << 4) & executing_trader_qualifier)); value = held; }

  protected:
    type value;
};
}
