#pragma once

#include <cstddef>
#include "../../types/LogTime.hpp"
#include "../../types/TraderId.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/Timestamp1Double.hpp"
#include "../../types/Timestamp2Double.hpp"
#include "../../types/ResponseOrderNumber.hpp"
#include "../../types/BrokerId.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/AccountNumber.hpp"
#include "../../types/BuySellIndicator.hpp"
#include "../../types/OriginalVolume.hpp"
#include "../../types/DisclosedVolume.hpp"
#include "../../types/RemainingVolume.hpp"
#include "../../types/DisclosedVolumeRemaining.hpp"
#include "../../types/Price.hpp"
#include "../../types/StOrderFlags.hpp"
#include "../../structs/GoodTillDate.hpp"
#include "../../types/FillNumber.hpp"
#include "../../types/FillQuantity.hpp"
#include "../../types/FillPrice.hpp"
#include "../../types/VolumeFilledToday.hpp"
#include "../../types/ActivityType.hpp"
#include "../../types/ActivityTime.hpp"
#include "../../types/Token.hpp"
#include "../../structs/ContractDescTr.hpp"
#include "../../types/OpenClose.hpp"
#include "../../types/TradeBookType.hpp"
#include "../../types/Participant.hpp"
#include "../../types/AdditionalOrderFlags.hpp"
#include "../../types/Pan.hpp"
#include "../../types/SecondReserved1.hpp"
#include "../../types/AlgoId.hpp"
#include "../../types/Reserved2.hpp"
#include "../../types/LastActivityReference.hpp"
#include "../../types/Reserved52.hpp"
#include "../../types/TransactionCode.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Trade Confirmation Trimmed Message
struct trade_confirmation_trimmed_message {

    struct fields_type {
        nnfdirect_orderentry::log_time log_time;
        nnfdirect_orderentry::trader_id trader_id;
        nnfdirect_orderentry::timestamp timestamp;
        nnfdirect_orderentry::timestamp_1_double timestamp_1_double;
        nnfdirect_orderentry::timestamp_2_double timestamp_2_double;
        nnfdirect_orderentry::response_order_number response_order_number;
        nnfdirect_orderentry::broker_id broker_id;
        nnfdirect_orderentry::reserved_1 reserved_1;
        nnfdirect_orderentry::account_number account_number;
        nnfdirect_orderentry::buy_sell_indicator buy_sell_indicator;
        nnfdirect_orderentry::original_volume original_volume;
        nnfdirect_orderentry::disclosed_volume disclosed_volume;
        nnfdirect_orderentry::remaining_volume remaining_volume;
        nnfdirect_orderentry::disclosed_volume_remaining disclosed_volume_remaining;
        nnfdirect_orderentry::price price;
        nnfdirect_orderentry::st_order_flags st_order_flags;
        nnfdirect_orderentry::good_till_date good_till_date;
        nnfdirect_orderentry::fill_number fill_number;
        nnfdirect_orderentry::fill_quantity fill_quantity;
        nnfdirect_orderentry::fill_price fill_price;
        nnfdirect_orderentry::volume_filled_today volume_filled_today;
        nnfdirect_orderentry::activity_type activity_type;
        nnfdirect_orderentry::activity_time activity_time;
        nnfdirect_orderentry::token token;
        nnfdirect_orderentry::contract_desc_tr contract_desc_tr;
        nnfdirect_orderentry::open_close open_close;
        nnfdirect_orderentry::trade_book_type trade_book_type;
        nnfdirect_orderentry::participant participant;
        nnfdirect_orderentry::additional_order_flags additional_order_flags;
        nnfdirect_orderentry::pan pan;
        nnfdirect_orderentry::second_reserved_1 second_reserved_1;
        nnfdirect_orderentry::algo_id algo_id;
        nnfdirect_orderentry::reserved_2 reserved_2;
        nnfdirect_orderentry::last_activity_reference last_activity_reference;
        nnfdirect_orderentry::reserved_52 reserved_52;
    };

    nnfdirect_orderentry::transaction_code transaction_code = nnfdirect_orderentry::transaction_code::enum_type::trade_confirmation_trimmed_message;

    fields_type fields;

    // parse method
    static trade_confirmation_trimmed_message* parse(std::byte* buffer) {
        return reinterpret_cast<trade_confirmation_trimmed_message*>(buffer);
    }

