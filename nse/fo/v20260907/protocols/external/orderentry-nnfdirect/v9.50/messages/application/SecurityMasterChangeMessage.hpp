#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/InnerHeader.hpp"
#include "../../types/Token.hpp"
#include "../../structs/SecInfo.hpp"
#include "../../types/PermittedToTrade.hpp"
#include "../../types/IssuedCapital.hpp"
#include "../../types/WarningQuantity.hpp"
#include "../../types/FreezeQuantity.hpp"
#include "../../types/CreditRating.hpp"
#include "../../structs/StSecEligibilityPerMkt.hpp"
#include "../../types/IssueRate.hpp"
#include "../../types/IssueStartDate.hpp"
#include "../../types/InterestPaymentDate.hpp"
#include "../../types/IssueMaturityDate.hpp"
#include "../../types/MarginPercentage.hpp"
#include "../../types/MinimumLotQuantity.hpp"
#include "../../types/BoardLotQuantity.hpp"
#include "../../types/TickSize.hpp"
#include "../../types/SecurityName.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/ListingDate.hpp"
#include "../../types/ExpulsionDate.hpp"
#include "../../types/ReAdmissionDate.hpp"
#include "../../types/RecordDate.hpp"
#include "../../types/LowPriceRange.hpp"
#include "../../types/HighPriceRange.hpp"
#include "../../types/ExpiryDate.hpp"
#include "../../types/NoDeliveryStartDate.hpp"
#include "../../types/NoDeliveryEndDate.hpp"
#include "../../types/StEligibilityIndicators.hpp"
#include "../../types/BookClosureStartDate.hpp"
#include "../../types/BookClosureEndDate.hpp"
#include "../../types/ExerciseStartDate.hpp"
#include "../../types/ExerciseEndDate.hpp"
#include "../../types/OldToken.hpp"
#include "../../types/AssetInstrument.hpp"
#include "../../types/AssetName.hpp"
#include "../../types/AssetToken.hpp"
#include "../../types/IntrinsicValue.hpp"
#include "../../types/ExtrinsicValue.hpp"
#include "../../types/StPurpose.hpp"
#include "../../types/LocalUpdateDateTime.hpp"
#include "../../types/DeleteFlag.hpp"
#include "../../types/Remark.hpp"
#include "../../types/BasePrice.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Security Master Change Message
struct security_master_change_message {

    struct fields_type {
        nnfdirect_orderentry::token token;
        nnfdirect_orderentry::sec_info sec_info;
        nnfdirect_orderentry::permitted_to_trade permitted_to_trade;
        nnfdirect_orderentry::issued_capital issued_capital;
        nnfdirect_orderentry::warning_quantity warning_quantity;
        nnfdirect_orderentry::freeze_quantity freeze_quantity;
        nnfdirect_orderentry::credit_rating credit_rating;
        nnfdirect_orderentry::st_sec_eligibility_per_mkt st_sec_eligibility_per_mkt[4];
        nnfdirect_orderentry::issue_rate issue_rate;
        nnfdirect_orderentry::issue_start_date issue_start_date;
        nnfdirect_orderentry::interest_payment_date interest_payment_date;
        nnfdirect_orderentry::issue_maturity_date issue_maturity_date;
        nnfdirect_orderentry::margin_percentage margin_percentage;
        nnfdirect_orderentry::minimum_lot_quantity minimum_lot_quantity;
        nnfdirect_orderentry::board_lot_quantity board_lot_quantity;
        nnfdirect_orderentry::tick_size tick_size;
        nnfdirect_orderentry::security_name security_name;
        nnfdirect_orderentry::reserved_1 reserved_1;
        nnfdirect_orderentry::listing_date listing_date;
        nnfdirect_orderentry::expulsion_date expulsion_date;
        nnfdirect_orderentry::re_admission_date re_admission_date;
        nnfdirect_orderentry::record_date record_date;
        nnfdirect_orderentry::low_price_range low_price_range;
        nnfdirect_orderentry::high_price_range high_price_range;
        nnfdirect_orderentry::expiry_date expiry_date;
        nnfdirect_orderentry::no_delivery_start_date no_delivery_start_date;
        nnfdirect_orderentry::no_delivery_end_date no_delivery_end_date;
        nnfdirect_orderentry::st_eligibility_indicators st_eligibility_indicators;
        nnfdirect_orderentry::book_closure_start_date book_closure_start_date;
        nnfdirect_orderentry::book_closure_end_date book_closure_end_date;
        nnfdirect_orderentry::exercise_start_date exercise_start_date;
        nnfdirect_orderentry::exercise_end_date exercise_end_date;
        nnfdirect_orderentry::old_token old_token;
        nnfdirect_orderentry::asset_instrument asset_instrument;
        nnfdirect_orderentry::asset_name asset_name;
        nnfdirect_orderentry::asset_token asset_token;
        nnfdirect_orderentry::intrinsic_value intrinsic_value;
        nnfdirect_orderentry::extrinsic_value extrinsic_value;
        nnfdirect_orderentry::st_purpose st_purpose;
        nnfdirect_orderentry::local_update_date_time local_update_date_time;
        nnfdirect_orderentry::delete_flag delete_flag;
        nnfdirect_orderentry::remark remark;
        nnfdirect_orderentry::base_price base_price;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::update_local_database_data_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::inner_header))};
    nnfdirect_orderentry::inner_header inner_header;

    fields_type fields;

    // parse method
    static security_master_change_message* parse(std::byte* buffer) {
        return reinterpret_cast<security_master_change_message*>(buffer);
    }

    // parse method const
    static const security_master_change_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const security_master_change_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(security_master_change_message::fields_type, token) == 0, "unexpected offset of security_master_change_message::fields_type::token");
