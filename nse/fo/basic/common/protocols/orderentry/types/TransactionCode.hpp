#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <type_traits>
#include "../cache/Required.hpp"

namespace nse::nsefo::orderentry::nnf::v9_50 {

// transaction_code
struct transaction_code {

    enum class enum_type : std::int16_t {
        security_open_price_message = 6013,
        security_master_change_message = 7305,
        instrument_master_change_message = 7324,
        participant_master_change_message = 7306,
        security_status_change_message = 7320,
        market_by_order_and_market_by_price_message = 7200,
        only_market_by_price_message = 7208,
        enhanced_only_market_by_price_message = 17208,
        ticker_and_market_index_message = 7202,
        enhanced_ticker_and_market_index_message = 17202,
        market_watch_round_robin_message = 7201,
        enhanced_market_watch_round_robin_message = 17201,
        indices_message = 7207,
        industry_index_update_message = 7203,
        spread_market_by_price_delta_message = 7211,
        enhanced_spread_market_by_price_delta_message = 17211,
        asset_open_interest_message = 7130,
        enhanced_asset_open_interest_message = 17130,
        limit_price_protection_range_message = 7220,
        turnover_exceeded_message_9010 = 9010,
        turnover_exceeded_message_9011 = 9011,
        sign_on_request_in_message = 2300,
        sign_on_request_out_message = 2301,
        sign_off_request_out_message = 2321,
        sign_off_request_in_message = 2320,
        order_entry_request_message = 2000,
        order_modification_request_message = 2040,
        order_cancellation_request_message = 2070,
        order_confirmation_message = 2073,
        order_modification_confirmation_message = 2074,
        trade_confirmation_message_2222 = 2222,
        trade_confirmation_message_2212 = 2212,
        trade_confirmation_message_2282 = 2282,
        trade_confirmation_message_2286 = 2286,
        trade_confirmation_message_2287 = 2287,
        trade_confirmation_message_2288 = 2288,
        heartbeat_message = 23506,
        order_cancellation_confirmation_message = 2075
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 38> from_string_map = {{
        {"Asset Open Interest Message", enum_type::asset_open_interest_message},
        {"Enhanced Asset Open Interest Message", enum_type::enhanced_asset_open_interest_message},
        {"Enhanced Market Watch Round Robin Message", enum_type::enhanced_market_watch_round_robin_message},
        {"Enhanced Only Market By Price Message", enum_type::enhanced_only_market_by_price_message},
        {"Enhanced Spread Market By Price Delta Message", enum_type::enhanced_spread_market_by_price_delta_message},
        {"Enhanced Ticker And Market Index Message", enum_type::enhanced_ticker_and_market_index_message},
        {"Heartbeat Message", enum_type::heartbeat_message},
        {"Indices Message", enum_type::indices_message},
        {"Industry Index Update Message", enum_type::industry_index_update_message},
        {"Instrument Master Change Message", enum_type::instrument_master_change_message},
        {"Limit Price Protection Range Message", enum_type::limit_price_protection_range_message},
        {"Market By Order And Market By Price Message", enum_type::market_by_order_and_market_by_price_message},
        {"Market Watch Round Robin Message", enum_type::market_watch_round_robin_message},
        {"Only Market By Price Message", enum_type::only_market_by_price_message},
        {"Order Cancellation Confirmation Message", enum_type::order_cancellation_confirmation_message},
        {"Order Cancellation Request Message", enum_type::order_cancellation_request_message},
        {"Order Confirmation Message", enum_type::order_confirmation_message},
        {"Order Entry Request Message", enum_type::order_entry_request_message},
        {"Order Modification Confirmation Message", enum_type::order_modification_confirmation_message},
        {"Order Modification Request Message", enum_type::order_modification_request_message},
        {"Participant Master Change Message", enum_type::participant_master_change_message},
        {"Security Master Change Message", enum_type::security_master_change_message},
        {"Security Open Price Message", enum_type::security_open_price_message},
        {"Security Status Change Message", enum_type::security_status_change_message},
        {"Sign Off Request In Message", enum_type::sign_off_request_in_message},
        {"Sign Off Request Out Message", enum_type::sign_off_request_out_message},
        {"Sign On Request In Message", enum_type::sign_on_request_in_message},
        {"Sign On Request Out Message", enum_type::sign_on_request_out_message},
        {"Spread Market By Price Delta Message", enum_type::spread_market_by_price_delta_message},
        {"Ticker And Market Index Message", enum_type::ticker_and_market_index_message},
        {"Trade Confirmation Message", enum_type::trade_confirmation_message_2222},
        {"Trade Confirmation Message", enum_type::trade_confirmation_message_2212},
        {"Trade Confirmation Message", enum_type::trade_confirmation_message_2282},
        {"Trade Confirmation Message", enum_type::trade_confirmation_message_2286},
        {"Trade Confirmation Message", enum_type::trade_confirmation_message_2287},
        {"Trade Confirmation Message", enum_type::trade_confirmation_message_2288},
        {"Turnover Exceeded Message", enum_type::turnover_exceeded_message_9010},
        {"Turnover Exceeded Message", enum_type::turnover_exceeded_message_9011}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::security_open_price_message: return "Security Open Price Message";
            case enum_type::security_master_change_message: return "Security Master Change Message";
            case enum_type::instrument_master_change_message: return "Instrument Master Change Message";
            case enum_type::participant_master_change_message: return "Participant Master Change Message";
            case enum_type::security_status_change_message: return "Security Status Change Message";
            case enum_type::market_by_order_and_market_by_price_message: return "Market By Order And Market By Price Message";
            case enum_type::only_market_by_price_message: return "Only Market By Price Message";
            case enum_type::enhanced_only_market_by_price_message: return "Enhanced Only Market By Price Message";
            case enum_type::ticker_and_market_index_message: return "Ticker And Market Index Message";
            case enum_type::enhanced_ticker_and_market_index_message: return "Enhanced Ticker And Market Index Message";
            case enum_type::market_watch_round_robin_message: return "Market Watch Round Robin Message";
            case enum_type::enhanced_market_watch_round_robin_message: return "Enhanced Market Watch Round Robin Message";
            case enum_type::indices_message: return "Indices Message";
            case enum_type::industry_index_update_message: return "Industry Index Update Message";
            case enum_type::spread_market_by_price_delta_message: return "Spread Market By Price Delta Message";
            case enum_type::enhanced_spread_market_by_price_delta_message: return "Enhanced Spread Market By Price Delta Message";
            case enum_type::asset_open_interest_message: return "Asset Open Interest Message";
            case enum_type::enhanced_asset_open_interest_message: return "Enhanced Asset Open Interest Message";
            case enum_type::limit_price_protection_range_message: return "Limit Price Protection Range Message";
            case enum_type::turnover_exceeded_message_9010: return "Turnover Exceeded Message";
            case enum_type::turnover_exceeded_message_9011: return "Turnover Exceeded Message";
            case enum_type::sign_on_request_in_message: return "Sign On Request In Message";
            case enum_type::sign_on_request_out_message: return "Sign On Request Out Message";
            case enum_type::sign_off_request_out_message: return "Sign Off Request Out Message";
            case enum_type::sign_off_request_in_message: return "Sign Off Request In Message";
            case enum_type::order_entry_request_message: return "Order Entry Request Message";
            case enum_type::order_modification_request_message: return "Order Modification Request Message";
            case enum_type::order_cancellation_request_message: return "Order Cancellation Request Message";
            case enum_type::order_confirmation_message: return "Order Confirmation Message";
            case enum_type::order_modification_confirmation_message: return "Order Modification Confirmation Message";
            case enum_type::trade_confirmation_message_2222: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2212: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2282: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2286: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2287: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2288: return "Trade Confirmation Message";
            case enum_type::heartbeat_message: return "Heartbeat Message";
            case enum_type::order_cancellation_confirmation_message: return "Order Cancellation Confirmation Message";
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

    static constexpr const char* name = "transaction_code";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<transaction_code::enum_type>;
    using storage_type = result_type;

    transaction_code()
     : value{ enum_type{} } {}

    transaction_code(enum_type v)
     : value{ static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(v))) } {}

    [[nodiscard]] result_type get() const {
        return result_type{static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(value)))};
    }

    void set(enum_type v) {
        value = static_cast<enum_type>(__builtin_bswap16(static_cast<std::underlying_type_t<enum_type>>(v)));
    }

    void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::order_cancellation_confirmation_message);
    }

  protected:
    enum_type value;
};
}
