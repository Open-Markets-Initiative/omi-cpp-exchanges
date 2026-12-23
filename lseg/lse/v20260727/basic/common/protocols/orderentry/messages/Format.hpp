#pragma once

#include <ostream>
#include <string_view>

#include "session/LogonMessage.hpp"
#include "session/LogonReplyMessage.hpp"
#include "session/LogoutMessage.hpp"
#include "session/RejectMessage.hpp"
#include "application/NewOrderMessage.hpp"
#include "application/OrderCancelReplaceRequestMessage.hpp"
#include "application/OrderCancelRequestMessage.hpp"
#include "application/ExecutionReportMessage.hpp"
#include "application/OrderCancelRejectMessage.hpp"
#include "application/BusinessRejectMessage.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/TransactTime.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

namespace ntgi_nativetradinggateway = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "start_of_message=" << static_cast<int>(value.start_of_message.get().value())
       << ",message_length=" << value.message_length.get().value()
       << ",message_type=\"" << ntgi_nativetradinggateway::message_type::to_string(value.message_type.get().value()) << '"'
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
    os << "reject_code=\"" << ntgi_nativetradinggateway::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",password_expiry_day_count=\"" << (msg.fields.password_expiry_day_count.get_trimmed().has_value() ? msg.fields.password_expiry_day_count.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const logout_message& msg) {
    os << "reason=\"" << (msg.fields.reason.get_trimmed().has_value() ? msg.fields.reason.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const reject_message& msg) {
    os << "reject_code=\"" << ntgi_nativetradinggateway::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",reject_reason=\"" << (msg.fields.reject_reason.get_trimmed().has_value() ? msg.fields.reject_reason.get_trimmed().value() : std::string_view("null")) << '"'
       << ",rejected_message_type=\"" << msg.fields.rejected_message_type.get().value() << '"'
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const new_order_message& msg) {
    os << "client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trader_id=\"" << (msg.fields.trader_id.get_trimmed().has_value() ? msg.fields.trader_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",account=\"" << (msg.fields.account.get_trimmed().has_value() ? msg.fields.account.get_trimmed().value() : std::string_view("null")) << '"'
       << ",clearing_account=\"" << ntgi_nativetradinggateway::clearing_account::to_string(msg.fields.clearing_account.get().value()) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",mi_fid_flags=" << static_cast<unsigned>(msg.fields.mi_fid_flags.get().value())
       << ",party_role_qualifiers=" << static_cast<unsigned>(msg.fields.party_role_qualifiers.get().value())
       << ",order_type=\"" << ntgi_nativetradinggateway::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",tif=\"" << ntgi_nativetradinggateway::tif::to_string(msg.fields.tif.get().value()) << '"'
       << ",expire_date_time=" << msg.fields.expire_date_time.get().value()
       << ",side=\"" << ntgi_nativetradinggateway::side::to_string(msg.fields.side.get().value()) << '"'
       << ",order_qty=" << msg.fields.order_qty.get().value()
       << ",display_qty=" << msg.fields.display_qty.get().value()
       << ",limit_price=" << msg.fields.limit_price.get().value()
       << ",capacity=\"" << ntgi_nativetradinggateway::capacity::to_string(msg.fields.capacity.get().value()) << '"'
       << ",auto_cancel=\"" << ntgi_nativetradinggateway::auto_cancel::to_string(msg.fields.auto_cancel.get().value()) << '"'
       << ",new_order_order_sub_type=\"" << ntgi_nativetradinggateway::new_order_order_sub_type::to_string(msg.fields.new_order_order_sub_type.get().value()) << '"'
       << ",anonymity=\"" << ntgi_nativetradinggateway::anonymity::to_string(msg.fields.anonymity.get().value()) << '"'
       << ",stop_price=" << msg.fields.stop_price.get().value()
       << ",passive_only_order=\"" << ntgi_nativetradinggateway::passive_only_order::to_string(msg.fields.passive_only_order.get().value()) << '"'
       << ",client_id=\"" << ntgi_nativetradinggateway::client_id::to_string(msg.fields.client_id.get().value()) << '"'
       << ",investment_decision_maker=\"" << ntgi_nativetradinggateway::investment_decision_maker::to_string(msg.fields.investment_decision_maker.get().value()) << '"'
       << ",group_id=" << static_cast<unsigned>(msg.fields.group_id.get().value())
       << ",minimum_quantity=" << msg.fields.minimum_quantity.get().value()
       << ",executing_trader=\"" << ntgi_nativetradinggateway::executing_trader::to_string(msg.fields.executing_trader.get().value()) << '"'
       << ",offset=" << msg.fields.offset.get().value()
       << ",new_order_pegged_exec_inst=\"" << ntgi_nativetradinggateway::new_order_pegged_exec_inst::to_string(msg.fields.new_order_pegged_exec_inst.get().value()) << '"'
       << ",owner_type=\"" << ntgi_nativetradinggateway::owner_type::to_string(msg.fields.owner_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancel_replace_request_message& msg) {
    os << "client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",original_client_order_id=\"" << (msg.fields.original_client_order_id.get_trimmed().has_value() ? msg.fields.original_client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",group_id=" << static_cast<unsigned>(msg.fields.group_id.get().value())
       << ",expire_date_time=" << msg.fields.expire_date_time.get().value()
       << ",order_qty=" << msg.fields.order_qty.get().value()
       << ",display_qty=" << msg.fields.display_qty.get().value()
       << ",limit_price=" << msg.fields.limit_price.get().value()
       << ",account=\"" << (msg.fields.account.get_trimmed().has_value() ? msg.fields.account.get_trimmed().value() : std::string_view("null")) << '"'
       << ",side=\"" << ntgi_nativetradinggateway::side::to_string(msg.fields.side.get().value()) << '"'
       << ",stop_price=" << msg.fields.stop_price.get().value()
       << ",passive_only_order=\"" << ntgi_nativetradinggateway::passive_only_order::to_string(msg.fields.passive_only_order.get().value()) << '"'
       << ",offset=" << msg.fields.offset.get().value()
       << ",minimum_quantity=" << msg.fields.minimum_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancel_request_message& msg) {
    os << "client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",original_client_order_id=\"" << (msg.fields.original_client_order_id.get_trimmed().has_value() ? msg.fields.original_client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",side=\"" << ntgi_nativetradinggateway::side::to_string(msg.fields.side.get().value()) << '"'
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const execution_report_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggateway::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",sequence_no=" << msg.fields.sequence_no.get().value()
       << ",execution_id=\"" << (msg.fields.execution_id.get_trimmed().has_value() ? msg.fields.execution_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",exec_type=\"" << ntgi_nativetradinggateway::exec_type::to_string(msg.fields.exec_type.get().value()) << '"'
       << ",execution_report_ref_id=\"" << (msg.fields.execution_report_ref_id.get_trimmed().has_value() ? msg.fields.execution_report_ref_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",execution_report_order_status=\"" << ntgi_nativetradinggateway::execution_report_order_status::to_string(msg.fields.execution_report_order_status.get().value()) << '"'
       << ",order_reject_code=" << msg.fields.order_reject_code.get().value()
       << ",executed_price=" << msg.fields.executed_price.get().value()
       << ",executed_qty=" << msg.fields.executed_qty.get().value()
       << ",leaves_qty=" << msg.fields.leaves_qty.get().value()
       << ",waiver_flags_post_trade_flags=" << static_cast<unsigned>(msg.fields.waiver_flags_post_trade_flags.get().value())
       << ",display_qty=" << msg.fields.display_qty.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",restatement_reason=" << static_cast<unsigned>(msg.fields.restatement_reason.get().value())
       << ",execution_report_pegged_exec_inst=\"" << ntgi_nativetradinggateway::execution_report_pegged_exec_inst::to_string(msg.fields.execution_report_pegged_exec_inst.get().value()) << '"'
       << ",side=\"" << ntgi_nativetradinggateway::side::to_string(msg.fields.side.get().value()) << '"'
       << ",owner_type=\"" << ntgi_nativetradinggateway::owner_type::to_string(msg.fields.owner_type.get().value()) << '"'
       << ",counterparty=\"" << (msg.fields.counterparty.get_trimmed().has_value() ? msg.fields.counterparty.get_trimmed().value() : std::string_view("null")) << '"'
       << ",trade_liquidity_indicator=\"" << ntgi_nativetradinggateway::trade_liquidity_indicator::to_string(msg.fields.trade_liquidity_indicator.get().value()) << '"'
       << ",trade_match_id=" << msg.fields.trade_match_id.get().value()
       << ",transact_time.seconds=" << msg.fields.transact_time.seconds.get().value()
       << ",transact_time.nanoseconds=" << msg.fields.transact_time.nanoseconds.get().value()
       << ",last_market=\"" << ntgi_nativetradinggateway::last_market::to_string(msg.fields.last_market.get().value()) << '"'
       << ",type_of_trade=\"" << ntgi_nativetradinggateway::type_of_trade::to_string(msg.fields.type_of_trade.get().value()) << '"'
       << ",capacity=\"" << ntgi_nativetradinggateway::capacity::to_string(msg.fields.capacity.get().value()) << '"'
       << ",public_order_id=\"" << (msg.fields.public_order_id.get_trimmed().has_value() ? msg.fields.public_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",minimum_quantity=" << msg.fields.minimum_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancel_reject_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggateway::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",sequence_no=" << msg.fields.sequence_no.get().value()
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",cancel_reject_reason=" << msg.fields.cancel_reject_reason.get().value()
       << ",transact_time.seconds=" << msg.fields.transact_time.seconds.get().value()
       << ",transact_time.nanoseconds=" << msg.fields.transact_time.nanoseconds.get().value()
       << ",rfq_id=\"" << (msg.fields.rfq_id.get_trimmed().has_value() ? msg.fields.rfq_id.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const business_reject_message& msg) {
    os << "app_id=\"" << ntgi_nativetradinggateway::app_id::to_string(msg.fields.app_id.get().value()) << '"'
       << ",sequence_no=" << msg.fields.sequence_no.get().value()
       << ",reject_code=\"" << ntgi_nativetradinggateway::reject_code::to_string(msg.fields.reject_code.get().value()) << '"'
       << ",client_order_id=\"" << (msg.fields.client_order_id.get_trimmed().has_value() ? msg.fields.client_order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_id=\"" << (msg.fields.order_id.get_trimmed().has_value() ? msg.fields.order_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",transact_time.seconds=" << msg.fields.transact_time.seconds.get().value()
       << ",transact_time.nanoseconds=" << msg.fields.transact_time.nanoseconds.get().value()
       ;
    return os;
}

}
