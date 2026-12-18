#pragma once

#include <ostream>
#include <string_view>

#include "application/SignOnRequestInMessage.hpp"
#include "application/OrderEntryRequestMessage.hpp"
#include "application/OrderModificationRequestMessage.hpp"
#include "application/OrderCancellationRequestMessage.hpp"
#include "application/ExchangePortfolioRequestMessage.hpp"
#include "application/SignOnRequestOutMessage.hpp"
#include "application/SignOffRequestOutMessage.hpp"
#include "application/OrderConfirmationMessage.hpp"
#include "application/OrderModificationConfirmationMessage.hpp"
#include "application/OrderResponseMessage.hpp"
#include "application/SpreadOrderResponseMessage.hpp"
#include "application/TradeConfirmationMessage.hpp"
#include "application/OrderCancellationConfirmationMessage.hpp"
#include "application/ExchangePortfolioResponseMessage.hpp"
#include "application/ErrorResponseMessage.hpp"
#include "application/BranchOrderValueLimitUpdateResponseMessage.hpp"
#include "application/ResetUserPasswordResponseMessage.hpp"
#include "application/InvalidMessageLengthResponseMessage.hpp"
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;

inline std::ostream& operator<<(std::ostream& os, const packet_header& value) {
    os << "packet_length=" << value.packet_length.get().value()
       << ",packet_sequence_number=" << value.packet_sequence_number.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "transaction_code=\"" << nnfdirect_orderentry::transaction_code::to_string(value.transaction_code.get().value()) << '"'
       << ",log_time=" << (value.log_time.get().has_value() ? std::to_string(value.log_time.get().value()) : std::string_view("null"))
       << ",alpha_char=\"" << (value.alpha_char.get_trimmed().has_value() ? value.alpha_char.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trader_id=" << value.trader_id.get().value()
       << ",error_code=\"" << (value.error_code.get().has_value() ? nnfdirect_orderentry::error_code::to_string(value.error_code.get().value()) : std::string_view("null")) << '"'
       << ",header_timestamp=" << value.header_timestamp.get().value()
       << ",time_stamp_1=" << (value.time_stamp_1.get().has_value() ? std::to_string(value.time_stamp_1.get().value()) : std::string_view("null"))
       << ",time_stamp_2=" << (value.time_stamp_2.get().has_value() ? std::to_string(value.time_stamp_2.get().value()) : std::string_view("null"))
       << ",message_length=" << value.message_length.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sign_on_request_in_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",password=\"" << (msg.fields.password.get_trimmed().has_value() ? msg.fields.password.get_trimmed().value() : std::string_view("null")) << '"'
       << ",new_password=\"" << (msg.fields.new_password.get_trimmed().has_value() ? msg.fields.new_password.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trader_name=\"" << (msg.fields.trader_name.get_trimmed().has_value() ? msg.fields.trader_name.get_trimmed().value() : std::string_view("null")) << '"'
       << ",last_password_change_date=" << msg.fields.last_password_change_date.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",version_number=" << msg.fields.version_number.get().value()
       << ",batch_2_start_time=" << msg.fields.batch_2_start_time.get().value()
       << ",host_switch_context=\"" << (msg.fields.host_switch_context.get().has_value() ? std::string(1, msg.fields.host_switch_context.get().value()) : std::string_view("null")) << '"'
       << ",colour=\"" << (msg.fields.colour.get_trimmed().has_value() ? msg.fields.colour.get_trimmed().value() : std::string_view("null")) << '"'
       << ",user_type=" << msg.fields.user_type.get().value()
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",ws_class_name=\"" << msg.fields.ws_class_name.get_trimmed().value() << '"'
       << ",broker_status=\"" << (msg.fields.broker_status.get().has_value() ? std::string(1, msg.fields.broker_status.get().value()) : std::string_view("null")) << '"'
       << ",show_index=\"" << (msg.fields.show_index.get().has_value() ? std::string(1, msg.fields.show_index.get().value()) : std::string_view("null")) << '"'
       << ",st_broker_eligibility_per_mkt=" << static_cast<unsigned>(msg.fields.st_broker_eligibility_per_mkt.get().value())
       << ",member_type=" << msg.fields.member_type.get().value()
       << ",clearing_status=\"" << (msg.fields.clearing_status.get().has_value() ? std::string(1, msg.fields.clearing_status.get().value()) : std::string_view("null")) << '"'
       << ",broker_name=\"" << (msg.fields.broker_name.get_trimmed().has_value() ? msg.fields.broker_name.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_entry_request_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnfdirect_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << (msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.closeout_flag=\"" << (msg.fields.order_entry_body.closeout_flag.get().has_value() ? std::string(1, msg.fields.order_entry_body.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << (msg.fields.order_entry_body.account_number.get_trimmed().has_value() ? msg.fields.order_entry_body.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date.good_till_date_seconds=" << msg.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()
       << ",order_entry_body.good_till_date.good_till_days=" << (msg.fields.order_entry_body.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.order_entry_body.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << (msg.fields.order_entry_body.broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << (msg.fields.order_entry_body.settlor.get_trimmed().has_value() ? msg.fields.order_entry_body.settlor.get_trimmed().value() : std::string_view("null")) << '"'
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
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnfdirect_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << (msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.closeout_flag=\"" << (msg.fields.order_entry_body.closeout_flag.get().has_value() ? std::string(1, msg.fields.order_entry_body.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << (msg.fields.order_entry_body.account_number.get_trimmed().has_value() ? msg.fields.order_entry_body.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date.good_till_date_seconds=" << msg.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()
       << ",order_entry_body.good_till_date.good_till_days=" << (msg.fields.order_entry_body.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.order_entry_body.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << (msg.fields.order_entry_body.broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << (msg.fields.order_entry_body.settlor.get_trimmed().has_value() ? msg.fields.order_entry_body.settlor.get_trimmed().value() : std::string_view("null")) << '"'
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
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnfdirect_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << (msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.closeout_flag=\"" << (msg.fields.order_entry_body.closeout_flag.get().has_value() ? std::string(1, msg.fields.order_entry_body.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << (msg.fields.order_entry_body.account_number.get_trimmed().has_value() ? msg.fields.order_entry_body.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date.good_till_date_seconds=" << msg.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()
       << ",order_entry_body.good_till_date.good_till_days=" << (msg.fields.order_entry_body.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.order_entry_body.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << (msg.fields.order_entry_body.broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << (msg.fields.order_entry_body.settlor.get_trimmed().has_value() ? msg.fields.order_entry_body.settlor.get_trimmed().value() : std::string_view("null")) << '"'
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

inline std::ostream& operator<<(std::ostream& os, const exchange_portfolio_request_message& msg) {
    os << "last_update_dt_time=" << msg.fields.last_update_dt_time.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sign_on_request_out_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",password=\"" << (msg.fields.password.get_trimmed().has_value() ? msg.fields.password.get_trimmed().value() : std::string_view("null")) << '"'
       << ",new_password=\"" << (msg.fields.new_password.get_trimmed().has_value() ? msg.fields.new_password.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trader_name=\"" << (msg.fields.trader_name.get_trimmed().has_value() ? msg.fields.trader_name.get_trimmed().value() : std::string_view("null")) << '"'
       << ",last_password_change_date=" << msg.fields.last_password_change_date.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",version_number=" << msg.fields.version_number.get().value()
       << ",end_time=" << msg.fields.end_time.get().value()
       << ",colour=\"" << (msg.fields.colour.get_trimmed().has_value() ? msg.fields.colour.get_trimmed().value() : std::string_view("null")) << '"'
       << ",user_type=" << msg.fields.user_type.get().value()
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",broker_status=\"" << (msg.fields.broker_status.get().has_value() ? std::string(1, msg.fields.broker_status.get().value()) : std::string_view("null")) << '"'
       << ",show_index=\"" << (msg.fields.show_index.get().has_value() ? std::string(1, msg.fields.show_index.get().value()) : std::string_view("null")) << '"'
       << ",st_broker_eligibility_per_mkt=" << static_cast<unsigned>(msg.fields.st_broker_eligibility_per_mkt.get().value())
       << ",member_type=" << msg.fields.member_type.get().value()
       << ",clearing_status=\"" << (msg.fields.clearing_status.get().has_value() ? std::string(1, msg.fields.clearing_status.get().value()) : std::string_view("null")) << '"'
       << ",broker_name=\"" << (msg.fields.broker_name.get_trimmed().has_value() ? msg.fields.broker_name.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sign_off_request_out_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_confirmation_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnfdirect_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << (msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.closeout_flag=\"" << (msg.fields.order_entry_body.closeout_flag.get().has_value() ? std::string(1, msg.fields.order_entry_body.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << (msg.fields.order_entry_body.account_number.get_trimmed().has_value() ? msg.fields.order_entry_body.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date.good_till_date_seconds=" << msg.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()
       << ",order_entry_body.good_till_date.good_till_days=" << (msg.fields.order_entry_body.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.order_entry_body.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << (msg.fields.order_entry_body.broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << (msg.fields.order_entry_body.settlor.get_trimmed().has_value() ? msg.fields.order_entry_body.settlor.get_trimmed().value() : std::string_view("null")) << '"'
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
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnfdirect_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << (msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.closeout_flag=\"" << (msg.fields.order_entry_body.closeout_flag.get().has_value() ? std::string(1, msg.fields.order_entry_body.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << (msg.fields.order_entry_body.account_number.get_trimmed().has_value() ? msg.fields.order_entry_body.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date.good_till_date_seconds=" << msg.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()
       << ",order_entry_body.good_till_date.good_till_days=" << (msg.fields.order_entry_body.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.order_entry_body.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << (msg.fields.order_entry_body.broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << (msg.fields.order_entry_body.settlor.get_trimmed().has_value() ? msg.fields.order_entry_body.settlor.get_trimmed().value() : std::string_view("null")) << '"'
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

inline std::ostream& operator<<(std::ostream& os, const order_response_message& msg) {
    os << "order_entry_body.participant_type=\"" << (msg.fields.order_entry_body.participant_type.get().has_value() ? nnfdirect_orderentry::participant_type::to_string(msg.fields.order_entry_body.participant_type.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.competitor_period=" << msg.fields.order_entry_body.competitor_period.get().value()
       << ",order_entry_body.solicitor_period=" << msg.fields.order_entry_body.solicitor_period.get().value()
       << ",order_entry_body.modified_cancelled_by=\"" << (msg.fields.order_entry_body.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.order_entry_body.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.reason_code=\"" << (msg.fields.order_entry_body.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.order_entry_body.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.token_no=" << msg.fields.order_entry_body.token_no.get().value()
       << ",order_entry_body.contract_desc.instrument_name=\"" << msg.fields.order_entry_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.symbol=\"" << msg.fields.order_entry_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",order_entry_body.contract_desc.expiry_date=" << msg.fields.order_entry_body.contract_desc.expiry_date.get().value()
       << ",order_entry_body.contract_desc.strike_price=" << msg.fields.order_entry_body.contract_desc.strike_price.get().value()
       << ",order_entry_body.contract_desc.option_type=\"" << (msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.order_entry_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.contract_desc.ca_level=" << msg.fields.order_entry_body.contract_desc.ca_level.get().value()
       << ",order_entry_body.counter_party_broker_id=\"" << (msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.counter_party_broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.closeout_flag=\"" << (msg.fields.order_entry_body.closeout_flag.get().has_value() ? std::string(1, msg.fields.order_entry_body.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_entry_body.order_type=" << msg.fields.order_entry_body.order_type.get().value()
       << ",order_entry_body.order_number=" << msg.fields.order_entry_body.order_number.get().value()
       << ",order_entry_body.account_number=\"" << (msg.fields.order_entry_body.account_number.get_trimmed().has_value() ? msg.fields.order_entry_body.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.order_entry_body.book_type.get().value()) << '"'
       << ",order_entry_body.buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.order_entry_body.buy_sell_indicator.get().value()) << '"'
       << ",order_entry_body.disclosed_volume=" << msg.fields.order_entry_body.disclosed_volume.get().value()
       << ",order_entry_body.disclosed_volume_remaining=" << msg.fields.order_entry_body.disclosed_volume_remaining.get().value()
       << ",order_entry_body.total_volume_remaining=" << msg.fields.order_entry_body.total_volume_remaining.get().value()
       << ",order_entry_body.volume=" << msg.fields.order_entry_body.volume.get().value()
       << ",order_entry_body.volume_filled_today=" << msg.fields.order_entry_body.volume_filled_today.get().value()
       << ",order_entry_body.price=" << msg.fields.order_entry_body.price.get().value()
       << ",order_entry_body.trigger_price=" << msg.fields.order_entry_body.trigger_price.get().value()
       << ",order_entry_body.good_till_date.good_till_date_seconds=" << msg.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()
       << ",order_entry_body.good_till_date.good_till_days=" << (msg.fields.order_entry_body.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.order_entry_body.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",order_entry_body.entry_date_time=" << msg.fields.order_entry_body.entry_date_time.get().value()
       << ",order_entry_body.minimum_fill_aon_volume=" << msg.fields.order_entry_body.minimum_fill_aon_volume.get().value()
       << ",order_entry_body.last_modified=" << msg.fields.order_entry_body.last_modified.get().value()
       << ",order_entry_body.st_order_flags=" << static_cast<unsigned>(msg.fields.order_entry_body.st_order_flags.get().value())
       << ",order_entry_body.branch_id=" << msg.fields.order_entry_body.branch_id.get().value()
       << ",order_entry_body.trader_id=" << msg.fields.order_entry_body.trader_id.get().value()
       << ",order_entry_body.broker_id=\"" << (msg.fields.order_entry_body.broker_id.get_trimmed().has_value() ? msg.fields.order_entry_body.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_entry_body.c_ord_filler=\"" << msg.fields.order_entry_body.c_ord_filler.get_trimmed().value() << '"'
       << ",order_entry_body.open_close=\"" << msg.fields.order_entry_body.open_close.get().value() << '"'
       << ",order_entry_body.settlor=\"" << (msg.fields.order_entry_body.settlor.get_trimmed().has_value() ? msg.fields.order_entry_body.settlor.get_trimmed().value() : std::string_view("null")) << '"'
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

inline std::ostream& operator<<(std::ostream& os, const spread_order_response_message& msg) {
    os << "spread_order_body.participant_type_1=\"" << msg.fields.spread_order_body.participant_type_1.get().value() << '"'
       << ",spread_order_body.competitor_period_1=" << msg.fields.spread_order_body.competitor_period_1.get().value()
       << ",spread_order_body.solicitor_period_1=" << msg.fields.spread_order_body.solicitor_period_1.get().value()
       << ",spread_order_body.mod_cxl_by_1=\"" << msg.fields.spread_order_body.mod_cxl_by_1.get().value() << '"'
       << ",spread_order_body.reason_code_1=" << msg.fields.spread_order_body.reason_code_1.get().value()
       << ",spread_order_body.start_alpha_1=\"" << msg.fields.spread_order_body.start_alpha_1.get_trimmed().value() << '"'
       << ",spread_order_body.end_alpha_1=\"" << msg.fields.spread_order_body.end_alpha_1.get_trimmed().value() << '"'
       << ",spread_order_body.token_1=" << msg.fields.spread_order_body.token_1.get().value()
       << ",spread_order_body.contract_desc.instrument_name=\"" << msg.fields.spread_order_body.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",spread_order_body.contract_desc.symbol=\"" << msg.fields.spread_order_body.contract_desc.symbol.get_trimmed().value() << '"'
       << ",spread_order_body.contract_desc.expiry_date=" << msg.fields.spread_order_body.contract_desc.expiry_date.get().value()
       << ",spread_order_body.contract_desc.strike_price=" << msg.fields.spread_order_body.contract_desc.strike_price.get().value()
       << ",spread_order_body.contract_desc.option_type=\"" << (msg.fields.spread_order_body.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.spread_order_body.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",spread_order_body.contract_desc.ca_level=" << msg.fields.spread_order_body.contract_desc.ca_level.get().value()
       << ",spread_order_body.op_broker_id_1=\"" << msg.fields.spread_order_body.op_broker_id_1.get_trimmed().value() << '"'
       << ",spread_order_body.order_type_1=" << msg.fields.spread_order_body.order_type_1.get().value()
       << ",spread_order_body.order_number_1=" << msg.fields.spread_order_body.order_number_1.get().value()
       << ",spread_order_body.account_number_1=\"" << (msg.fields.spread_order_body.account_number_1.get_trimmed().has_value() ? msg.fields.spread_order_body.account_number_1.get_trimmed().value() : std::string_view("null")) << '"'
       << ",spread_order_body.book_type_1=\"" << nnfdirect_orderentry::book_type_1::to_string(msg.fields.spread_order_body.book_type_1.get().value()) << '"'
       << ",spread_order_body.buy_sell_1=" << msg.fields.spread_order_body.buy_sell_1.get().value()
       << ",spread_order_body.disclosed_vol_1=" << msg.fields.spread_order_body.disclosed_vol_1.get().value()
       << ",spread_order_body.disclosed_vol_remaining_1=" << msg.fields.spread_order_body.disclosed_vol_remaining_1.get().value()
       << ",spread_order_body.total_vol_remaining_1=" << msg.fields.spread_order_body.total_vol_remaining_1.get().value()
       << ",spread_order_body.volume_1=" << msg.fields.spread_order_body.volume_1.get().value()
       << ",spread_order_body.volume_filled_today_1=" << msg.fields.spread_order_body.volume_filled_today_1.get().value()
       << ",spread_order_body.price_1=" << msg.fields.spread_order_body.price_1.get().value()
       << ",spread_order_body.trigger_price_1=" << msg.fields.spread_order_body.trigger_price_1.get().value()
       << ",spread_order_body.good_till_date_1.good_till_date_seconds=" << msg.fields.spread_order_body.good_till_date_1.good_till_date_seconds.get().value()
       << ",spread_order_body.good_till_date_1.good_till_days=" << (msg.fields.spread_order_body.good_till_date_1.good_till_days.get().has_value() ? std::to_string(msg.fields.spread_order_body.good_till_date_1.good_till_days.get().value()) : std::string_view("null"))
       << ",spread_order_body.entry_date_time_1=" << msg.fields.spread_order_body.entry_date_time_1.get().value()
       << ",spread_order_body.min_fill_aon_1=" << msg.fields.spread_order_body.min_fill_aon_1.get().value()
       << ",spread_order_body.last_modified_1=" << msg.fields.spread_order_body.last_modified_1.get().value()
       << ",spread_order_body.st_order_flags=" << static_cast<unsigned>(msg.fields.spread_order_body.st_order_flags.get().value())
       << ",spread_order_body.branch_id_1=" << msg.fields.spread_order_body.branch_id_1.get().value()
       << ",spread_order_body.trader_id_1=" << msg.fields.spread_order_body.trader_id_1.get().value()
       << ",spread_order_body.broker_id_1=\"" << msg.fields.spread_order_body.broker_id_1.get_trimmed().value() << '"'
       << ",spread_order_body.c_ord_filler=\"" << msg.fields.spread_order_body.c_ord_filler.get_trimmed().value() << '"'
       << ",spread_order_body.open_close_1=\"" << msg.fields.spread_order_body.open_close_1.get().value() << '"'
       << ",spread_order_body.settlor_1=\"" << (msg.fields.spread_order_body.settlor_1.get_trimmed().has_value() ? msg.fields.spread_order_body.settlor_1.get_trimmed().value() : std::string_view("null")) << '"'
       << ",spread_order_body.pro_client_1=" << msg.fields.spread_order_body.pro_client_1.get().value()
       << ",spread_order_body.settlement_period_1=" << msg.fields.spread_order_body.settlement_period_1.get().value()
       << ",spread_order_body.additional_order_flags=" << static_cast<unsigned>(msg.fields.spread_order_body.additional_order_flags.get().value())
       << ",spread_order_body.nnf_field=" << msg.fields.spread_order_body.nnf_field.get().value()
       << ",spread_order_body.mkt_replay=" << msg.fields.spread_order_body.mkt_replay.get().value()
       << ",spread_order_body.pan=\"" << msg.fields.spread_order_body.pan.get_trimmed().value() << '"'
       << ",spread_order_body.algo_id=" << msg.fields.spread_order_body.algo_id.get().value()
       << ",spread_order_body.last_activity_reference=" << msg.fields.spread_order_body.last_activity_reference.get().value()
       << ",spread_order_body.price_diff=" << msg.fields.spread_order_body.price_diff.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].token_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].token_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].token_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].token_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].contract_desc.instrument_name=\"" << msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[1].contract_desc.instrument_name=\"" << msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[0].contract_desc.symbol=\"" << msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.symbol.get_trimmed().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[1].contract_desc.symbol=\"" << msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.symbol.get_trimmed().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[0].contract_desc.expiry_date=" << msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.expiry_date.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].contract_desc.expiry_date=" << msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.expiry_date.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].contract_desc.strike_price=" << msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.strike_price.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].contract_desc.strike_price=" << msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.strike_price.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].contract_desc.option_type=\"" << (msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.option_type.get_trimmed().has_value() ? msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",spread_order_body.ms_spd_leg_info[1].contract_desc.option_type=\"" << (msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.option_type.get_trimmed().has_value() ? msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",spread_order_body.ms_spd_leg_info[0].contract_desc.ca_level=" << msg.fields.spread_order_body.ms_spd_leg_info[0].contract_desc.ca_level.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].contract_desc.ca_level=" << msg.fields.spread_order_body.ms_spd_leg_info[1].contract_desc.ca_level.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].op_broker_id_2=\"" << msg.fields.spread_order_body.ms_spd_leg_info[0].op_broker_id_2.get_trimmed().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[1].op_broker_id_2=\"" << msg.fields.spread_order_body.ms_spd_leg_info[1].op_broker_id_2.get_trimmed().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[0].order_type_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].order_type_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].order_type_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].order_type_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].buy_sell_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].buy_sell_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].buy_sell_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].buy_sell_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].disclosed_vol_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].disclosed_vol_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].disclosed_vol_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].disclosed_vol_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].disclosed_vol_remaining_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].disclosed_vol_remaining_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].disclosed_vol_remaining_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].disclosed_vol_remaining_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].total_vol_remaining_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].total_vol_remaining_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].total_vol_remaining_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].total_vol_remaining_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].volume_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].volume_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].volume_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].volume_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].volume_filled_today_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].volume_filled_today_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].volume_filled_today_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].volume_filled_today_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].price_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].price_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].price_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].price_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].trigger_price_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].trigger_price_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].trigger_price_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].trigger_price_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].min_fill_aon_2=" << msg.fields.spread_order_body.ms_spd_leg_info[0].min_fill_aon_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[1].min_fill_aon_2=" << msg.fields.spread_order_body.ms_spd_leg_info[1].min_fill_aon_2.get().value()
       << ",spread_order_body.ms_spd_leg_info[0].st_order_flags=" << static_cast<unsigned>(msg.fields.spread_order_body.ms_spd_leg_info[0].st_order_flags.get().value())
       << ",spread_order_body.ms_spd_leg_info[1].st_order_flags=" << static_cast<unsigned>(msg.fields.spread_order_body.ms_spd_leg_info[1].st_order_flags.get().value())
       << ",spread_order_body.ms_spd_leg_info[0].open_close_2=\"" << msg.fields.spread_order_body.ms_spd_leg_info[0].open_close_2.get().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[1].open_close_2=\"" << msg.fields.spread_order_body.ms_spd_leg_info[1].open_close_2.get().value() << '"'
       << ",spread_order_body.ms_spd_leg_info[0].additional_order_flags=" << static_cast<unsigned>(msg.fields.spread_order_body.ms_spd_leg_info[0].additional_order_flags.get().value())
       << ",spread_order_body.ms_spd_leg_info[1].additional_order_flags=" << static_cast<unsigned>(msg.fields.spread_order_body.ms_spd_leg_info[1].additional_order_flags.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_confirmation_message& msg) {
    os << "response_order_number=" << msg.fields.response_order_number.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trader_number=" << msg.fields.trader_number.get().value()
       << ",account_number=\"" << (msg.fields.account_number.get_trimmed().has_value() ? msg.fields.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.buy_sell_indicator.get().value()) << '"'
       << ",original_volume=" << msg.fields.original_volume.get().value()
       << ",disclosed_volume=" << msg.fields.disclosed_volume.get().value()
       << ",remaining_volume=" << msg.fields.remaining_volume.get().value()
       << ",disclosed_volume_remaining=" << msg.fields.disclosed_volume_remaining.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",st_order_flags=" << static_cast<unsigned>(msg.fields.st_order_flags.get().value())
       << ",good_till_date.good_till_date_seconds=" << msg.fields.good_till_date.good_till_date_seconds.get().value()
       << ",good_till_date.good_till_days=" << (msg.fields.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.good_till_date.good_till_days.get().value()) : std::string_view("null"))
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
       << ",old_pan=\"" << (msg.fields.old_pan.get_trimmed().has_value() ? msg.fields.old_pan.get_trimmed().value() : std::string_view("null")) << '"'
       << ",algo_id=" << msg.fields.algo_id.get().value()
       << ",last_activity_reference=" << msg.fields.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancellation_confirmation_message&) {
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const exchange_portfolio_response_message& msg) {
    os << "no_of_records=" << msg.fields.no_of_records.get().value()
       << ",more_records=\"" << msg.fields.more_records.get().value() << '"'
       << ",portfolio_data[0].portfolio=\"" << msg.fields.portfolio_data[0].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[1].portfolio=\"" << msg.fields.portfolio_data[1].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[2].portfolio=\"" << msg.fields.portfolio_data[2].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[3].portfolio=\"" << msg.fields.portfolio_data[3].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[4].portfolio=\"" << msg.fields.portfolio_data[4].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[5].portfolio=\"" << msg.fields.portfolio_data[5].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[6].portfolio=\"" << msg.fields.portfolio_data[6].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[7].portfolio=\"" << msg.fields.portfolio_data[7].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[8].portfolio=\"" << msg.fields.portfolio_data[8].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[9].portfolio=\"" << msg.fields.portfolio_data[9].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[10].portfolio=\"" << msg.fields.portfolio_data[10].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[11].portfolio=\"" << msg.fields.portfolio_data[11].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[12].portfolio=\"" << msg.fields.portfolio_data[12].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[13].portfolio=\"" << msg.fields.portfolio_data[13].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[14].portfolio=\"" << msg.fields.portfolio_data[14].portfolio.get_trimmed().value() << '"'
       << ",portfolio_data[0].token=" << msg.fields.portfolio_data[0].token.get().value()
       << ",portfolio_data[1].token=" << msg.fields.portfolio_data[1].token.get().value()
       << ",portfolio_data[2].token=" << msg.fields.portfolio_data[2].token.get().value()
       << ",portfolio_data[3].token=" << msg.fields.portfolio_data[3].token.get().value()
       << ",portfolio_data[4].token=" << msg.fields.portfolio_data[4].token.get().value()
       << ",portfolio_data[5].token=" << msg.fields.portfolio_data[5].token.get().value()
       << ",portfolio_data[6].token=" << msg.fields.portfolio_data[6].token.get().value()
       << ",portfolio_data[7].token=" << msg.fields.portfolio_data[7].token.get().value()
       << ",portfolio_data[8].token=" << msg.fields.portfolio_data[8].token.get().value()
       << ",portfolio_data[9].token=" << msg.fields.portfolio_data[9].token.get().value()
       << ",portfolio_data[10].token=" << msg.fields.portfolio_data[10].token.get().value()
       << ",portfolio_data[11].token=" << msg.fields.portfolio_data[11].token.get().value()
       << ",portfolio_data[12].token=" << msg.fields.portfolio_data[12].token.get().value()
       << ",portfolio_data[13].token=" << msg.fields.portfolio_data[13].token.get().value()
       << ",portfolio_data[14].token=" << msg.fields.portfolio_data[14].token.get().value()
       << ",portfolio_data[0].last_update_dt_time=" << msg.fields.portfolio_data[0].last_update_dt_time.get().value()
       << ",portfolio_data[1].last_update_dt_time=" << msg.fields.portfolio_data[1].last_update_dt_time.get().value()
       << ",portfolio_data[2].last_update_dt_time=" << msg.fields.portfolio_data[2].last_update_dt_time.get().value()
       << ",portfolio_data[3].last_update_dt_time=" << msg.fields.portfolio_data[3].last_update_dt_time.get().value()
       << ",portfolio_data[4].last_update_dt_time=" << msg.fields.portfolio_data[4].last_update_dt_time.get().value()
       << ",portfolio_data[5].last_update_dt_time=" << msg.fields.portfolio_data[5].last_update_dt_time.get().value()
       << ",portfolio_data[6].last_update_dt_time=" << msg.fields.portfolio_data[6].last_update_dt_time.get().value()
       << ",portfolio_data[7].last_update_dt_time=" << msg.fields.portfolio_data[7].last_update_dt_time.get().value()
       << ",portfolio_data[8].last_update_dt_time=" << msg.fields.portfolio_data[8].last_update_dt_time.get().value()
       << ",portfolio_data[9].last_update_dt_time=" << msg.fields.portfolio_data[9].last_update_dt_time.get().value()
       << ",portfolio_data[10].last_update_dt_time=" << msg.fields.portfolio_data[10].last_update_dt_time.get().value()
       << ",portfolio_data[11].last_update_dt_time=" << msg.fields.portfolio_data[11].last_update_dt_time.get().value()
       << ",portfolio_data[12].last_update_dt_time=" << msg.fields.portfolio_data[12].last_update_dt_time.get().value()
       << ",portfolio_data[13].last_update_dt_time=" << msg.fields.portfolio_data[13].last_update_dt_time.get().value()
       << ",portfolio_data[14].last_update_dt_time=" << msg.fields.portfolio_data[14].last_update_dt_time.get().value()
       << ",portfolio_data[0].delete_flag=\"" << (msg.fields.portfolio_data[0].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[0].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[1].delete_flag=\"" << (msg.fields.portfolio_data[1].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[1].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[2].delete_flag=\"" << (msg.fields.portfolio_data[2].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[2].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[3].delete_flag=\"" << (msg.fields.portfolio_data[3].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[3].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[4].delete_flag=\"" << (msg.fields.portfolio_data[4].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[4].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[5].delete_flag=\"" << (msg.fields.portfolio_data[5].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[5].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[6].delete_flag=\"" << (msg.fields.portfolio_data[6].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[6].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[7].delete_flag=\"" << (msg.fields.portfolio_data[7].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[7].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[8].delete_flag=\"" << (msg.fields.portfolio_data[8].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[8].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[9].delete_flag=\"" << (msg.fields.portfolio_data[9].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[9].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[10].delete_flag=\"" << (msg.fields.portfolio_data[10].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[10].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[11].delete_flag=\"" << (msg.fields.portfolio_data[11].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[11].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[12].delete_flag=\"" << (msg.fields.portfolio_data[12].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[12].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[13].delete_flag=\"" << (msg.fields.portfolio_data[13].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[13].delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",portfolio_data[14].delete_flag=\"" << (msg.fields.portfolio_data[14].delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.portfolio_data[14].delete_flag.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const error_response_message& msg) {
    os << "key=\"" << msg.fields.key.get_trimmed().value() << '"'
       << ",error_message=\"" << msg.fields.error_message.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const branch_order_value_limit_update_response_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",branch_limits[0].branch_buy_value_limit=" << msg.fields.branch_limits[0].branch_buy_value_limit.get().value()
       << ",branch_limits[1].branch_buy_value_limit=" << msg.fields.branch_limits[1].branch_buy_value_limit.get().value()
       << ",branch_limits[0].branch_sell_value_limit=" << msg.fields.branch_limits[0].branch_sell_value_limit.get().value()
       << ",branch_limits[1].branch_sell_value_limit=" << msg.fields.branch_limits[1].branch_sell_value_limit.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const reset_user_password_response_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const invalid_message_length_response_message&) {
    return os;
}

}