static_assert(offsetof(security_master_change_message::fields_type, sec_info) == 4, "unexpected offset of security_master_change_message::fields_type::sec_info");
static_assert(offsetof(security_master_change_message::fields_type, permitted_to_trade) == 34, "unexpected offset of security_master_change_message::fields_type::permitted_to_trade");
static_assert(offsetof(security_master_change_message::fields_type, issued_capital) == 36, "unexpected offset of security_master_change_message::fields_type::issued_capital");
static_assert(offsetof(security_master_change_message::fields_type, warning_quantity) == 44, "unexpected offset of security_master_change_message::fields_type::warning_quantity");
static_assert(offsetof(security_master_change_message::fields_type, freeze_quantity) == 48, "unexpected offset of security_master_change_message::fields_type::freeze_quantity");
static_assert(offsetof(security_master_change_message::fields_type, credit_rating) == 52, "unexpected offset of security_master_change_message::fields_type::credit_rating");
static_assert(offsetof(security_master_change_message::fields_type, st_sec_eligibility_per_mkt) == 64, "unexpected offset of security_master_change_message::fields_type::st_sec_eligibility_per_mkt");
static_assert(offsetof(security_master_change_message::fields_type, issue_rate) == 80, "unexpected offset of security_master_change_message::fields_type::issue_rate");
static_assert(offsetof(security_master_change_message::fields_type, issue_start_date) == 82, "unexpected offset of security_master_change_message::fields_type::issue_start_date");
static_assert(offsetof(security_master_change_message::fields_type, interest_payment_date) == 86, "unexpected offset of security_master_change_message::fields_type::interest_payment_date");
static_assert(offsetof(security_master_change_message::fields_type, issue_maturity_date) == 90, "unexpected offset of security_master_change_message::fields_type::issue_maturity_date");
static_assert(offsetof(security_master_change_message::fields_type, margin_percentage) == 94, "unexpected offset of security_master_change_message::fields_type::margin_percentage");
static_assert(offsetof(security_master_change_message::fields_type, minimum_lot_quantity) == 98, "unexpected offset of security_master_change_message::fields_type::minimum_lot_quantity");
static_assert(offsetof(security_master_change_message::fields_type, board_lot_quantity) == 102, "unexpected offset of security_master_change_message::fields_type::board_lot_quantity");
static_assert(offsetof(security_master_change_message::fields_type, tick_size) == 106, "unexpected offset of security_master_change_message::fields_type::tick_size");
static_assert(offsetof(security_master_change_message::fields_type, security_name) == 110, "unexpected offset of security_master_change_message::fields_type::security_name");
static_assert(offsetof(security_master_change_message::fields_type, reserved_1) == 135, "unexpected offset of security_master_change_message::fields_type::reserved_1");
static_assert(offsetof(security_master_change_message::fields_type, listing_date) == 136, "unexpected offset of security_master_change_message::fields_type::listing_date");
static_assert(offsetof(security_master_change_message::fields_type, expulsion_date) == 140, "unexpected offset of security_master_change_message::fields_type::expulsion_date");
static_assert(offsetof(security_master_change_message::fields_type, re_admission_date) == 144, "unexpected offset of security_master_change_message::fields_type::re_admission_date");
static_assert(offsetof(security_master_change_message::fields_type, record_date) == 148, "unexpected offset of security_master_change_message::fields_type::record_date");
static_assert(offsetof(security_master_change_message::fields_type, low_price_range) == 152, "unexpected offset of security_master_change_message::fields_type::low_price_range");
static_assert(offsetof(security_master_change_message::fields_type, high_price_range) == 156, "unexpected offset of security_master_change_message::fields_type::high_price_range");
static_assert(offsetof(security_master_change_message::fields_type, expiry_date) == 160, "unexpected offset of security_master_change_message::fields_type::expiry_date");
static_assert(offsetof(security_master_change_message::fields_type, no_delivery_start_date) == 164, "unexpected offset of security_master_change_message::fields_type::no_delivery_start_date");
static_assert(offsetof(security_master_change_message::fields_type, no_delivery_end_date) == 168, "unexpected offset of security_master_change_message::fields_type::no_delivery_end_date");
static_assert(offsetof(security_master_change_message::fields_type, st_eligibility_indicators) == 172, "unexpected offset of security_master_change_message::fields_type::st_eligibility_indicators");
static_assert(offsetof(security_master_change_message::fields_type, book_closure_start_date) == 174, "unexpected offset of security_master_change_message::fields_type::book_closure_start_date");
static_assert(offsetof(security_master_change_message::fields_type, book_closure_end_date) == 178, "unexpected offset of security_master_change_message::fields_type::book_closure_end_date");
static_assert(offsetof(security_master_change_message::fields_type, exercise_start_date) == 182, "unexpected offset of security_master_change_message::fields_type::exercise_start_date");
static_assert(offsetof(security_master_change_message::fields_type, exercise_end_date) == 186, "unexpected offset of security_master_change_message::fields_type::exercise_end_date");
static_assert(offsetof(security_master_change_message::fields_type, old_token) == 190, "unexpected offset of security_master_change_message::fields_type::old_token");
static_assert(offsetof(security_master_change_message::fields_type, asset_instrument) == 194, "unexpected offset of security_master_change_message::fields_type::asset_instrument");
static_assert(offsetof(security_master_change_message::fields_type, asset_name) == 200, "unexpected offset of security_master_change_message::fields_type::asset_name");
static_assert(offsetof(security_master_change_message::fields_type, asset_token) == 210, "unexpected offset of security_master_change_message::fields_type::asset_token");
static_assert(offsetof(security_master_change_message::fields_type, intrinsic_value) == 214, "unexpected offset of security_master_change_message::fields_type::intrinsic_value");
static_assert(offsetof(security_master_change_message::fields_type, extrinsic_value) == 218, "unexpected offset of security_master_change_message::fields_type::extrinsic_value");
static_assert(offsetof(security_master_change_message::fields_type, st_purpose) == 222, "unexpected offset of security_master_change_message::fields_type::st_purpose");
static_assert(offsetof(security_master_change_message::fields_type, local_update_date_time) == 224, "unexpected offset of security_master_change_message::fields_type::local_update_date_time");
static_assert(offsetof(security_master_change_message::fields_type, delete_flag) == 228, "unexpected offset of security_master_change_message::fields_type::delete_flag");
static_assert(offsetof(security_master_change_message::fields_type, remark) == 229, "unexpected offset of security_master_change_message::fields_type::remark");
static_assert(offsetof(security_master_change_message::fields_type, base_price) == 254, "unexpected offset of security_master_change_message::fields_type::base_price");
static_assert(sizeof(security_master_change_message::fields_type) == 258, "unexpected sizeof security_master_change_message::fields_type");
static_assert(sizeof(security_master_change_message) == sizeof(nnfdirect_orderentry::message_header) + sizeof(nnfdirect_orderentry::inner_header) + 258, "unexpected sizeof security_master_change_message");

#pragma pack(pop)
}
