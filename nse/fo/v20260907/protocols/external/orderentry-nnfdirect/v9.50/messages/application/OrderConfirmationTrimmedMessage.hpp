#pragma once

#include <cstddef>
#include "../../types/LogTime.hpp"
#include "../../types/UserId.hpp"
#include "../../types/ErrorCode.hpp"
#include "../../types/Timestamp1LongLong.hpp"
#include "../../types/Timestamp2Char.hpp"
#include "../../types/ModifiedCancelledBy.hpp"
#include "../../types/ReasonCode.hpp"
#include "../../types/TokenNo.hpp"
#include "../../structs/ContractDescTr.hpp"
#include "../../types/CloseoutFlag.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/OrderNumber.hpp"
#include "../../types/AccountNumber.hpp"
#include "../../types/BookType.hpp"
#include "../../types/BuySellIndicator.hpp"
#include "../../types/DisclosedVolume.hpp"
#include "../../types/DisclosedVolumeRemaining.hpp"
#include "../../types/TotalVolumeRemaining.hpp"
#include "../../types/Volume.hpp"
#include "../../types/VolumeFilledToday.hpp"
#include "../../types/Price.hpp"
#include "../../structs/GoodTillDate.hpp"
#include "../../types/EntryDateTime.hpp"
#include "../../types/LastModified.hpp"
#include "../../types/StOrderFlags.hpp"
#include "../../types/BranchId.hpp"
#include "../../types/TraderId.hpp"
#include "../../types/BrokerId.hpp"
#include "../../types/OpenClose.hpp"
#include "../../types/Settlor.hpp"
#include "../../types/ProClientIndicator.hpp"
#include "../../types/AdditionalOrderFlags.hpp"
#include "../../types/SecondReserved1.hpp"
#include "../../types/Filler4.hpp"
#include "../../types/NnfField.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/Pan.hpp"
#include "../../types/AlgoId.hpp"
#include "../../types/Reserved2.hpp"
#include "../../types/LastActivityReference.hpp"
#include "../../types/Reserved52.hpp"
#include "../../types/TransactionCode.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Order Confirmation Trimmed Message
struct order_confirmation_trimmed_message {

    struct fields_type {
        nnfdirect_orderentry::log_time log_time;
        nnfdirect_orderentry::user_id user_id;
        nnfdirect_orderentry::error_code error_code;
        nnfdirect_orderentry::timestamp_1_long_long timestamp_1_long_long;
        nnfdirect_orderentry::timestamp_2_char timestamp_2_char;
        nnfdirect_orderentry::modified_cancelled_by modified_cancelled_by;
        nnfdirect_orderentry::reason_code reason_code;
        nnfdirect_orderentry::token_no token_no;
        nnfdirect_orderentry::contract_desc_tr contract_desc_tr;
        nnfdirect_orderentry::closeout_flag closeout_flag;
        nnfdirect_orderentry::reserved_1 reserved_1;
        nnfdirect_orderentry::order_number order_number;
        nnfdirect_orderentry::account_number account_number;
        nnfdirect_orderentry::book_type book_type;
        nnfdirect_orderentry::buy_sell_indicator buy_sell_indicator;
        nnfdirect_orderentry::disclosed_volume disclosed_volume;
        nnfdirect_orderentry::disclosed_volume_remaining disclosed_volume_remaining;
        nnfdirect_orderentry::total_volume_remaining total_volume_remaining;
        nnfdirect_orderentry::volume volume;
        nnfdirect_orderentry::volume_filled_today volume_filled_today;
        nnfdirect_orderentry::price price;
        nnfdirect_orderentry::good_till_date good_till_date;
        nnfdirect_orderentry::entry_date_time entry_date_time;
        nnfdirect_orderentry::last_modified last_modified;
        nnfdirect_orderentry::st_order_flags st_order_flags;
        nnfdirect_orderentry::branch_id branch_id;
        nnfdirect_orderentry::trader_id trader_id;
        nnfdirect_orderentry::broker_id broker_id;
        nnfdirect_orderentry::open_close open_close;
        nnfdirect_orderentry::settlor settlor;
        nnfdirect_orderentry::pro_client_indicator pro_client_indicator;
        nnfdirect_orderentry::additional_order_flags additional_order_flags;
        nnfdirect_orderentry::second_reserved_1 second_reserved_1;
        nnfdirect_orderentry::filler_4 filler_4;
        nnfdirect_orderentry::nnf_field nnf_field;
        nnfdirect_orderentry::timestamp timestamp;
        nnfdirect_orderentry::pan pan;
        nnfdirect_orderentry::algo_id algo_id;
        nnfdirect_orderentry::reserved_2 reserved_2;
        nnfdirect_orderentry::last_activity_reference last_activity_reference;
        nnfdirect_orderentry::reserved_52 reserved_52;
    };

    nnfdirect_orderentry::transaction_code transaction_code = nnfdirect_orderentry::transaction_code::enum_type::order_confirmation_trimmed_message_20073;

    fields_type fields;

