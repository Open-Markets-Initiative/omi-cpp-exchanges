#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <type_traits>
#include "../cache/Required.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

// transaction_code
struct transaction_code {

    enum class enum_type : std::int16_t {
        broadcast_journal_vct_message = 6532,
        security_open_price_message = 6013,
        security_master_change_message = 7340,
        security_status_change_message = 7210,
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
        market_status_message = 6522,
        circuit_check_message = 6541,
        spread_combination_master_change_message_7309 = 7309,
        spread_combination_master_change_message_7341 = 7341,
        system_information_broadcast_message = 7206,
        sign_on_request_in_message_2300 = 2300,
        sign_on_request_in_message_5584 = 5584,
        sign_on_request_out_message_2301 = 2301,
        sign_on_request_out_message_5585 = 5585,
        sign_off_request_out_message = 2321,
        sign_off_request_in_message = 2320,
        order_entry_request_message = 2000,
        order_modification_request_message = 2040,
        order_cancellation_request_message = 2070,
        order_confirmation_message = 2073,
        order_modification_confirmation_message = 2074,
        order_response_message_2012 = 2012,
        order_response_message_2042 = 2042,
        order_response_message_2072 = 2072,
        order_response_message_2170 = 2170,
        order_response_message_2231 = 2231,
        order_response_message_9002 = 9002,
        spread_order_response_message_2124 = 2124,
        spread_order_response_message_2125 = 2125,
        spread_order_response_message_2126 = 2126,
        spread_order_response_message_2127 = 2127,
        spread_order_response_message_2130 = 2130,
        spread_order_response_message_2131 = 2131,
        spread_order_response_message_2132 = 2132,
        spread_order_response_message_2133 = 2133,
        spread_order_response_message_2136 = 2136,
        spread_order_response_message_2154 = 2154,
        spread_order_response_message_2155 = 2155,
        spread_order_response_message_2156 = 2156,
        spread_order_response_message_9004 = 9004,
        trade_confirmation_message_2222 = 2222,
        trade_confirmation_message_2212 = 2212,
        trade_confirmation_message_2282 = 2282,
        trade_confirmation_message_2286 = 2286,
        trade_confirmation_message_2287 = 2287,
        trade_confirmation_message_2288 = 2288,
        heartbeat_message = 23506,
        order_cancellation_confirmation_message = 2075,
        exchange_portfolio_request_message = 1775,
        exchange_portfolio_response_message = 1776,
        error_response_message = 2302,
        branch_order_value_limit_update_response_message = 5717,
        reset_user_password_response_message = 5741,
        invalid_message_length_response_message = 2322
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 69> from_string_map = {{
        {"Asset Open Interest Message", enum_type::asset_open_interest_message},
        {"Branch Order Value Limit Update Response Message", enum_type::branch_order_value_limit_update_response_message},
        {"Broadcast Journal Vct Message", enum_type::broadcast_journal_vct_message},
        {"Circuit Check Message", enum_type::circuit_check_message},
        {"Enhanced Asset Open Interest Message", enum_type::enhanced_asset_open_interest_message},
        {"Enhanced Market Watch Round Robin Message", enum_type::enhanced_market_watch_round_robin_message},
        {"Enhanced Only Market By Price Message", enum_type::enhanced_only_market_by_price_message},
        {"Enhanced Spread Market By Price Delta Message", enum_type::enhanced_spread_market_by_price_delta_message},
        {"Enhanced Ticker And Market Index Message", enum_type::enhanced_ticker_and_market_index_message},
        {"Error Response Message", enum_type::error_response_message},
        {"Exchange Portfolio Request Message", enum_type::exchange_portfolio_request_message},
        {"Exchange Portfolio Response Message", enum_type::exchange_portfolio_response_message},
        {"Heartbeat Message", enum_type::heartbeat_message},
        {"Indices Message", enum_type::indices_message},
        {"Industry Index Update Message", enum_type::industry_index_update_message},
        {"Invalid Message Length Response Message", enum_type::invalid_message_length_response_message},
        {"Limit Price Protection Range Message", enum_type::limit_price_protection_range_message},
        {"Market By Order And Market By Price Message", enum_type::market_by_order_and_market_by_price_message},
        {"Market Status Message", enum_type::market_status_message},
        {"Market Watch Round Robin Message", enum_type::market_watch_round_robin_message},
        {"Only Market By Price Message", enum_type::only_market_by_price_message},
        {"Order Cancellation Confirmation Message", enum_type::order_cancellation_confirmation_message},
        {"Order Cancellation Request Message", enum_type::order_cancellation_request_message},
        {"Order Confirmation Message", enum_type::order_confirmation_message},
        {"Order Entry Request Message", enum_type::order_entry_request_message},
        {"Order Modification Confirmation Message", enum_type::order_modification_confirmation_message},
        {"Order Modification Request Message", enum_type::order_modification_request_message},
        {"Order Response Message", enum_type::order_response_message_2012},
        {"Order Response Message", enum_type::order_response_message_2042},
        {"Order Response Message", enum_type::order_response_message_2072},
        {"Order Response Message", enum_type::order_response_message_2170},
        {"Order Response Message", enum_type::order_response_message_2231},
        {"Order Response Message", enum_type::order_response_message_9002},
        {"Reset User Password Response Message", enum_type::reset_user_password_response_message},
        {"Security Master Change Message", enum_type::security_master_change_message},
        {"Security Open Price Message", enum_type::security_open_price_message},
        {"Security Status Change Message", enum_type::security_status_change_message},
        {"Sign Off Request In Message", enum_type::sign_off_request_in_message},
        {"Sign Off Request Out Message", enum_type::sign_off_request_out_message},
        {"Sign On Request In Message", enum_type::sign_on_request_in_message_2300},
        {"Sign On Request In Message", enum_type::sign_on_request_in_message_5584},
        {"Sign On Request Out Message", enum_type::sign_on_request_out_message_2301},
        {"Sign On Request Out Message", enum_type::sign_on_request_out_message_5585},
        {"Spread Combination Master Change Message", enum_type::spread_combination_master_change_message_7309},
        {"Spread Combination Master Change Message", enum_type::spread_combination_master_change_message_7341},
        {"Spread Market By Price Delta Message", enum_type::spread_market_by_price_delta_message},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2124},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2125},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2126},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2127},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2130},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2131},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2132},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2133},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2136},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2154},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2155},
        {"Spread Order Response Message", enum_type::spread_order_response_message_2156},
        {"Spread Order Response Message", enum_type::spread_order_response_message_9004},
        {"System Information Broadcast Message", enum_type::system_information_broadcast_message},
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
            case enum_type::broadcast_journal_vct_message: return "Broadcast Journal Vct Message";
            case enum_type::security_open_price_message: return "Security Open Price Message";
            case enum_type::security_master_change_message: return "Security Master Change Message";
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
            case enum_type::market_status_message: return "Market Status Message";
            case enum_type::circuit_check_message: return "Circuit Check Message";
            case enum_type::spread_combination_master_change_message_7309: return "Spread Combination Master Change Message";
            case enum_type::spread_combination_master_change_message_7341: return "Spread Combination Master Change Message";
            case enum_type::system_information_broadcast_message: return "System Information Broadcast Message";
            case enum_type::sign_on_request_in_message_2300: return "Sign On Request In Message";
            case enum_type::sign_on_request_in_message_5584: return "Sign On Request In Message";
            case enum_type::sign_on_request_out_message_2301: return "Sign On Request Out Message";
            case enum_type::sign_on_request_out_message_5585: return "Sign On Request Out Message";
            case enum_type::sign_off_request_out_message: return "Sign Off Request Out Message";
            case enum_type::sign_off_request_in_message: return "Sign Off Request In Message";
            case enum_type::order_entry_request_message: return "Order Entry Request Message";
            case enum_type::order_modification_request_message: return "Order Modification Request Message";
            case enum_type::order_cancellation_request_message: return "Order Cancellation Request Message";
            case enum_type::order_confirmation_message: return "Order Confirmation Message";
            case enum_type::order_modification_confirmation_message: return "Order Modification Confirmation Message";
            case enum_type::order_response_message_2012: return "Order Response Message";
            case enum_type::order_response_message_2042: return "Order Response Message";
            case enum_type::order_response_message_2072: return "Order Response Message";
            case enum_type::order_response_message_2170: return "Order Response Message";
            case enum_type::order_response_message_2231: return "Order Response Message";
            case enum_type::order_response_message_9002: return "Order Response Message";
            case enum_type::spread_order_response_message_2124: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2125: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2126: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2127: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2130: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2131: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2132: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2133: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2136: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2154: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2155: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_2156: return "Spread Order Response Message";
            case enum_type::spread_order_response_message_9004: return "Spread Order Response Message";
            case enum_type::trade_confirmation_message_2222: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2212: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2282: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2286: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2287: return "Trade Confirmation Message";
            case enum_type::trade_confirmation_message_2288: return "Trade Confirmation Message";
            case enum_type::heartbeat_message: return "Heartbeat Message";
            case enum_type::order_cancellation_confirmation_message: return "Order Cancellation Confirmation Message";
            case enum_type::exchange_portfolio_request_message: return "Exchange Portfolio Request Message";
            case enum_type::exchange_portfolio_response_message: return "Exchange Portfolio Response Message";
            case enum_type::error_response_message: return "Error Response Message";
            case enum_type::branch_order_value_limit_update_response_message: return "Branch Order Value Limit Update Response Message";
            case enum_type::reset_user_password_response_message: return "Reset User Password Response Message";
            case enum_type::invalid_message_length_response_message: return "Invalid Message Length Response Message";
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
            set(enum_type::invalid_message_length_response_message);
    }

  protected:
    enum_type value;
};
}
