#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

// tif
struct tif {

    enum class enum_type : std::uint8_t {
        day = 0,
        immediate_or_cancel_ioc = 3,
        fill_or_kill_fok = 4,
        at_the_opening_opg = 5,
        good_till_date_gtd = 6,
        good_till_time_gtt = 8,
        at_the_close_atc = 10,
        closing_price_cross_cpx = 12,
        good_for_auction_gfa = 50,
        good_for_intraday_auction_gfx = 51,
        good_for_scheduled_auction_gfs = 52,
        auction_volume_discovery_avd = 54,
        auction_volume_close_avc = 55
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 13> from_string_map = {{
        {"At The Close Atc", enum_type::at_the_close_atc},
        {"At The Opening Opg", enum_type::at_the_opening_opg},
        {"Auction Volume Close Avc", enum_type::auction_volume_close_avc},
        {"Auction Volume Discovery Avd", enum_type::auction_volume_discovery_avd},
        {"Closing Price Cross Cpx", enum_type::closing_price_cross_cpx},
        {"Day", enum_type::day},
        {"Fill Or Kill Fok", enum_type::fill_or_kill_fok},
        {"Good For Auction Gfa", enum_type::good_for_auction_gfa},
        {"Good For Intraday Auction Gfx", enum_type::good_for_intraday_auction_gfx},
        {"Good For Scheduled Auction Gfs", enum_type::good_for_scheduled_auction_gfs},
        {"Good Till Date Gtd", enum_type::good_till_date_gtd},
        {"Good Till Time Gtt", enum_type::good_till_time_gtt},
        {"Immediate Or Cancel Ioc", enum_type::immediate_or_cancel_ioc}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::day: return "Day";
            case enum_type::immediate_or_cancel_ioc: return "Immediate Or Cancel Ioc";
            case enum_type::fill_or_kill_fok: return "Fill Or Kill Fok";
            case enum_type::at_the_opening_opg: return "At The Opening Opg";
            case enum_type::good_till_date_gtd: return "Good Till Date Gtd";
            case enum_type::good_till_time_gtt: return "Good Till Time Gtt";
            case enum_type::at_the_close_atc: return "At The Close Atc";
            case enum_type::closing_price_cross_cpx: return "Closing Price Cross Cpx";
            case enum_type::good_for_auction_gfa: return "Good For Auction Gfa";
            case enum_type::good_for_intraday_auction_gfx: return "Good For Intraday Auction Gfx";
            case enum_type::good_for_scheduled_auction_gfs: return "Good For Scheduled Auction Gfs";
            case enum_type::auction_volume_discovery_avd: return "Auction Volume Discovery Avd";
            case enum_type::auction_volume_close_avc: return "Auction Volume Close Avc";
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

    static constexpr const char* name = "tif";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<tif::enum_type>;
    using storage_type = result_type;

    constexpr tif()
     : value{ enum_type{} } {}

    constexpr tif(enum_type v)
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
            set(enum_type::auction_volume_close_avc);
    }

  protected:
    enum_type value;
};
}