    // parse method
    static order_confirmation_trimmed_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_confirmation_trimmed_message*>(buffer);
    }

    // parse method const
    static const order_confirmation_trimmed_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_confirmation_trimmed_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, log_time) == 0, "unexpected offset of order_confirmation_trimmed_message::fields_type::log_time");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, user_id) == 4, "unexpected offset of order_confirmation_trimmed_message::fields_type::user_id");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, error_code) == 8, "unexpected offset of order_confirmation_trimmed_message::fields_type::error_code");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, timestamp_1_long_long) == 10, "unexpected offset of order_confirmation_trimmed_message::fields_type::timestamp_1_long_long");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, timestamp_2_char) == 18, "unexpected offset of order_confirmation_trimmed_message::fields_type::timestamp_2_char");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, modified_cancelled_by) == 19, "unexpected offset of order_confirmation_trimmed_message::fields_type::modified_cancelled_by");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, reason_code) == 20, "unexpected offset of order_confirmation_trimmed_message::fields_type::reason_code");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, token_no) == 22, "unexpected offset of order_confirmation_trimmed_message::fields_type::token_no");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, contract_desc_tr) == 26, "unexpected offset of order_confirmation_trimmed_message::fields_type::contract_desc_tr");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, closeout_flag) == 52, "unexpected offset of order_confirmation_trimmed_message::fields_type::closeout_flag");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, reserved_1) == 53, "unexpected offset of order_confirmation_trimmed_message::fields_type::reserved_1");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, order_number) == 54, "unexpected offset of order_confirmation_trimmed_message::fields_type::order_number");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, account_number) == 62, "unexpected offset of order_confirmation_trimmed_message::fields_type::account_number");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, book_type) == 72, "unexpected offset of order_confirmation_trimmed_message::fields_type::book_type");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, buy_sell_indicator) == 74, "unexpected offset of order_confirmation_trimmed_message::fields_type::buy_sell_indicator");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, disclosed_volume) == 76, "unexpected offset of order_confirmation_trimmed_message::fields_type::disclosed_volume");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, disclosed_volume_remaining) == 80, "unexpected offset of order_confirmation_trimmed_message::fields_type::disclosed_volume_remaining");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, total_volume_remaining) == 84, "unexpected offset of order_confirmation_trimmed_message::fields_type::total_volume_remaining");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, volume) == 88, "unexpected offset of order_confirmation_trimmed_message::fields_type::volume");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, volume_filled_today) == 92, "unexpected offset of order_confirmation_trimmed_message::fields_type::volume_filled_today");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, price) == 96, "unexpected offset of order_confirmation_trimmed_message::fields_type::price");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, good_till_date) == 100, "unexpected offset of order_confirmation_trimmed_message::fields_type::good_till_date");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, entry_date_time) == 104, "unexpected offset of order_confirmation_trimmed_message::fields_type::entry_date_time");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, last_modified) == 108, "unexpected offset of order_confirmation_trimmed_message::fields_type::last_modified");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, st_order_flags) == 112, "unexpected offset of order_confirmation_trimmed_message::fields_type::st_order_flags");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, branch_id) == 114, "unexpected offset of order_confirmation_trimmed_message::fields_type::branch_id");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, trader_id) == 116, "unexpected offset of order_confirmation_trimmed_message::fields_type::trader_id");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, broker_id) == 120, "unexpected offset of order_confirmation_trimmed_message::fields_type::broker_id");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, open_close) == 125, "unexpected offset of order_confirmation_trimmed_message::fields_type::open_close");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, settlor) == 126, "unexpected offset of order_confirmation_trimmed_message::fields_type::settlor");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, pro_client_indicator) == 138, "unexpected offset of order_confirmation_trimmed_message::fields_type::pro_client_indicator");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, additional_order_flags) == 140, "unexpected offset of order_confirmation_trimmed_message::fields_type::additional_order_flags");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, second_reserved_1) == 141, "unexpected offset of order_confirmation_trimmed_message::fields_type::second_reserved_1");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, filler_4) == 142, "unexpected offset of order_confirmation_trimmed_message::fields_type::filler_4");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, nnf_field) == 146, "unexpected offset of order_confirmation_trimmed_message::fields_type::nnf_field");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, timestamp) == 154, "unexpected offset of order_confirmation_trimmed_message::fields_type::timestamp");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, pan) == 162, "unexpected offset of order_confirmation_trimmed_message::fields_type::pan");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, algo_id) == 172, "unexpected offset of order_confirmation_trimmed_message::fields_type::algo_id");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, reserved_2) == 176, "unexpected offset of order_confirmation_trimmed_message::fields_type::reserved_2");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, last_activity_reference) == 178, "unexpected offset of order_confirmation_trimmed_message::fields_type::last_activity_reference");
static_assert(offsetof(order_confirmation_trimmed_message::fields_type, reserved_52) == 186, "unexpected offset of order_confirmation_trimmed_message::fields_type::reserved_52");
static_assert(sizeof(order_confirmation_trimmed_message::fields_type) == 238, "unexpected sizeof order_confirmation_trimmed_message::fields_type");
static_assert(sizeof(order_confirmation_trimmed_message) == sizeof(nnfdirect_orderentry::transaction_code) + 238, "unexpected sizeof order_confirmation_trimmed_message");

#pragma pack(pop)
}
