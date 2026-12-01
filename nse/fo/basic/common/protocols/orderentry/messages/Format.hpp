#pragma once

#include <ostream>
#include <string_view>

#include "SignOnRequestInMessage.hpp"
#include "OrderEntryRequestMessage.hpp"
#include "OrderModificationRequestMessage.hpp"
#include "OrderCancellationRequestMessage.hpp"
#include "SignOnRequestOutMessage.hpp"
#include "SignOffRequestOutMessage.hpp"
#include "OrderConfirmationMessage.hpp"
#include "OrderModificationConfirmationMessage.hpp"
#include "TradeConfirmationMessage.hpp"
#include "OrderCancellationConfirmationMessage.hpp"
#include "../json/messages/order_cancellation_confirmation_message_json.hpp"

namespace nse::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nse::nsefo::orderentry::nnf::v9_50;

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "transaction_code=\"" << nnf_orderentry::transaction_code::to_string(value.transaction_code.get().value()) << '"'
       << ",log_time=" << (value.log_time.get().has_value() ? std::to_string(value.log_time.get().value()) : std::string_view("null"))
       << ",alpha_char=\"" << (value.alpha_char.get_trimmed().has_value() ? value.alpha_char.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trader_id=" << value.trader_id.get().value()
       << ",error_code=\"" << (value.error_code.get().has_value() ? nnf_orderentry::error_code::to_string(value.error_code.get().value()) : std::string_view("null")) << '"'
       << ",header_timestamp=" << value.header_timestamp.get().value()
       << ",time_stamp_1=" << (value.time_stamp_1.get().has_value() ? std::to_string(value.time_stamp_1.get().value()) : std::string_view("null"))
       << ",time_stamp_2=" << (value.time_stamp_2.get().has_value() ? std::to_string(value.time_stamp_2.get().value()) : std::string_view("null"))
       << ",message_length=" << value.message_length.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sign_on_request_in_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",password=\"" << msg.fields.password.get_trimmed().value() << '"'
       << ",new_password=\"" << msg.fields.new_password.get_trimmed().value() << '"'
       << ",trader_name=\"" << msg.fields.trader_name.get_trimmed().value() << '"'
       << ",last_password_change_date=" << msg.fields.last_password_change_date.get().value()
       << ",broker_id=\"" << msg.fields.broker_id.get_trimmed().value() << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",version_number=" << msg.fields.version_number.get().value()
       << ",batch_2_start_time=" << msg.fields.batch_2_start_time.get().value()
       << ",host_switch_context=\"" << msg.fields.host_switch_context.get().value() << '"'
       << ",colour=\"" << msg.fields.colour.get_trimmed().value() << '"'
       << ",user_type=" << msg.fields.user_type.get().value()
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",ws_class_name=\"" << msg.fields.ws_class_name.get_trimmed().value() << '"'
       << ",broker_status=\"" << msg.fields.broker_status.get().value() << '"'
       << ",show_index=\"" << msg.fields.show_index.get().value() << '"'
       << ",st_broker_eligibility_per_mkt=" << static_cast<unsigned>(msg.fields.st_broker_eligibility_per_mkt.get().value())
       << ",member_type=" << msg.fields.member_type.get().value()
       << ",clearing_status=\"" << msg.fields.clearing_status.get().value() << '"'
       << ",broker_name=\"" << msg.fields.broker_name.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_entry_request_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnf_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnf_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnf_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.closeout_flag=\"" << msg.fields.order_entry_body.closeout_flag.get().value() << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << msg.fields.order_entry_body.account_number.get_trimmed().value() << '"'
       << ",order_entry_body.book_type=\"" << nnf_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnf_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date=" << msg.fields.order_entry_body.good_till_date.get().value()
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << msg.fields.order_entry_body.broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << msg.fields.order_entry_body.settlor.get_trimmed().value() << '"'
       << ",order_entry_body.pro_client_indicator=" << msg.fields.order_entry_body.pro_client_indicator.get().value()
       << ",order_entry_body.settlement_period=" << msg.fields.order_entry_body.settlement_period.get().value()
       << ",order_entry_body.additional_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.additional_order_flags.get().value())
       << ",order_entry_body.nnf_field=" << msg.fields.order_entry_body.nnf_field.get().value()
       << ",order_entry_body.mkt_replay=" << msg.fields.order_entry_body.mkt_replay.get().value()
       << ",order_entry_body.pan=\"" << msg.fields.order_entry_body.pan.get_trimmed().value() << '"'
       << ",order_entry_body.algo_id=" << msg.fields.order_entry_body.algo_id.get().value()
       << ",order_entry_body.last_activity_reference=" << msg.fields.order_entry_body.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_modification_request_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnf_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnf_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnf_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.closeout_flag=\"" << msg.fields.order_entry_body.closeout_flag.get().value() << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << msg.fields.order_entry_body.account_number.get_trimmed().value() << '"'
       << ",order_entry_body.book_type=\"" << nnf_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnf_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date=" << msg.fields.order_entry_body.good_till_date.get().value()
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << msg.fields.order_entry_body.broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << msg.fields.order_entry_body.settlor.get_trimmed().value() << '"'
       << ",order_entry_body.pro_client_indicator=" << msg.fields.order_entry_body.pro_client_indicator.get().value()
       << ",order_entry_body.settlement_period=" << msg.fields.order_entry_body.settlement_period.get().value()
       << ",order_entry_body.additional_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.additional_order_flags.get().value())
       << ",order_entry_body.nnf_field=" << msg.fields.order_entry_body.nnf_field.get().value()
       << ",order_entry_body.mkt_replay=" << msg.fields.order_entry_body.mkt_replay.get().value()
       << ",order_entry_body.pan=\"" << msg.fields.order_entry_body.pan.get_trimmed().value() << '"'
       << ",order_entry_body.algo_id=" << msg.fields.order_entry_body.algo_id.get().value()
       << ",order_entry_body.last_activity_reference=" << msg.fields.order_entry_body.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancellation_request_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnf_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnf_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnf_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.closeout_flag=\"" << msg.fields.order_entry_body.closeout_flag.get().value() << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << msg.fields.order_entry_body.account_number.get_trimmed().value() << '"'
       << ",order_entry_body.book_type=\"" << nnf_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnf_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date=" << msg.fields.order_entry_body.good_till_date.get().value()
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << msg.fields.order_entry_body.broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << msg.fields.order_entry_body.settlor.get_trimmed().value() << '"'
       << ",order_entry_body.pro_client_indicator=" << msg.fields.order_entry_body.pro_client_indicator.get().value()
       << ",order_entry_body.settlement_period=" << msg.fields.order_entry_body.settlement_period.get().value()
       << ",order_entry_body.additional_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.additional_order_flags.get().value())
       << ",order_entry_body.nnf_field=" << msg.fields.order_entry_body.nnf_field.get().value()
       << ",order_entry_body.mkt_replay=" << msg.fields.order_entry_body.mkt_replay.get().value()
       << ",order_entry_body.pan=\"" << msg.fields.order_entry_body.pan.get_trimmed().value() << '"'
       << ",order_entry_body.algo_id=" << msg.fields.order_entry_body.algo_id.get().value()
       << ",order_entry_body.last_activity_reference=" << msg.fields.order_entry_body.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sign_on_request_out_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",password=\"" << msg.fields.password.get_trimmed().value() << '"'
       << ",new_password=\"" << msg.fields.new_password.get_trimmed().value() << '"'
       << ",trader_name=\"" << msg.fields.trader_name.get_trimmed().value() << '"'
       << ",last_password_change_date=" << msg.fields.last_password_change_date.get().value()
       << ",broker_id=\"" << msg.fields.broker_id.get_trimmed().value() << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",version_number=" << msg.fields.version_number.get().value()
       << ",end_time=" << msg.fields.end_time.get().value()
       << ",colour=\"" << msg.fields.colour.get_trimmed().value() << '"'
       << ",user_type=" << msg.fields.user_type.get().value()
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",broker_status=\"" << msg.fields.broker_status.get().value() << '"'
       << ",show_index=\"" << msg.fields.show_index.get().value() << '"'
       << ",st_broker_eligibility_per_mkt=" << static_cast<unsigned>(msg.fields.st_broker_eligibility_per_mkt.get().value())
       << ",member_type=" << msg.fields.member_type.get().value()
       << ",clearing_status=\"" << msg.fields.clearing_status.get().value() << '"'
       << ",broker_name=\"" << msg.fields.broker_name.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sign_off_request_out_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_confirmation_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnf_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnf_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnf_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.closeout_flag=\"" << msg.fields.order_entry_body.closeout_flag.get().value() << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << msg.fields.order_entry_body.account_number.get_trimmed().value() << '"'
       << ",order_entry_body.book_type=\"" << nnf_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnf_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date=" << msg.fields.order_entry_body.good_till_date.get().value()
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << msg.fields.order_entry_body.broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << msg.fields.order_entry_body.settlor.get_trimmed().value() << '"'
       << ",order_entry_body.pro_client_indicator=" << msg.fields.order_entry_body.pro_client_indicator.get().value()
       << ",order_entry_body.settlement_period=" << msg.fields.order_entry_body.settlement_period.get().value()
       << ",order_entry_body.additional_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.additional_order_flags.get().value())
       << ",order_entry_body.nnf_field=" << msg.fields.order_entry_body.nnf_field.get().value()
       << ",order_entry_body.mkt_replay=" << msg.fields.order_entry_body.mkt_replay.get().value()
       << ",order_entry_body.pan=\"" << msg.fields.order_entry_body.pan.get_trimmed().value() << '"'
       << ",order_entry_body.algo_id=" << msg.fields.order_entry_body.algo_id.get().value()
       << ",order_entry_body.last_activity_reference=" << msg.fields.order_entry_body.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_modification_confirmation_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnf_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnf_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnf_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.closeout_flag=\"" << msg.fields.order_entry_body.closeout_flag.get().value() << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << msg.fields.order_entry_body.account_number.get_trimmed().value() << '"'
       << ",order_entry_body.book_type=\"" << nnf_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnf_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date=" << msg.fields.order_entry_body.good_till_date.get().value()
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << msg.fields.order_entry_body.broker_id.get_trimmed().value() << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << msg.fields.order_entry_body.settlor.get_trimmed().value() << '"'
       << ",order_entry_body.pro_client_indicator=" << msg.fields.order_entry_body.pro_client_indicator.get().value()
       << ",order_entry_body.settlement_period=" << msg.fields.order_entry_body.settlement_period.get().value()
       << ",order_entry_body.additional_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.additional_order_flags.get().value())
       << ",order_entry_body.nnf_field=" << msg.fields.order_entry_body.nnf_field.get().value()
       << ",order_entry_body.mkt_replay=" << msg.fields.order_entry_body.mkt_replay.get().value()
       << ",order_entry_body.pan=\"" << msg.fields.order_entry_body.pan.get_trimmed().value() << '"'
       << ",order_entry_body.algo_id=" << msg.fields.order_entry_body.algo_id.get().value()
       << ",order_entry_body.last_activity_reference=" << msg.fields.order_entry_body.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_confirmation_message& msg) {
    os << "response_order_number=" << msg.fields.response_order_number.get().value()
       << ",broker_id=\"" << msg.fields.broker_id.get_trimmed().value() << '"'
       << ",trader_number=" << msg.fields.trader_number.get().value()
       << ",account_number=\"" << msg.fields.account_number.get_trimmed().value() << '"'
       << ",buy_sell_indicator=\"" << nnf_orderentry::buy_sell_indicator::to_string(msg.fields.buy_sell_indicator.get().value()) << '"'
       << ",original_volume=" << msg.fields.original_volume.get().value()
       << ",disclosed_volume=" << msg.fields.disclosed_volume.get().value()
       << ",remaining_volume=" << msg.fields.remaining_volume.get().value()
       << ",disclosed_volume_remaining=" << msg.fields.disclosed_volume_remaining.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",st_order_flags=" << static_cast<unsigned>(msg.fields.st_order_flags.get().value())
       << ",good_till_date=" << msg.fields.good_till_date.get().value()
       << ",fill_number=" << msg.fields.fill_number.get().value()
       << ",fill_quantity=" << msg.fields.fill_quantity.get().value()
       << ",fill_price=" << msg.fields.fill_price.get().value()
       << ",volume_filled_today=" << msg.fields.volume_filled_today.get().value()
       << ",activity_type=\"" << msg.fields.activity_type.get_trimmed().value() << '"'
       << ",activity_time=" << msg.fields.activity_time.get().value()
       << ",counter_trader_order_number=" << msg.fields.counter_trader_order_number.get().value()
       << ",counter_broker_id=\"" << msg.fields.counter_broker_id.get_trimmed().value() << '"'
       << ",token=" << msg.fields.token.get().value()
       << ",contract_desc.instrument_name=\"" << msg.fields.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",contract_desc.symbol=\"" << msg.fields.contract_desc.symbol.get_trimmed().value() << '"'
       << ",contract_desc.expiry_date=" << msg.fields.contract_desc.expiry_date.get().value()
       << ",contract_desc.strike_price=" << msg.fields.contract_desc.strike_price.get().value()
       << ",contract_desc.option_type=\"" << (msg.fields.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contract_desc.ca_level=" << msg.fields.contract_desc.ca_level.get().value()
       << ",open_close=\"" << msg.fields.open_close.get().value() << '"'
       << ",old_open_close=\"" << msg.fields.old_open_close.get().value() << '"'
       << ",trade_book_type=\"" << msg.fields.trade_book_type.get().value() << '"'
       << ",old_account_number=\"" << msg.fields.old_account_number.get_trimmed().value() << '"'
       << ",participant=\"" << msg.fields.participant.get_trimmed().value() << '"'
       << ",old_participant=\"" << msg.fields.old_participant.get_trimmed().value() << '"'
       << ",additional_order_flags=" << static_cast<unsigned>(msg.fields.additional_order_flags.get().value())
       << ",pan=\"" << msg.fields.pan.get_trimmed().value() << '"'
       << ",old_pan=\"" << msg.fields.old_pan.get_trimmed().value() << '"'
       << ",algo_id=" << msg.fields.algo_id.get().value()
       << ",last_activity_reference=" << msg.fields.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancellation_confirmation_message& msg) {
    os << "tail=" << json::tail_to_json_string(msg)
       ;
    return os;
}

}
