#pragma once

#include <ostream>
#include <string_view>

#include "session/LogonMessage.hpp"
#include "session/LogonReplyMessage.hpp"
#include "session/LogoutMessage.hpp"
#include "session/MissedMessageRequestMessage.hpp"
#include "session/MissedMessageRequestAckMessage.hpp"
#include "session/MissedMessageReportMessage.hpp"
#include "session/RejectMessage.hpp"
#include "session/SystemStatusMessage.hpp"
#include "application/ExecutionReportMessage.hpp"
#include "application/OrderMassCancelReportMessage.hpp"
#include "application/QuoteRequestMessage.hpp"
#include "application/QuoteStatusReportMessage.hpp"
#include "application/QuoteRequestRejectMessage.hpp"
#include "application/RfqQuoteMessage.hpp"
#include "application/QuoteAckMessage.hpp"
#include "application/QuoteResponseMessage.hpp"
#include "application/RfqExecutionReportMessage.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/TransactTime.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "start_of_message=" << static_cast<int>(value.start_of_message.get().value())
       << ",message_length=" << value.message_length.get().value()
       << ",message_type=\"" << ntgi_nativetradinggatewayrecovery::message_type::to_string(value.message_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const transact_time& value) {
    os << "seconds=" << value.seconds.get().value()
       << ",nanoseconds=" << value.nanoseconds.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const logon_message& msg) {
    os << "user_name=\"" << (msg.fields.user_name.get_trimmed().has_value() ? msg.fields.user_name.get_trimmed().value() : std::string_view("null")) << '"'
       << ",password=\"" << (msg.fields.password.get_trimmed().has_value() ? msg.fields.password.get_trimmed().value() : std::string_view("null")) << '"'
       << ",new_password=\"" << (msg.fields.new_password.get_trimmed().has_value() ? msg.fields.new_password.get_trimmed().value() : std::string_view("null")) << '"'
       << ",message_version=" << static_cast<unsigned>(msg.fields.message_version.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const logon_reply_message& msg) {
    os << "reject_code=\"" << ntgi_nativetradinggatewayrecovery::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",password_expiry_day_count=\"" << (msg.fields.password_expiry_day_count.get_trimmed().has_value() ? msg.fields.password_expiry_day_count.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const logout_message& msg) {
    os << "reason=\"" << (msg.fields.reason.get_trimmed().has_value() ? msg.fields.reason.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const missed_message_request_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggatewayrecovery::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",last_msg_seq_num=" << msg.fields.last_msg_seq_num.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const missed_message_request_ack_message& msg) {
    os << "missed_message_request_ack_response_type=\"" << ntgi_nativetradinggatewayrecovery::missed_message_request_ack_response_type::to_string(msg.fields.missed_message_request_ack_response_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const missed_message_report_message& msg) {
    os << "missed_message_report_response_type=\"" << ntgi_nativetradinggatewayrecovery::missed_message_report_response_type::to_string(msg.fields.missed_message_report_response_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const reject_message& msg) {
    os << "reject_code=\"" << ntgi_nativetradinggatewayrecovery::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",reject_reason=\"" << (msg.fields.reject_reason.get_trimmed().has_value() ? msg.fields.reject_reason.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rejected_message_type=\"" << msg.fields.rejected_message_type.get().value() << '"'
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const system_status_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggatewayrecovery::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",app_status=\"" << ntgi_nativetradinggatewayrecovery::app_status::to_string(msg.fields.app_status.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const execution_report_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggatewayrecovery::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",sequence_no=" << msg.fields.sequence_no.get().value()
       << ",execution_id=\"" << (msg.fields.execution_id.get_trimmed().has_value() ? msg.fields.execution_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",exec_type=\"" << ntgi_nativetradinggatewayrecovery::exec_type::to_string(msg.fields.exec_type.get().value()) << '"'
       << ",execution_report_ref_id=\"" << (msg.fields.execution_report_ref_id.get_trimmed().has_value() ? msg.fields.execution_report_ref_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",execution_report_order_status=\"" << ntgi_nativetradinggatewayrecovery::execution_report_order_status::to_string(msg.fields.execution_report_order_status.get().value()) << '"'
       << ",order_reject_code=" << msg.fields.order_reject_code.get().value()
       << ",executed_price=" << msg.fields.executed_price.get().value()
       << ",executed_qty=" << msg.fields.executed_qty.get().value()
       << ",leaves_qty=" << msg.fields.leaves_qty.get().value()
       << ",waiver_flags_post_trade_flags=" << static_cast<unsigned>(msg.fields.waiver_flags_post_trade_flags.get().value())
       << ",display_qty=" << msg.fields.display_qty.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",restatement_reason=" << static_cast<unsigned>(msg.fields.restatement_reason.get().value())
       << ",execution_report_pegged_exec_inst=\"" << ntgi_nativetradinggatewayrecovery::execution_report_pegged_exec_inst::to_string(msg.fields.execution_report_pegged_exec_inst.get().value()) << '"'
       << ",side=\"" << ntgi_nativetradinggatewayrecovery::side::to_string(msg.fields.side.get().value()) << '"'
       << ",owner_type=\"" << ntgi_nativetradinggatewayrecovery::owner_type::to_string(msg.fields.owner_type.get().value()) << '"'
       << ",counterparty=\"" << (msg.fields.counterparty.get_trimmed().has_value() ? msg.fields.counterparty.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trade_liquidity_indicator=\"" << ntgi_nativetradinggatewayrecovery::trade_liquidity_indicator::to_string(msg.fields.trade_liquidity_indicator.get().value()) << '"'
       << ",trade_match_id=" << msg.fields.trade_match_id.get().value()
       << ",transact_time.seconds=" << msg.fields.transact_time.seconds.get().value()
       << ",transact_time.nanoseconds=" << msg.fields.transact_time.nanoseconds.get().value()
       << ",last_market=\"" << ntgi_nativetradinggatewayrecovery::last_market::to_string(msg.fields.last_market.get().value()) << '"'
       << ",type_of_trade=\"" << ntgi_nativetradinggatewayrecovery::type_of_trade::to_string(msg.fields.type_of_trade.get().value()) << '"'
       << ",capacity=\"" << ntgi_nativetradinggatewayrecovery::capacity::to_string(msg.fields.capacity.get().value()) << '"'
       << ",public_order_id=\"" << (msg.fields.public_order_id.get_trimmed().has_value() ? msg.fields.public_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",minimum_quantity=" << msg.fields.minimum_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_mass_cancel_report_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggatewayrecovery::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",sequence_no=" << msg.fields.sequence_no.get().value()
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",mass_cancel_response=\"" << ntgi_nativetradinggatewayrecovery::mass_cancel_response::to_string(msg.fields.mass_cancel_response.get().value()) << '"'
       << ",mass_cancel_reject_reason=" << msg.fields.mass_cancel_reject_reason.get().value()
       << ",transact_time.seconds=" << msg.fields.transact_time.seconds.get().value()
       << ",transact_time.nanoseconds=" << msg.fields.transact_time.nanoseconds.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quote_request_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",quote_req_id=\"" << (msg.fields.quote_req_id.get_trimmed().has_value() ? msg.fields.quote_req_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_book=\"" << ntgi_nativetradinggatewayrecovery::order_book::to_string(msg.fields.order_book.get().value()) << '"'
       << ",private_quote=\"" << ntgi_nativetradinggatewayrecovery::private_quote::to_string(msg.fields.private_quote.get().value()) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",side=\"" << ntgi_nativetradinggatewayrecovery::side::to_string(msg.fields.side.get().value()) << '"'
       << ",order_quantity=" << msg.fields.order_quantity.get().value()
       << ",expire_time=" << (msg.fields.expire_time.get().has_value() ? std::to_string(msg.fields.expire_time.get().value()) : std::string_view("null"))
       << ",market_makers=\"" << (msg.fields.market_makers.get_trimmed().has_value() ? msg.fields.market_makers.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contra_trader=\"" << (msg.fields.contra_trader.get_trimmed().has_value() ? msg.fields.contra_trader.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contra_firm=\"" << (msg.fields.contra_firm.get_trimmed().has_value() ? msg.fields.contra_firm.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",client_id=\"" << ntgi_nativetradinggatewayrecovery::client_id::to_string(msg.fields.client_id.get().value()) << '"'
       << ",investment_decision_maker=\"" << ntgi_nativetradinggatewayrecovery::investment_decision_maker::to_string(msg.fields.investment_decision_maker.get().value()) << '"'
       << ",executing_trader=\"" << ntgi_nativetradinggatewayrecovery::executing_trader::to_string(msg.fields.executing_trader.get().value()) << '"'
       << ",mi_fid_flags=" << static_cast<unsigned>(msg.fields.mi_fid_flags.get().value())
       << ",party_role_qualifiers=" << static_cast<unsigned>(msg.fields.party_role_qualifiers.get().value())
       << ",quote_request_type=\"" << ntgi_nativetradinggatewayrecovery::quote_request_type::to_string(msg.fields.quote_request_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",rfq_execution_delay=" << static_cast<unsigned>(msg.fields.rfq_execution_delay.get().value())
       << ",rfq_min_quotes=" << static_cast<unsigned>(msg.fields.rfq_min_quotes.get().value())
       << ",account_type=\"" << ntgi_nativetradinggatewayrecovery::account_type::to_string(msg.fields.account_type.get().value()) << '"'
       << ",order_capacity=\"" << ntgi_nativetradinggatewayrecovery::order_capacity::to_string(msg.fields.order_capacity.get().value()) << '"'
       << ",rfq_disclose_side=\"" << ntgi_nativetradinggatewayrecovery::rfq_disclose_side::to_string(msg.fields.rfq_disclose_side.get().value()) << '"'
       << ",expire_time_milliseconds=" << msg.fields.expire_time_milliseconds.get().value()
       << ",auto_rfq_exec_strategy=\"" << ntgi_nativetradinggatewayrecovery::auto_rfq_exec_strategy::to_string(msg.fields.auto_rfq_exec_strategy.get().value()) << '"'
       << ",num_of_competitors=" << static_cast<unsigned>(msg.fields.num_of_competitors.get().value())
       << ",market_maker_rank=" << static_cast<unsigned>(msg.fields.market_maker_rank.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quote_status_report_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",quote_msg_id=\"" << (msg.fields.quote_msg_id.get_trimmed().has_value() ? msg.fields.quote_msg_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",quote_req_id=\"" << (msg.fields.quote_req_id.get_trimmed().has_value() ? msg.fields.quote_req_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",quote_status=\"" << ntgi_nativetradinggatewayrecovery::quote_status::to_string(msg.fields.quote_status.get().value()) << '"'
       << ",reject_code=\"" << ntgi_nativetradinggatewayrecovery::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",order_book=\"" << ntgi_nativetradinggatewayrecovery::order_book::to_string(msg.fields.order_book.get().value()) << '"'
       << ",market_makers=\"" << (msg.fields.market_makers.get_trimmed().has_value() ? msg.fields.market_makers.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",expire_time=" << (msg.fields.expire_time.get().has_value() ? std::to_string(msg.fields.expire_time.get().value()) : std::string_view("null"))
       << ",bid_id=\"" << (msg.fields.bid_id.get_trimmed().has_value() ? msg.fields.bid_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",offer_id=\"" << (msg.fields.offer_id.get_trimmed().has_value() ? msg.fields.offer_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",expire_time_milliseconds=" << msg.fields.expire_time_milliseconds.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quote_request_reject_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",quote_req_id=\"" << (msg.fields.quote_req_id.get_trimmed().has_value() ? msg.fields.quote_req_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",reject_code=\"" << ntgi_nativetradinggatewayrecovery::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",order_book=\"" << ntgi_nativetradinggatewayrecovery::order_book::to_string(msg.fields.order_book.get().value()) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",side=\"" << ntgi_nativetradinggatewayrecovery::side::to_string(msg.fields.side.get().value()) << '"'
       << ",order_quantity=" << msg.fields.order_quantity.get().value()
       << ",market_makers=\"" << (msg.fields.market_makers.get_trimmed().has_value() ? msg.fields.market_makers.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contra_trader=\"" << (msg.fields.contra_trader.get_trimmed().has_value() ? msg.fields.contra_trader.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const rfq_quote_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",quote_msg_id=\"" << (msg.fields.quote_msg_id.get_trimmed().has_value() ? msg.fields.quote_msg_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",bid_price=" << msg.fields.bid_price.get().value()
       << ",bid_quantity=" << msg.fields.bid_quantity.get().value()
       << ",offer_price=" << msg.fields.offer_price.get().value()
       << ",offer_quantity=" << msg.fields.offer_quantity.get().value()
       << ",auto_cancel=\"" << ntgi_nativetradinggatewayrecovery::auto_cancel::to_string(msg.fields.auto_cancel.get().value()) << '"'
       << ",market_maker=\"" << (msg.fields.market_maker.get_trimmed().has_value() ? msg.fields.market_maker.get_trimmed().value() : std::string_view("null")) << '"'
       << ",market_maker_firm=\"" << (msg.fields.market_maker_firm.get_trimmed().has_value() ? msg.fields.market_maker_firm.get_trimmed().value() : std::string_view("null")) << '"'
       << ",bid_id=\"" << (msg.fields.bid_id.get_trimmed().has_value() ? msg.fields.bid_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",offer_id=\"" << (msg.fields.offer_id.get_trimmed().has_value() ? msg.fields.offer_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",capacity=\"" << ntgi_nativetradinggatewayrecovery::capacity::to_string(msg.fields.capacity.get().value()) << '"'
       << ",clearing_account=\"" << ntgi_nativetradinggatewayrecovery::clearing_account::to_string(msg.fields.clearing_account.get().value()) << '"'
       << ",client_id=\"" << ntgi_nativetradinggatewayrecovery::client_id::to_string(msg.fields.client_id.get().value()) << '"'
       << ",investment_decision_maker=\"" << ntgi_nativetradinggatewayrecovery::investment_decision_maker::to_string(msg.fields.investment_decision_maker.get().value()) << '"'
       << ",executing_trader=\"" << ntgi_nativetradinggatewayrecovery::executing_trader::to_string(msg.fields.executing_trader.get().value()) << '"'
       << ",mi_fid_flags=" << static_cast<unsigned>(msg.fields.mi_fid_flags.get().value())
       << ",party_role_qualifiers=" << static_cast<unsigned>(msg.fields.party_role_qualifiers.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quote_ack_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",quote_msg_id=\"" << (msg.fields.quote_msg_id.get_trimmed().has_value() ? msg.fields.quote_msg_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",bid_id=\"" << (msg.fields.bid_id.get_trimmed().has_value() ? msg.fields.bid_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",offer_id=\"" << (msg.fields.offer_id.get_trimmed().has_value() ? msg.fields.offer_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",quote_ack_status=\"" << ntgi_nativetradinggatewayrecovery::quote_ack_status::to_string(msg.fields.quote_ack_status.get().value()) << '"'
       << ",reject_code=\"" << ntgi_nativetradinggatewayrecovery::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",order_book=\"" << ntgi_nativetradinggatewayrecovery::order_book::to_string(msg.fields.order_book.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quote_response_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",quote_msg_id=\"" << (msg.fields.quote_msg_id.get_trimmed().has_value() ? msg.fields.quote_msg_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",quote_resp_type=\"" << ntgi_nativetradinggatewayrecovery::quote_resp_type::to_string(msg.fields.quote_resp_type.get().value()) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",side=\"" << ntgi_nativetradinggatewayrecovery::side::to_string(msg.fields.side.get().value()) << '"'
       << ",order_quantity=" << msg.fields.order_quantity.get().value()
       << ",limit_price=" << msg.fields.limit_price.get().value()
       << ",order_book=\"" << ntgi_nativetradinggatewayrecovery::order_book::to_string(msg.fields.order_book.get().value()) << '"'
       << ",bid_id=\"" << (msg.fields.bid_id.get_trimmed().has_value() ? msg.fields.bid_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",offer_id=\"" << (msg.fields.offer_id.get_trimmed().has_value() ? msg.fields.offer_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",capacity=\"" << ntgi_nativetradinggatewayrecovery::capacity::to_string(msg.fields.capacity.get().value()) << '"'
       << ",clearing_account=\"" << ntgi_nativetradinggatewayrecovery::clearing_account::to_string(msg.fields.clearing_account.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const rfq_execution_report_message& msg) {
    os << "partition_id=" << static_cast<unsigned>(msg.fields.partition_id.get().value())
       << ",sequence_number=" << msg.fields.sequence_number.get().value()
       << ",execution_id=\"" << (msg.fields.execution_id.get_trimmed().has_value() ? msg.fields.execution_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",execution_type=\"" << ntgi_nativetradinggatewayrecovery::execution_type::to_string(msg.fields.execution_type.get().value()) << '"'
       << ",trade_match_id=" << msg.fields.trade_match_id.get().value()
       << ",side=\"" << ntgi_nativetradinggatewayrecovery::side::to_string(msg.fields.side.get().value()) << '"'
       << ",executed_quantity=" << msg.fields.executed_quantity.get().value()
       << ",executed_price=" << msg.fields.executed_price.get().value()
       << ",transact_time.seconds=" << msg.fields.transact_time.seconds.get().value()
       << ",transact_time.nanoseconds=" << msg.fields.transact_time.nanoseconds.get().value()
       << ",rfq_execution_report_order_status=\"" << ntgi_nativetradinggatewayrecovery::rfq_execution_report_order_status::to_string(msg.fields.rfq_execution_report_order_status.get().value()) << '"'
       << ",leaves_quantity=" << msg.fields.leaves_quantity.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",contra_firm=\"" << (msg.fields.contra_firm.get_trimmed().has_value() ? msg.fields.contra_firm.get_trimmed().value() : std::string_view("null")) << '"'
       << ",capacity=\"" << ntgi_nativetradinggatewayrecovery::capacity::to_string(msg.fields.capacity.get().value()) << '"'
       << ",clearing_account=\"" << ntgi_nativetradinggatewayrecovery::clearing_account::to_string(msg.fields.clearing_account.get().value()) << '"'
       << ",waiver_flags=" << static_cast<unsigned>(msg.fields.waiver_flags.get().value())
       << ",execution_report_ref_id=\"" << (msg.fields.execution_report_ref_id.get_trimmed().has_value() ? msg.fields.execution_report_ref_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contra_order_book=\"" << ntgi_nativetradinggatewayrecovery::contra_order_book::to_string(msg.fields.contra_order_book.get().value()) << '"'
       << ",avg_px=" << msg.fields.avg_px.get().value()
       << ",last_market=\"" << ntgi_nativetradinggatewayrecovery::last_market::to_string(msg.fields.last_market.get().value()) << '"'
       ;
    return os;
}

}