    // parse method const
    static const trade_confirmation_trimmed_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trade_confirmation_trimmed_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, log_time) == 0, "unexpected offset of trade_confirmation_trimmed_message::fields_type::log_time");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, trader_id) == 4, "unexpected offset of trade_confirmation_trimmed_message::fields_type::trader_id");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, timestamp) == 8, "unexpected offset of trade_confirmation_trimmed_message::fields_type::timestamp");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, timestamp_1_double) == 16, "unexpected offset of trade_confirmation_trimmed_message::fields_type::timestamp_1_double");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, timestamp_2_double) == 24, "unexpected offset of trade_confirmation_trimmed_message::fields_type::timestamp_2_double");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, response_order_number) == 32, "unexpected offset of trade_confirmation_trimmed_message::fields_type::response_order_number");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, broker_id) == 40, "unexpected offset of trade_confirmation_trimmed_message::fields_type::broker_id");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, reserved_1) == 45, "unexpected offset of trade_confirmation_trimmed_message::fields_type::reserved_1");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, account_number) == 46, "unexpected offset of trade_confirmation_trimmed_message::fields_type::account_number");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, buy_sell_indicator) == 56, "unexpected offset of trade_confirmation_trimmed_message::fields_type::buy_sell_indicator");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, original_volume) == 58, "unexpected offset of trade_confirmation_trimmed_message::fields_type::original_volume");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, disclosed_volume) == 62, "unexpected offset of trade_confirmation_trimmed_message::fields_type::disclosed_volume");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, remaining_volume) == 66, "unexpected offset of trade_confirmation_trimmed_message::fields_type::remaining_volume");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, disclosed_volume_remaining) == 70, "unexpected offset of trade_confirmation_trimmed_message::fields_type::disclosed_volume_remaining");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, price) == 74, "unexpected offset of trade_confirmation_trimmed_message::fields_type::price");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, st_order_flags) == 78, "unexpected offset of trade_confirmation_trimmed_message::fields_type::st_order_flags");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, good_till_date) == 80, "unexpected offset of trade_confirmation_trimmed_message::fields_type::good_till_date");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, fill_number) == 84, "unexpected offset of trade_confirmation_trimmed_message::fields_type::fill_number");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, fill_quantity) == 88, "unexpected offset of trade_confirmation_trimmed_message::fields_type::fill_quantity");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, fill_price) == 92, "unexpected offset of trade_confirmation_trimmed_message::fields_type::fill_price");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, volume_filled_today) == 96, "unexpected offset of trade_confirmation_trimmed_message::fields_type::volume_filled_today");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, activity_type) == 100, "unexpected offset of trade_confirmation_trimmed_message::fields_type::activity_type");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, activity_time) == 102, "unexpected offset of trade_confirmation_trimmed_message::fields_type::activity_time");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, token) == 106, "unexpected offset of trade_confirmation_trimmed_message::fields_type::token");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, contract_desc_tr) == 110, "unexpected offset of trade_confirmation_trimmed_message::fields_type::contract_desc_tr");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, open_close) == 136, "unexpected offset of trade_confirmation_trimmed_message::fields_type::open_close");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, trade_book_type) == 137, "unexpected offset of trade_confirmation_trimmed_message::fields_type::trade_book_type");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, participant) == 138, "unexpected offset of trade_confirmation_trimmed_message::fields_type::participant");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, additional_order_flags) == 150, "unexpected offset of trade_confirmation_trimmed_message::fields_type::additional_order_flags");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, pan) == 151, "unexpected offset of trade_confirmation_trimmed_message::fields_type::pan");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, second_reserved_1) == 161, "unexpected offset of trade_confirmation_trimmed_message::fields_type::second_reserved_1");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, algo_id) == 162, "unexpected offset of trade_confirmation_trimmed_message::fields_type::algo_id");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, reserved_2) == 166, "unexpected offset of trade_confirmation_trimmed_message::fields_type::reserved_2");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, last_activity_reference) == 168, "unexpected offset of trade_confirmation_trimmed_message::fields_type::last_activity_reference");
static_assert(offsetof(trade_confirmation_trimmed_message::fields_type, reserved_52) == 176, "unexpected offset of trade_confirmation_trimmed_message::fields_type::reserved_52");
static_assert(sizeof(trade_confirmation_trimmed_message::fields_type) == 228, "unexpected sizeof trade_confirmation_trimmed_message::fields_type");
static_assert(sizeof(trade_confirmation_trimmed_message) == sizeof(nnfdirect_orderentry::transaction_code) + 228, "unexpected sizeof trade_confirmation_trimmed_message");

#pragma pack(pop)
}
