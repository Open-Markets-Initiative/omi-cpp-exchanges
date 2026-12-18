#pragma once

#include <cstddef>
#include "../../types/UserId.hpp"
#include "../../types/ModifiedCancelledBy.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/TokenNo.hpp"
#include "../../structs/ContractDescTr.hpp"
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
#include "../../types/Pan.hpp"
#include "../../types/AlgoId.hpp"
#include "../../types/Reserved2.hpp"
#include "../../types/LastActivityReference.hpp"
#include "../../types/Reserved24.hpp"
#include "../../types/TransactionCode.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Order Modify Cancel Trimmed Message
struct order_modify_cancel_trimmed_message {

    struct fields_type {
        nnfdirect_orderentry::user_id user_id;
        nnfdirect_orderentry::modified_cancelled_by modified_cancelled_by;
        nnfdirect_orderentry::reserved_1 reserved_1;
        nnfdirect_orderentry::token_no token_no;
        nnfdirect_orderentry::contract_desc_tr contract_desc_tr;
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
        nnfdirect_orderentry::pan pan;
        nnfdirect_orderentry::algo_id algo_id;
        nnfdirect_orderentry::reserved_2 reserved_2;
        nnfdirect_orderentry::last_activity_reference last_activity_reference;
        nnfdirect_orderentry::reserved_24 reserved_24;
    };

    nnfdirect_orderentry::transaction_code transaction_code = nnfdirect_orderentry::transaction_code::enum_type::order_modify_cancel_trimmed_message_20040;

    fields_type fields;

    // parse method
    static order_modify_cancel_trimmed_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_modify_cancel_trimmed_message*>(buffer);
    }

    // parse method const
    static const order_modify_cancel_trimmed_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_modify_cancel_trimmed_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, user_id) == 0, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::user_id");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, modified_cancelled_by) == 4, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::modified_cancelled_by");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, reserved_1) == 5, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::reserved_1");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, token_no) == 6, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::token_no");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, contract_desc_tr) == 10, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::contract_desc_tr");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, order_number) == 36, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::order_number");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, account_number) == 44, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::account_number");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, book_type) == 54, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::book_type");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, buy_sell_indicator) == 56, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::buy_sell_indicator");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, disclosed_volume) == 58, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::disclosed_volume");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, disclosed_volume_remaining) == 62, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::disclosed_volume_remaining");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, total_volume_remaining) == 66, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::total_volume_remaining");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, volume) == 70, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::volume");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, volume_filled_today) == 74, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::volume_filled_today");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, price) == 78, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::price");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, good_till_date) == 82, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::good_till_date");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, entry_date_time) == 86, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::entry_date_time");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, last_modified) == 90, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::last_modified");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, st_order_flags) == 94, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::st_order_flags");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, branch_id) == 96, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::branch_id");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, trader_id) == 98, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::trader_id");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, broker_id) == 102, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::broker_id");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, open_close) == 107, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::open_close");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, settlor) == 108, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::settlor");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, pro_client_indicator) == 120, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::pro_client_indicator");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, additional_order_flags) == 122, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::additional_order_flags");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, second_reserved_1) == 123, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::second_reserved_1");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, filler_4) == 124, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::filler_4");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, nnf_field) == 128, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::nnf_field");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, pan) == 136, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::pan");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, algo_id) == 146, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::algo_id");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, reserved_2) == 150, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::reserved_2");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, last_activity_reference) == 152, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::last_activity_reference");
static_assert(offsetof(order_modify_cancel_trimmed_message::fields_type, reserved_24) == 160, "unexpected offset of order_modify_cancel_trimmed_message::fields_type::reserved_24");
static_assert(sizeof(order_modify_cancel_trimmed_message::fields_type) == 184, "unexpected sizeof order_modify_cancel_trimmed_message::fields_type");
static_assert(sizeof(order_modify_cancel_trimmed_message) == sizeof(nnfdirect_orderentry::transaction_code) + 184, "unexpected sizeof order_modify_cancel_trimmed_message");

#pragma pack(pop)
}
