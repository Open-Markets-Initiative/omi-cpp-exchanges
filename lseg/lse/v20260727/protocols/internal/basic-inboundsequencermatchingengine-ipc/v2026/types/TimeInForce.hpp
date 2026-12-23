#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026 {

// time_in_force
struct time_in_force {

    enum class enum_type : std::uint8_t {
        day = 0,
        ioc = 3,
        fok = 4,
        opg = 5,
        gtd = 6,
        gtt = 8,
        atc = 10,
        cpx = 12,
        gfa = 50,
        gfx = 51,
        gfs = 52,
        avd = 54,
        avc = 55
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 13> from_string_map = {{
        {"Atc", enum_type::atc},
        {"Avc", enum_type::avc},
        {"Avd", enum_type::avd},
        {"Cpx", enum_type::cpx},
        {"Day", enum_type::day},
        {"Fok", enum_type::fok},
        {"Gfa", enum_type::gfa},
        {"Gfs", enum_type::gfs},
        {"Gfx", enum_type::gfx},
        {"Gtd", enum_type::gtd},
        {"Gtt", enum_type::gtt},
        {"Ioc", enum_type::ioc},
        {"Opg", enum_type::opg}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::day: return "Day";
            case enum_type::ioc: return "Ioc";
            case enum_type::fok: return "Fok";
            case enum_type::opg: return "Opg";
            case enum_type::gtd: return "Gtd";
            case enum_type::gtt: return "Gtt";
            case enum_type::atc: return "Atc";
            case enum_type::cpx: return "Cpx";
            case enum_type::gfa: return "Gfa";
            case enum_type::gfx: return "Gfx";
            case enum_type::gfs: return "Gfs";
            case enum_type::avd: return "Avd";
            case enum_type::avc: return "Avc";
            default: return "unknown";
        }
    }

    static constexpr std::optional<enum_type> from_string(std::string_view str) {
        auto it = std::lower_bound(
            from_string_map.begin(),
            from_string_map.end(),
            str,
            [](const auto& pair, std::string_view s) { return pair.first < s; }
        );
        if (it != from_string_map.end() && it->first == str) {
            return it->second;
        }
        return std::nullopt;
    }

    static constexpr const char* name = "time_in_force";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<time_in_force::enum_type>;
    using storage_type = result_type;

    constexpr time_in_force()
     : value{ enum_type{} } {}

    constexpr time_in_force(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::avc);
    }

  protected:
    enum_type value;
};
}
