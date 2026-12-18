#pragma once

#include <ostream>
#include <string_view>

#include "application/SignOnRequestInMessage.hpp"
#include "application/SystemInformationInMessage.hpp"
#include "application/GatewayRouterRequestMessage.hpp"
#include "application/UpdateLocalDatabaseInMessage.hpp"
#include "application/DownloadRequestMessage.hpp"
#include "application/OrderEntryRequestMessage.hpp"
#include "application/OrderModificationRequestMessage.hpp"
#include "application/OrderCancellationRequestMessage.hpp"
#include "application/KillSwitchRequestMessage.hpp"
#include "application/PriceModificationMessage.hpp"
#include "application/TradeInquiryMessage.hpp"
#include "application/SpreadOrderEntryMessage.hpp"
#include "application/SecureBoxRegistrationRequestInMessage.hpp"
#include "application/BoxSignOnRequestInMessage.hpp"
#include "application/BoxSignOffMessage.hpp"
#include "application/BranchOrderValueLimitUpdateMessage.hpp"
#include "application/UserOrderValueLimitUpdateMessage.hpp"
#include "application/NormalOrderLimitUpdateMessage.hpp"
#include "application/ResetUserPasswordMessage.hpp"
#include "application/CollateralUserStatusChangeRequestMessage.hpp"
#include "application/UserTradeModifyCancelStatusChangeRequestMessage.hpp"
#include "application/UserAddressUnlockRequestMessage.hpp"
#include "application/ExchangePortfolioRequestMessage.hpp"
#include "application/BoardLotInTrimmedMessage.hpp"
#include "application/OrderModifyCancelTrimmedMessage.hpp"
#include "application/OrderConfirmationTrimmedMessage.hpp"
#include "application/TradeConfirmationTrimmedMessage.hpp"
#include "application/QuickAcknowledgementMessage.hpp"
#include "application/SignOnRequestOutMessage.hpp"
#include "application/SignOffRequestOutMessage.hpp"
#include "application/SystemInformationOutMessage.hpp"
#include "application/GatewayRouterResponseMessage.hpp"
#include "application/UpdateLocalDatabaseHeaderMessage.hpp"
#include "application/UpdateLocalDatabaseTrailerMessage.hpp"
#include "application/UpdateLocalDatabaseDataMessage.hpp"
#include "application/SecurityMasterChangeMessage.hpp"
#include "application/ParticipantMasterChangeMessage.hpp"
#include "application/SecurityStatusChangeMessage.hpp"
#include "application/InstrumentMasterChangeMessage.hpp"
#include "application/MessageRecordMessage.hpp"
#include "application/BroadcastJournalVctMessage.hpp"
#include "application/OrderConfirmationMessage.hpp"
#include "application/OrderModificationConfirmationMessage.hpp"
#include "application/OrderResponseMessage.hpp"
#include "application/SpreadOrderResponseMessage.hpp"
#include "application/TradeConfirmationMessage.hpp"
#include "application/UserOrderLimitUpdateMessage.hpp"
#include "application/DealerLimitUpdateMessage.hpp"
#include "application/SpreadOrderLimitUpdateMessage.hpp"
#include "application/ControlMessageToTraderMessage.hpp"
#include "application/MarketStatisticsReportMessage.hpp"
#include "application/EnhancedMarketStatisticsReportMessage.hpp"
#include "application/MarketIndexReportMessage.hpp"
#include "application/IndustryIndexReportMessage.hpp"
#include "application/SectorIndexReportMessage.hpp"
#include "application/SpreadBhavcopyMessage.hpp"
#include "application/GlobalIndicesMessage.hpp"
#include "application/GlobalContractsMessage.hpp"
#include "application/BoxSignOnRequestOutMessage.hpp"
#include "application/ContingencyBroadcastMessage.hpp"
#include "application/CollateralUserStatusChangeResponseMessage.hpp"
#include "application/UserTradeModifyCancelStatusChangeResponseMessage.hpp"
#include "application/UserAddressUnlockConfirmMessage.hpp"
#include "application/UserAddressUnlockApproveMessage.hpp"
#include "application/GiveupConfirmationMessage.hpp"
#include "application/OrderCancellationConfirmationMessage.hpp"
#include "application/ExchangePortfolioResponseMessage.hpp"
#include "application/ErrorResponseMessage.hpp"
#include "application/BranchOrderValueLimitUpdateResponseMessage.hpp"
#include "application/ResetUserPasswordResponseMessage.hpp"
#include "application/InvalidMessageLengthResponseMessage.hpp"
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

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

inline std::ostream& operator<<(std::ostream& os, const system_information_in_message& msg) {
    os << "last_update_portfolio_t_ime=" << msg.fields.last_update_portfolio_t_ime.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const gateway_router_request_message& msg) {
    os << "box_id=" << msg.fields.box_id.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const update_local_database_in_message& msg) {
    os << "last_update_security_time=" << msg.fields.last_update_security_time.get().value()
       << ",last_update_participant_time=" << msg.fields.last_update_participant_time.get().value()
       << ",last_update_instrument_time=" << msg.fields.last_update_instrument_time.get().value()
       << ",last_update_index_time=" << msg.fields.last_update_index_time.get().value()
       << ",request_for_open_orders=\"" << msg.fields.request_for_open_orders.get().value() << '"'
       << ",st_market_status.market_status_normal=\"" << nnfdirect_orderentry::market_status_normal::to_string(msg.fields.st_market_status.market_status_normal.get().value()) << '"'
       << ",st_market_status.market_status_oddlot=\"" << nnfdirect_orderentry::market_status_oddlot::to_string(msg.fields.st_market_status.market_status_oddlot.get().value()) << '"'
       << ",st_market_status.market_status_spot=\"" << nnfdirect_orderentry::market_status_spot::to_string(msg.fields.st_market_status.market_status_spot.get().value()) << '"'
       << ",st_market_status.market_status_auction=\"" << nnfdirect_orderentry::market_status_auction::to_string(msg.fields.st_market_status.market_status_auction.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_normal=\"" << nnfdirect_orderentry::ex_market_status_normal::to_string(msg.fields.st_ex_market_status.ex_market_status_normal.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_oddlot=\"" << nnfdirect_orderentry::ex_market_status_oddlot::to_string(msg.fields.st_ex_market_status.ex_market_status_oddlot.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_spot=\"" << nnfdirect_orderentry::ex_market_status_spot::to_string(msg.fields.st_ex_market_status.ex_market_status_spot.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_auction=\"" << nnfdirect_orderentry::ex_market_status_auction::to_string(msg.fields.st_ex_market_status.ex_market_status_auction.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_normal=\"" << nnfdirect_orderentry::pl_market_status_normal::to_string(msg.fields.st_pl_market_status.pl_market_status_normal.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_oddlot=\"" << nnfdirect_orderentry::pl_market_status_oddlot::to_string(msg.fields.st_pl_market_status.pl_market_status_oddlot.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_spot=\"" << nnfdirect_orderentry::pl_market_status_spot::to_string(msg.fields.st_pl_market_status.pl_market_status_spot.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_auction=\"" << nnfdirect_orderentry::pl_market_status_auction::to_string(msg.fields.st_pl_market_status.pl_market_status_auction.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const download_request_message& msg) {
    os << "sequence_number=" << msg.fields.sequence_number.get().value()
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

inline std::ostream& operator<<(std::ostream& os, const kill_switch_request_message& msg) {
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

inline std::ostream& operator<<(std::ostream& os, const price_modification_message& msg) {
    os << "token_no=" << msg.fields.token_no.get().value()
       << ",trader_id=" << msg.fields.trader_id.get().value()
       << ",order_number=" << msg.fields.order_number.get().value()
       << ",buy_sell=\"" << nnfdirect_orderentry::buy_sell::to_string(msg.fields.buy_sell.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",volume=" << msg.fields.volume.get().value()
       << ",last_modified=" << msg.fields.last_modified.get().value()
       << ",reference=\"" << msg.fields.reference.get_trimmed().value() << '"'
       << ",last_activity_reference=" << msg.fields.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_inquiry_message& msg) {
    os << "token_no=" << msg.fields.token_no.get().value()
       << ",contract_desc.instrument_name=\"" << msg.fields.contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",contract_desc.symbol=\"" << msg.fields.contract_desc.symbol.get_trimmed().value() << '"'
       << ",contract_desc.expiry_date=" << msg.fields.contract_desc.expiry_date.get().value()
       << ",contract_desc.strike_price=" << msg.fields.contract_desc.strike_price.get().value()
       << ",contract_desc.option_type=\"" << (msg.fields.contract_desc.option_type.get_trimmed().has_value() ? msg.fields.contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contract_desc.ca_level=" << msg.fields.contract_desc.ca_level.get().value()
       << ",fill_number=" << msg.fields.fill_number.get().value()
       << ",fill_quantity=" << msg.fields.fill_quantity.get().value()
       << ",fill_price=" << msg.fields.fill_price.get().value()
       << ",mkt_type=\"" << nnfdirect_orderentry::mkt_type::to_string(msg.fields.mkt_type.get().value()) << '"'
       << ",buy_open_close=\"" << msg.fields.buy_open_close.get().value() << '"'
       << ",buy_broker_id=\"" << msg.fields.buy_broker_id.get_trimmed().value() << '"'
       << ",sell_broker_id=\"" << msg.fields.sell_broker_id.get_trimmed().value() << '"'
       << ",trader_id=" << msg.fields.trader_id.get().value()
       << ",requested_by=\"" << msg.fields.requested_by.get().value() << '"'
       << ",sell_open_close=\"" << msg.fields.sell_open_close.get().value() << '"'
       << ",buy_account_number=\"" << msg.fields.buy_account_number.get_trimmed().value() << '"'
       << ",sell_account_number=\"" << msg.fields.sell_account_number.get_trimmed().value() << '"'
       << ",buy_pan=\"" << msg.fields.buy_pan.get_trimmed().value() << '"'
       << ",sell_pan=\"" << msg.fields.sell_pan.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const spread_order_entry_message& msg) {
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

inline std::ostream& operator<<(std::ostream& os, const secure_box_registration_request_in_message& msg) {
    os << "box_id=" << msg.fields.box_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const box_sign_on_request_in_message& msg) {
    os << "box_id=" << msg.fields.box_id.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",session_key=\"" << msg.fields.session_key.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const box_sign_off_message& msg) {
    os << "box_id=" << msg.fields.box_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const branch_order_value_limit_update_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",branch_limits[0].branch_buy_value_limit=" << msg.fields.branch_limits[0].branch_buy_value_limit.get().value()
       << ",branch_limits[1].branch_buy_value_limit=" << msg.fields.branch_limits[1].branch_buy_value_limit.get().value()
       << ",branch_limits[0].branch_sell_value_limit=" << msg.fields.branch_limits[0].branch_sell_value_limit.get().value()
       << ",branch_limits[1].branch_sell_value_limit=" << msg.fields.branch_limits[1].branch_sell_value_limit.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const user_order_value_limit_update_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",user_id=" << msg.fields.user_id.get().value()
       << ",user_limits[0].user_order_buy_value_limit=" << msg.fields.user_limits[0].user_order_buy_value_limit.get().value()
       << ",user_limits[1].user_order_buy_value_limit=" << msg.fields.user_limits[1].user_order_buy_value_limit.get().value()
       << ",user_limits[0].user_order_sell_value_limit=" << msg.fields.user_limits[0].user_order_sell_value_limit.get().value()
       << ",user_limits[1].user_order_sell_value_limit=" << msg.fields.user_limits[1].user_order_sell_value_limit.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const normal_order_limit_update_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",user_id=" << msg.fields.user_id.get().value()
       << ",order_qty_limit=" << msg.fields.order_qty_limit.get().value()
       << ",order_val_limit=" << msg.fields.order_val_limit.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const reset_user_password_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const collateral_user_status_change_request_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",col_user_bit=\"" << msg.fields.col_user_bit.get().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const user_trade_modify_cancel_status_change_request_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",trd_mod_cxl_bit=\"" << msg.fields.trd_mod_cxl_bit.get().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const user_address_unlock_request_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const exchange_portfolio_request_message& msg) {
    os << "last_update_dt_time=" << msg.fields.last_update_dt_time.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const board_lot_in_trimmed_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",reason_code=\"" << (msg.fields.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",token_no=" << msg.fields.token_no.get().value()
       << ",contract_desc_tr.instrument_name=\"" << msg.fields.contract_desc_tr.instrument_name.get_trimmed().value() << '"'
       << ",contract_desc_tr.symbol=\"" << msg.fields.contract_desc_tr.symbol.get_trimmed().value() << '"'
       << ",contract_desc_tr.expiry_date=" << msg.fields.contract_desc_tr.expiry_date.get().value()
       << ",contract_desc_tr.strike_price=" << msg.fields.contract_desc_tr.strike_price.get().value()
       << ",contract_desc_tr.option_type=\"" << (msg.fields.contract_desc_tr.option_type.get_trimmed().has_value() ? msg.fields.contract_desc_tr.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",account_number=\"" << (msg.fields.account_number.get_trimmed().has_value() ? msg.fields.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.book_type.get().value()) << '"'
       << ",buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.buy_sell_indicator.get().value()) << '"'
       << ",disclosed_volume=" << msg.fields.disclosed_volume.get().value()
       << ",volume=" << msg.fields.volume.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",good_till_date.good_till_date_seconds=" << msg.fields.good_till_date.good_till_date_seconds.get().value()
       << ",good_till_date.good_till_days=" << (msg.fields.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",st_order_flags=" << static_cast<unsigned>(msg.fields.st_order_flags.get().value())
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",trader_id=" << msg.fields.trader_id.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",open_close=\"" << msg.fields.open_close.get().value() << '"'
       << ",settlor=\"" << (msg.fields.settlor.get_trimmed().has_value() ? msg.fields.settlor.get_trimmed().value() : std::string_view("null")) << '"'
       << ",pro_client_indicator=" << msg.fields.pro_client_indicator.get().value()
       << ",additional_order_flags=" << static_cast<unsigned>(msg.fields.additional_order_flags.get().value())
       << ",nnf_field=" << msg.fields.nnf_field.get().value()
       << ",pan=\"" << msg.fields.pan.get_trimmed().value() << '"'
       << ",algo_id=" << msg.fields.algo_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_modify_cancel_trimmed_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",modified_cancelled_by=\"" << (msg.fields.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",token_no=" << msg.fields.token_no.get().value()
       << ",contract_desc_tr.instrument_name=\"" << msg.fields.contract_desc_tr.instrument_name.get_trimmed().value() << '"'
       << ",contract_desc_tr.symbol=\"" << msg.fields.contract_desc_tr.symbol.get_trimmed().value() << '"'
       << ",contract_desc_tr.expiry_date=" << msg.fields.contract_desc_tr.expiry_date.get().value()
       << ",contract_desc_tr.strike_price=" << msg.fields.contract_desc_tr.strike_price.get().value()
       << ",contract_desc_tr.option_type=\"" << (msg.fields.contract_desc_tr.option_type.get_trimmed().has_value() ? msg.fields.contract_desc_tr.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",order_number=" << msg.fields.order_number.get().value()
       << ",account_number=\"" << (msg.fields.account_number.get_trimmed().has_value() ? msg.fields.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.book_type.get().value()) << '"'
       << ",buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.buy_sell_indicator.get().value()) << '"'
       << ",disclosed_volume=" << msg.fields.disclosed_volume.get().value()
       << ",disclosed_volume_remaining=" << msg.fields.disclosed_volume_remaining.get().value()
       << ",total_volume_remaining=" << msg.fields.total_volume_remaining.get().value()
       << ",volume=" << msg.fields.volume.get().value()
       << ",volume_filled_today=" << msg.fields.volume_filled_today.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",good_till_date.good_till_date_seconds=" << msg.fields.good_till_date.good_till_date_seconds.get().value()
       << ",good_till_date.good_till_days=" << (msg.fields.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",entry_date_time=" << msg.fields.entry_date_time.get().value()
       << ",last_modified=" << msg.fields.last_modified.get().value()
       << ",st_order_flags=" << static_cast<unsigned>(msg.fields.st_order_flags.get().value())
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",trader_id=" << msg.fields.trader_id.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",open_close=\"" << msg.fields.open_close.get().value() << '"'
       << ",settlor=\"" << (msg.fields.settlor.get_trimmed().has_value() ? msg.fields.settlor.get_trimmed().value() : std::string_view("null")) << '"'
       << ",pro_client_indicator=" << msg.fields.pro_client_indicator.get().value()
       << ",additional_order_flags=" << static_cast<unsigned>(msg.fields.additional_order_flags.get().value())
       << ",nnf_field=" << msg.fields.nnf_field.get().value()
       << ",pan=\"" << msg.fields.pan.get_trimmed().value() << '"'
       << ",algo_id=" << msg.fields.algo_id.get().value()
       << ",last_activity_reference=" << msg.fields.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_confirmation_trimmed_message& msg) {
    os << "log_time=" << (msg.fields.log_time.get().has_value() ? std::to_string(msg.fields.log_time.get().value()) : std::string_view("null"))
       << ",user_id=" << msg.fields.user_id.get().value()
       << ",error_code=\"" << (msg.fields.error_code.get().has_value() ? nnfdirect_orderentry::error_code::to_string(msg.fields.error_code.get().value()) : std::string_view("null")) << '"'
       << ",timestamp_1_long_long=" << msg.fields.timestamp_1_long_long.get().value()
       << ",timestamp_2_char=\"" << msg.fields.timestamp_2_char.get().value() << '"'
       << ",modified_cancelled_by=\"" << (msg.fields.modified_cancelled_by.get().has_value() ? nnfdirect_orderentry::modified_cancelled_by::to_string(msg.fields.modified_cancelled_by.get().value()) : std::string_view("null")) << '"'
       << ",reason_code=\"" << (msg.fields.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",token_no=" << msg.fields.token_no.get().value()
       << ",contract_desc_tr.instrument_name=\"" << msg.fields.contract_desc_tr.instrument_name.get_trimmed().value() << '"'
       << ",contract_desc_tr.symbol=\"" << msg.fields.contract_desc_tr.symbol.get_trimmed().value() << '"'
       << ",contract_desc_tr.expiry_date=" << msg.fields.contract_desc_tr.expiry_date.get().value()
       << ",contract_desc_tr.strike_price=" << msg.fields.contract_desc_tr.strike_price.get().value()
       << ",contract_desc_tr.option_type=\"" << (msg.fields.contract_desc_tr.option_type.get_trimmed().has_value() ? msg.fields.contract_desc_tr.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",closeout_flag=\"" << (msg.fields.closeout_flag.get().has_value() ? std::string(1, msg.fields.closeout_flag.get().value()) : std::string_view("null")) << '"'
       << ",order_number=" << msg.fields.order_number.get().value()
       << ",account_number=\"" << (msg.fields.account_number.get_trimmed().has_value() ? msg.fields.account_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.book_type.get().value()) << '"'
       << ",buy_sell_indicator=\"" << nnfdirect_orderentry::buy_sell_indicator::to_string(msg.fields.buy_sell_indicator.get().value()) << '"'
       << ",disclosed_volume=" << msg.fields.disclosed_volume.get().value()
       << ",disclosed_volume_remaining=" << msg.fields.disclosed_volume_remaining.get().value()
       << ",total_volume_remaining=" << msg.fields.total_volume_remaining.get().value()
       << ",volume=" << msg.fields.volume.get().value()
       << ",volume_filled_today=" << msg.fields.volume_filled_today.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",good_till_date.good_till_date_seconds=" << msg.fields.good_till_date.good_till_date_seconds.get().value()
       << ",good_till_date.good_till_days=" << (msg.fields.good_till_date.good_till_days.get().has_value() ? std::to_string(msg.fields.good_till_date.good_till_days.get().value()) : std::string_view("null"))
       << ",entry_date_time=" << msg.fields.entry_date_time.get().value()
       << ",last_modified=" << msg.fields.last_modified.get().value()
       << ",st_order_flags=" << static_cast<unsigned>(msg.fields.st_order_flags.get().value())
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",trader_id=" << msg.fields.trader_id.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",open_close=\"" << msg.fields.open_close.get().value() << '"'
       << ",settlor=\"" << (msg.fields.settlor.get_trimmed().has_value() ? msg.fields.settlor.get_trimmed().value() : std::string_view("null")) << '"'
       << ",pro_client_indicator=" << msg.fields.pro_client_indicator.get().value()
       << ",additional_order_flags=" << static_cast<unsigned>(msg.fields.additional_order_flags.get().value())
       << ",nnf_field=" << msg.fields.nnf_field.get().value()
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",pan=\"" << msg.fields.pan.get_trimmed().value() << '"'
       << ",algo_id=" << msg.fields.algo_id.get().value()
       << ",last_activity_reference=" << msg.fields.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_confirmation_trimmed_message& msg) {
    os << "log_time=" << (msg.fields.log_time.get().has_value() ? std::to_string(msg.fields.log_time.get().value()) : std::string_view("null"))
       << ",trader_id=" << msg.fields.trader_id.get().value()
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",timestamp_1_double=" << msg.fields.timestamp_1_double.get().value()
       << ",timestamp_2_double=" << msg.fields.timestamp_2_double.get().value()
       << ",response_order_number=" << msg.fields.response_order_number.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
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
       << ",token=" << msg.fields.token.get().value()
       << ",contract_desc_tr.instrument_name=\"" << msg.fields.contract_desc_tr.instrument_name.get_trimmed().value() << '"'
       << ",contract_desc_tr.symbol=\"" << msg.fields.contract_desc_tr.symbol.get_trimmed().value() << '"'
       << ",contract_desc_tr.expiry_date=" << msg.fields.contract_desc_tr.expiry_date.get().value()
       << ",contract_desc_tr.strike_price=" << msg.fields.contract_desc_tr.strike_price.get().value()
       << ",contract_desc_tr.option_type=\"" << (msg.fields.contract_desc_tr.option_type.get_trimmed().has_value() ? msg.fields.contract_desc_tr.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",open_close=\"" << msg.fields.open_close.get().value() << '"'
       << ",trade_book_type=\"" << msg.fields.trade_book_type.get().value() << '"'
       << ",participant=\"" << msg.fields.participant.get_trimmed().value() << '"'
       << ",additional_order_flags=" << static_cast<unsigned>(msg.fields.additional_order_flags.get().value())
       << ",pan=\"" << msg.fields.pan.get_trimmed().value() << '"'
       << ",algo_id=" << msg.fields.algo_id.get().value()
       << ",last_activity_reference=" << msg.fields.last_activity_reference.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const quick_acknowledgement_message& msg) {
    os << "trader_id=" << msg.fields.trader_id.get().value()
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",reference_long=" << msg.fields.reference_long.get().value()
       << ",error_code=\"" << (msg.fields.error_code.get().has_value() ? nnfdirect_orderentry::error_code::to_string(msg.fields.error_code.get().value()) : std::string_view("null")) << '"'
       << ",message_length=" << msg.fields.message_length.get().value()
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

inline std::ostream& operator<<(std::ostream& os, const system_information_out_message& msg) {
    os << "st_market_status.market_status_normal=\"" << nnfdirect_orderentry::market_status_normal::to_string(msg.fields.st_market_status.market_status_normal.get().value()) << '"'
       << ",st_market_status.market_status_oddlot=\"" << nnfdirect_orderentry::market_status_oddlot::to_string(msg.fields.st_market_status.market_status_oddlot.get().value()) << '"'
       << ",st_market_status.market_status_spot=\"" << nnfdirect_orderentry::market_status_spot::to_string(msg.fields.st_market_status.market_status_spot.get().value()) << '"'
       << ",st_market_status.market_status_auction=\"" << nnfdirect_orderentry::market_status_auction::to_string(msg.fields.st_market_status.market_status_auction.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_normal=\"" << nnfdirect_orderentry::ex_market_status_normal::to_string(msg.fields.st_ex_market_status.ex_market_status_normal.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_oddlot=\"" << nnfdirect_orderentry::ex_market_status_oddlot::to_string(msg.fields.st_ex_market_status.ex_market_status_oddlot.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_spot=\"" << nnfdirect_orderentry::ex_market_status_spot::to_string(msg.fields.st_ex_market_status.ex_market_status_spot.get().value()) << '"'
       << ",st_ex_market_status.ex_market_status_auction=\"" << nnfdirect_orderentry::ex_market_status_auction::to_string(msg.fields.st_ex_market_status.ex_market_status_auction.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_normal=\"" << nnfdirect_orderentry::pl_market_status_normal::to_string(msg.fields.st_pl_market_status.pl_market_status_normal.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_oddlot=\"" << nnfdirect_orderentry::pl_market_status_oddlot::to_string(msg.fields.st_pl_market_status.pl_market_status_oddlot.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_spot=\"" << nnfdirect_orderentry::pl_market_status_spot::to_string(msg.fields.st_pl_market_status.pl_market_status_spot.get().value()) << '"'
       << ",st_pl_market_status.pl_market_status_auction=\"" << nnfdirect_orderentry::pl_market_status_auction::to_string(msg.fields.st_pl_market_status.pl_market_status_auction.get().value()) << '"'
       << ",update_portfolio=\"" << msg.fields.update_portfolio.get().value() << '"'
       << ",market_index=" << msg.fields.market_index.get().value()
       << ",default_settlement_period_normal=" << msg.fields.default_settlement_period_normal.get().value()
       << ",default_settlement_period_spot=" << msg.fields.default_settlement_period_spot.get().value()
       << ",default_settlement_period_auction=" << msg.fields.default_settlement_period_auction.get().value()
       << ",competitor_period=" << msg.fields.competitor_period.get().value()
       << ",solicitor_period=" << msg.fields.solicitor_period.get().value()
       << ",warning_percent=" << msg.fields.warning_percent.get().value()
       << ",volume_freeze_percent=" << msg.fields.volume_freeze_percent.get().value()
       << ",snap_quote_time=" << msg.fields.snap_quote_time.get().value()
       << ",board_lot_quantity=" << msg.fields.board_lot_quantity.get().value()
       << ",tick_size=" << msg.fields.tick_size.get().value()
       << ",maximum_gtc_days=" << msg.fields.maximum_gtc_days.get().value()
       << ",st_stock_eligible_indicators=" << static_cast<unsigned>(msg.fields.st_stock_eligible_indicators.get().value())
       << ",disclosed_quantity_percent_allowed=" << msg.fields.disclosed_quantity_percent_allowed.get().value()
       << ",risk_free_interest_rate=" << msg.fields.risk_free_interest_rate.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const gateway_router_response_message& msg) {
    os << "box_id=" << msg.fields.box_id.get().value()
       << ",broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",ip_address=\"" << msg.fields.ip_address.get_trimmed().value() << '"'
       << ",port=" << msg.fields.port.get().value()
       << ",session_key=\"" << msg.fields.session_key.get_trimmed().value() << '"'
       << ",cryptographic_key=\"" << msg.fields.cryptographic_key.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const update_local_database_header_message&) {
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const update_local_database_trailer_message&) {
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const update_local_database_data_message& msg) {
    os << "inner_header.inner_trader_id=" << msg.fields.inner_header.inner_trader_id.get().value()
       << ",inner_header.inner_log_time=" << msg.fields.inner_header.inner_log_time.get().value()
       << ",inner_header.inner_alpha_char=\"" << (msg.fields.inner_header.inner_alpha_char.get_trimmed().has_value() ? msg.fields.inner_header.inner_alpha_char.get_trimmed().value() : std::string_view("null")) << '"'
       << ",inner_header.inner_transaction_code=" << msg.fields.inner_header.inner_transaction_code.get().value()
       << ",inner_header.inner_error_code=" << msg.fields.inner_header.inner_error_code.get().value()
       << ",inner_header.inner_timestamp=" << msg.fields.inner_header.inner_timestamp.get().value()
       << ",inner_header.inner_time_stamp_1=" << (msg.fields.inner_header.inner_time_stamp_1.get().has_value() ? std::to_string(msg.fields.inner_header.inner_time_stamp_1.get().value()) : std::string_view("null"))
       << ",inner_header.inner_time_stamp_2=" << (msg.fields.inner_header.inner_time_stamp_2.get().has_value() ? std::to_string(msg.fields.inner_header.inner_time_stamp_2.get().value()) : std::string_view("null"))
       << ",inner_header.inner_message_length=" << msg.fields.inner_header.inner_message_length.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const security_master_change_message& msg) {
    os << "token=" << msg.fields.token.get().value()
       << ",sec_info.instrument_name=\"" << msg.fields.sec_info.instrument_name.get_trimmed().value() << '"'
       << ",sec_info.symbol=\"" << msg.fields.sec_info.symbol.get_trimmed().value() << '"'
       << ",sec_info.series=\"" << msg.fields.sec_info.series.get_trimmed().value() << '"'
       << ",sec_info.expiry_date=" << msg.fields.sec_info.expiry_date.get().value()
       << ",sec_info.strike_price=" << msg.fields.sec_info.strike_price.get().value()
       << ",sec_info.option_type=\"" << (msg.fields.sec_info.option_type.get_trimmed().has_value() ? msg.fields.sec_info.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",sec_info.ca_level=" << msg.fields.sec_info.ca_level.get().value()
       << ",permitted_to_trade=\"" << nnfdirect_orderentry::permitted_to_trade::to_string(msg.fields.permitted_to_trade.get().value()) << '"'
       << ",issued_capital=" << msg.fields.issued_capital.get().value()
       << ",warning_quantity=" << msg.fields.warning_quantity.get().value()
       << ",freeze_quantity=" << msg.fields.freeze_quantity.get().value()
       << ",credit_rating=\"" << msg.fields.credit_rating.get_trimmed().value() << '"'
       << ",st_sec_eligibility_per_mkt[0].security_eligibility_flags=" << static_cast<unsigned>(msg.fields.st_sec_eligibility_per_mkt[0].security_eligibility_flags.get().value())
       << ",st_sec_eligibility_per_mkt[1].security_eligibility_flags=" << static_cast<unsigned>(msg.fields.st_sec_eligibility_per_mkt[1].security_eligibility_flags.get().value())
       << ",st_sec_eligibility_per_mkt[2].security_eligibility_flags=" << static_cast<unsigned>(msg.fields.st_sec_eligibility_per_mkt[2].security_eligibility_flags.get().value())
       << ",st_sec_eligibility_per_mkt[3].security_eligibility_flags=" << static_cast<unsigned>(msg.fields.st_sec_eligibility_per_mkt[3].security_eligibility_flags.get().value())
       << ",st_sec_eligibility_per_mkt[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.st_sec_eligibility_per_mkt[0].status.get().value()) << '"'
       << ",st_sec_eligibility_per_mkt[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.st_sec_eligibility_per_mkt[1].status.get().value()) << '"'
       << ",st_sec_eligibility_per_mkt[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.st_sec_eligibility_per_mkt[2].status.get().value()) << '"'
       << ",st_sec_eligibility_per_mkt[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.st_sec_eligibility_per_mkt[3].status.get().value()) << '"'
       << ",issue_rate=" << msg.fields.issue_rate.get().value()
       << ",issue_start_date=" << msg.fields.issue_start_date.get().value()
       << ",interest_payment_date=" << msg.fields.interest_payment_date.get().value()
       << ",issue_maturity_date=" << msg.fields.issue_maturity_date.get().value()
       << ",margin_percentage=" << msg.fields.margin_percentage.get().value()
       << ",minimum_lot_quantity=" << msg.fields.minimum_lot_quantity.get().value()
       << ",board_lot_quantity=" << msg.fields.board_lot_quantity.get().value()
       << ",tick_size=" << msg.fields.tick_size.get().value()
       << ",security_name=\"" << msg.fields.security_name.get_trimmed().value() << '"'
       << ",listing_date=" << msg.fields.listing_date.get().value()
       << ",expulsion_date=" << msg.fields.expulsion_date.get().value()
       << ",re_admission_date=" << msg.fields.re_admission_date.get().value()
       << ",record_date=" << msg.fields.record_date.get().value()
       << ",low_price_range=" << msg.fields.low_price_range.get().value()
       << ",high_price_range=" << msg.fields.high_price_range.get().value()
       << ",expiry_date=" << msg.fields.expiry_date.get().value()
       << ",no_delivery_start_date=" << msg.fields.no_delivery_start_date.get().value()
       << ",no_delivery_end_date=" << msg.fields.no_delivery_end_date.get().value()
       << ",st_eligibility_indicators=" << static_cast<unsigned>(msg.fields.st_eligibility_indicators.get().value())
       << ",book_closure_start_date=" << msg.fields.book_closure_start_date.get().value()
       << ",book_closure_end_date=" << msg.fields.book_closure_end_date.get().value()
       << ",exercise_start_date=" << msg.fields.exercise_start_date.get().value()
       << ",exercise_end_date=" << msg.fields.exercise_end_date.get().value()
       << ",old_token=" << msg.fields.old_token.get().value()
       << ",asset_instrument=\"" << msg.fields.asset_instrument.get_trimmed().value() << '"'
       << ",asset_name=\"" << msg.fields.asset_name.get_trimmed().value() << '"'
       << ",asset_token=" << msg.fields.asset_token.get().value()
       << ",intrinsic_value=" << msg.fields.intrinsic_value.get().value()
       << ",extrinsic_value=" << msg.fields.extrinsic_value.get().value()
       << ",st_purpose=" << static_cast<unsigned>(msg.fields.st_purpose.get().value())
       << ",local_update_date_time=" << msg.fields.local_update_date_time.get().value()
       << ",delete_flag=\"" << (msg.fields.delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.delete_flag.get().value()) : std::string_view("null")) << '"'
       << ",remark=\"" << msg.fields.remark.get_trimmed().value() << '"'
       << ",base_price=" << msg.fields.base_price.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const participant_master_change_message& msg) {
    os << "participant_id=\"" << msg.fields.participant_id.get_trimmed().value() << '"'
       << ",participant_name=\"" << msg.fields.participant_name.get_trimmed().value() << '"'
       << ",participant_status=\"" << nnfdirect_orderentry::participant_status::to_string(msg.fields.participant_status.get().value()) << '"'
       << ",participant_update_date_time=" << msg.fields.participant_update_date_time.get().value()
       << ",delete_flag=\"" << (msg.fields.delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.delete_flag.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const security_status_change_message& msg) {
    os << "number_of_records=" << msg.fields.number_of_records.get().value()
       << ",token_and_eligibility[0].token=" << msg.fields.token_and_eligibility[0].token.get().value()
       << ",token_and_eligibility[1].token=" << msg.fields.token_and_eligibility[1].token.get().value()
       << ",token_and_eligibility[2].token=" << msg.fields.token_and_eligibility[2].token.get().value()
       << ",token_and_eligibility[3].token=" << msg.fields.token_and_eligibility[3].token.get().value()
       << ",token_and_eligibility[4].token=" << msg.fields.token_and_eligibility[4].token.get().value()
       << ",token_and_eligibility[5].token=" << msg.fields.token_and_eligibility[5].token.get().value()
       << ",token_and_eligibility[6].token=" << msg.fields.token_and_eligibility[6].token.get().value()
       << ",token_and_eligibility[7].token=" << msg.fields.token_and_eligibility[7].token.get().value()
       << ",token_and_eligibility[8].token=" << msg.fields.token_and_eligibility[8].token.get().value()
       << ",token_and_eligibility[9].token=" << msg.fields.token_and_eligibility[9].token.get().value()
       << ",token_and_eligibility[10].token=" << msg.fields.token_and_eligibility[10].token.get().value()
       << ",token_and_eligibility[11].token=" << msg.fields.token_and_eligibility[11].token.get().value()
       << ",token_and_eligibility[12].token=" << msg.fields.token_and_eligibility[12].token.get().value()
       << ",token_and_eligibility[13].token=" << msg.fields.token_and_eligibility[13].token.get().value()
       << ",token_and_eligibility[14].token=" << msg.fields.token_and_eligibility[14].token.get().value()
       << ",token_and_eligibility[15].token=" << msg.fields.token_and_eligibility[15].token.get().value()
       << ",token_and_eligibility[16].token=" << msg.fields.token_and_eligibility[16].token.get().value()
       << ",token_and_eligibility[17].token=" << msg.fields.token_and_eligibility[17].token.get().value()
       << ",token_and_eligibility[18].token=" << msg.fields.token_and_eligibility[18].token.get().value()
       << ",token_and_eligibility[19].token=" << msg.fields.token_and_eligibility[19].token.get().value()
       << ",token_and_eligibility[20].token=" << msg.fields.token_and_eligibility[20].token.get().value()
       << ",token_and_eligibility[21].token=" << msg.fields.token_and_eligibility[21].token.get().value()
       << ",token_and_eligibility[22].token=" << msg.fields.token_and_eligibility[22].token.get().value()
       << ",token_and_eligibility[23].token=" << msg.fields.token_and_eligibility[23].token.get().value()
       << ",token_and_eligibility[24].token=" << msg.fields.token_and_eligibility[24].token.get().value()
       << ",token_and_eligibility[25].token=" << msg.fields.token_and_eligibility[25].token.get().value()
       << ",token_and_eligibility[26].token=" << msg.fields.token_and_eligibility[26].token.get().value()
       << ",token_and_eligibility[27].token=" << msg.fields.token_and_eligibility[27].token.get().value()
       << ",token_and_eligibility[28].token=" << msg.fields.token_and_eligibility[28].token.get().value()
       << ",token_and_eligibility[29].token=" << msg.fields.token_and_eligibility[29].token.get().value()
       << ",token_and_eligibility[30].token=" << msg.fields.token_and_eligibility[30].token.get().value()
       << ",token_and_eligibility[31].token=" << msg.fields.token_and_eligibility[31].token.get().value()
       << ",token_and_eligibility[32].token=" << msg.fields.token_and_eligibility[32].token.get().value()
       << ",token_and_eligibility[33].token=" << msg.fields.token_and_eligibility[33].token.get().value()
       << ",token_and_eligibility[34].token=" << msg.fields.token_and_eligibility[34].token.get().value()
       << ",token_and_eligibility[0].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[0].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[0].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[0].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[0].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[0].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[0].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[0].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[1].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[1].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[1].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[1].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[1].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[1].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[1].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[1].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[2].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[2].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[2].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[2].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[2].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[2].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[2].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[2].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[3].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[3].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[3].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[3].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[3].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[3].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[3].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[3].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[4].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[4].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[4].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[4].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[4].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[4].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[4].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[4].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[5].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[5].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[5].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[5].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[5].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[5].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[5].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[5].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[6].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[6].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[6].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[6].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[6].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[6].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[6].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[6].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[7].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[7].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[7].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[7].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[7].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[7].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[7].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[7].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[8].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[8].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[8].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[8].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[8].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[8].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[8].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[8].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[9].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[9].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[9].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[9].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[9].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[9].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[9].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[9].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[10].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[10].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[10].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[10].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[10].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[10].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[10].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[10].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[11].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[11].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[11].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[11].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[11].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[11].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[11].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[11].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[12].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[12].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[12].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[12].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[12].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[12].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[12].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[12].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[13].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[13].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[13].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[13].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[13].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[13].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[13].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[13].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[14].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[14].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[14].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[14].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[14].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[14].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[14].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[14].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[15].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[15].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[15].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[15].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[15].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[15].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[15].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[15].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[16].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[16].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[16].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[16].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[16].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[16].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[16].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[16].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[17].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[17].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[17].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[17].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[17].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[17].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[17].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[17].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[18].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[18].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[18].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[18].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[18].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[18].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[18].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[18].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[19].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[19].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[19].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[19].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[19].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[19].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[19].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[19].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[20].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[20].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[20].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[20].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[20].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[20].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[20].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[20].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[21].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[21].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[21].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[21].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[21].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[21].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[21].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[21].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[22].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[22].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[22].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[22].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[22].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[22].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[22].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[22].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[23].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[23].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[23].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[23].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[23].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[23].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[23].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[23].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[24].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[24].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[24].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[24].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[24].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[24].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[24].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[24].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[25].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[25].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[25].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[25].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[25].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[25].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[25].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[25].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[26].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[26].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[26].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[26].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[26].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[26].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[26].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[26].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[27].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[27].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[27].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[27].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[27].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[27].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[27].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[27].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[28].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[28].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[28].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[28].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[28].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[28].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[28].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[28].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[29].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[29].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[29].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[29].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[29].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[29].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[29].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[29].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[30].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[30].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[30].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[30].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[30].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[30].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[30].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[30].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[31].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[31].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[31].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[31].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[31].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[31].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[31].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[31].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[32].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[32].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[32].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[32].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[32].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[32].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[32].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[32].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[33].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[33].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[33].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[33].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[33].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[33].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[33].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[33].st_sec_status_per_market[3].status.get().value()) << '"'
       << ",token_and_eligibility[34].st_sec_status_per_market[0].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[34].st_sec_status_per_market[0].status.get().value()) << '"'
       << ",token_and_eligibility[34].st_sec_status_per_market[1].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[34].st_sec_status_per_market[1].status.get().value()) << '"'
       << ",token_and_eligibility[34].st_sec_status_per_market[2].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[34].st_sec_status_per_market[2].status.get().value()) << '"'
       << ",token_and_eligibility[34].st_sec_status_per_market[3].status=\"" << nnfdirect_orderentry::status::to_string(msg.fields.token_and_eligibility[34].st_sec_status_per_market[3].status.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const instrument_master_change_message& msg) {
    os << "instrument_id=" << msg.fields.instrument_id.get().value()
       << ",instrument_name=\"" << msg.fields.instrument_name.get_trimmed().value() << '"'
       << ",instrument_description=\"" << msg.fields.instrument_description.get_trimmed().value() << '"'
       << ",instrument_update_time=" << msg.fields.instrument_update_time.get().value()
       << ",delete_flag=\"" << (msg.fields.delete_flag.get().has_value() ? nnfdirect_orderentry::delete_flag::to_string(msg.fields.delete_flag.get().value()) : std::string_view("null")) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message_record_message& msg) {
    os << "download_header.inner_transaction_code=" << msg.fields.download_header.inner_transaction_code.get().value()
       << ",download_header.inner_log_time=" << msg.fields.download_header.inner_log_time.get().value()
       << ",download_header.inner_alpha_char=\"" << (msg.fields.download_header.inner_alpha_char.get_trimmed().has_value() ? msg.fields.download_header.inner_alpha_char.get_trimmed().value() : std::string_view("null")) << '"'
       << ",download_header.inner_trader_id=" << msg.fields.download_header.inner_trader_id.get().value()
       << ",download_header.inner_error_code=" << msg.fields.download_header.inner_error_code.get().value()
       << ",download_header.inner_timestamp=" << msg.fields.download_header.inner_timestamp.get().value()
       << ",download_header.inner_time_stamp_1=" << (msg.fields.download_header.inner_time_stamp_1.get().has_value() ? std::to_string(msg.fields.download_header.inner_time_stamp_1.get().value()) : std::string_view("null"))
       << ",download_header.inner_time_stamp_2=" << (msg.fields.download_header.inner_time_stamp_2.get().has_value() ? std::to_string(msg.fields.download_header.inner_time_stamp_2.get().value()) : std::string_view("null"))
       << ",download_header.inner_message_length=" << msg.fields.download_header.inner_message_length.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const broadcast_journal_vct_message& msg) {
    os << "branch_number=" << msg.fields.branch_number.get().value()
       << ",broker_number=\"" << (msg.fields.broker_number.get_trimmed().has_value() ? msg.fields.broker_number.get_trimmed().value() : std::string_view("null")) << '"'
       << ",action_code=\"" << (msg.fields.action_code.get_trimmed().has_value() ? msg.fields.action_code.get_trimmed().value() : std::string_view("null")) << '"'
       << ",st_bcast_destination=" << static_cast<unsigned>(msg.fields.st_bcast_destination.get().value())
       << ",broad_cast_message_length=" << msg.fields.broad_cast_message_length.get().value()
       << ",broad_cast_message=\"" << msg.fields.broad_cast_message.get_trimmed().value() << '"'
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

inline std::ostream& operator<<(std::ostream& os, const user_order_limit_update_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",branch_id=" << msg.fields.branch_id.get().value()
       << ",user_name=\"" << msg.fields.user_name.get_trimmed().value() << '"'
       << ",user_id=" << msg.fields.user_id.get().value()
       << ",user_type=" << msg.fields.user_type.get().value()
       << ",instrument_user[0].branch_buy_value_limit=" << msg.fields.instrument_user[0].branch_buy_value_limit.get().value()
       << ",instrument_user[1].branch_buy_value_limit=" << msg.fields.instrument_user[1].branch_buy_value_limit.get().value()
       << ",instrument_user[0].branch_sell_value_limit=" << msg.fields.instrument_user[0].branch_sell_value_limit.get().value()
       << ",instrument_user[1].branch_sell_value_limit=" << msg.fields.instrument_user[1].branch_sell_value_limit.get().value()
       << ",instrument_user[0].branch_used_buy_value_limit=" << msg.fields.instrument_user[0].branch_used_buy_value_limit.get().value()
       << ",instrument_user[1].branch_used_buy_value_limit=" << msg.fields.instrument_user[1].branch_used_buy_value_limit.get().value()
       << ",instrument_user[0].branch_used_sell_value_limit=" << msg.fields.instrument_user[0].branch_used_sell_value_limit.get().value()
       << ",instrument_user[1].branch_used_sell_value_limit=" << msg.fields.instrument_user[1].branch_used_sell_value_limit.get().value()
       << ",instrument_user[0].user_order_buy_value_limit=" << msg.fields.instrument_user[0].user_order_buy_value_limit.get().value()
       << ",instrument_user[1].user_order_buy_value_limit=" << msg.fields.instrument_user[1].user_order_buy_value_limit.get().value()
       << ",instrument_user[0].user_order_sell_value_limit=" << msg.fields.instrument_user[0].user_order_sell_value_limit.get().value()
       << ",instrument_user[1].user_order_sell_value_limit=" << msg.fields.instrument_user[1].user_order_sell_value_limit.get().value()
       << ",instrument_user[0].user_order_used_buy_value_limit=" << msg.fields.instrument_user[0].user_order_used_buy_value_limit.get().value()
       << ",instrument_user[1].user_order_used_buy_value_limit=" << msg.fields.instrument_user[1].user_order_used_buy_value_limit.get().value()
       << ",instrument_user[0].user_order_used_sell_value_limit=" << msg.fields.instrument_user[0].user_order_used_sell_value_limit.get().value()
       << ",instrument_user[1].user_order_used_sell_value_limit=" << msg.fields.instrument_user[1].user_order_used_sell_value_limit.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const dealer_limit_update_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",user_id=" << msg.fields.user_id.get().value()
       << ",ord_qty_buff=" << msg.fields.ord_qty_buff.get().value()
       << ",ord_val_buff=" << msg.fields.ord_val_buff.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const spread_order_limit_update_message& msg) {
    os << "broker_id=\"" << (msg.fields.broker_id.get_trimmed().has_value() ? msg.fields.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",user_id=" << msg.fields.user_id.get().value()
       << ",spd_ord_qty_buff=" << msg.fields.spd_ord_qty_buff.get().value()
       << ",spd_ord_val_buff=" << msg.fields.spd_ord_val_buff.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const control_message_to_trader_message& msg) {
    os << "trader_id=" << msg.fields.trader_id.get().value()
       << ",action_code=\"" << (msg.fields.action_code.get_trimmed().has_value() ? msg.fields.action_code.get_trimmed().value() : std::string_view("null")) << '"'
       << ",broad_cast_message_length=" << msg.fields.broad_cast_message_length.get().value()
       << ",broad_cast_message=\"" << msg.fields.broad_cast_message.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const market_statistics_report_message& msg) {
    os << "message_type=\"" << msg.fields.message_type.get().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const enhanced_market_statistics_report_message& msg) {
    os << "message_type=\"" << msg.fields.message_type.get().value() << '"'
       << ",number_of_records=" << msg.fields.number_of_records.get().value()
       << ",enhncd_mkt_stats_data[0].contract_desc.instrument_name=\"" << msg.fields.enhncd_mkt_stats_data[0].contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[1].contract_desc.instrument_name=\"" << msg.fields.enhncd_mkt_stats_data[1].contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[2].contract_desc.instrument_name=\"" << msg.fields.enhncd_mkt_stats_data[2].contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[3].contract_desc.instrument_name=\"" << msg.fields.enhncd_mkt_stats_data[3].contract_desc.instrument_name.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[0].contract_desc.symbol=\"" << msg.fields.enhncd_mkt_stats_data[0].contract_desc.symbol.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[1].contract_desc.symbol=\"" << msg.fields.enhncd_mkt_stats_data[1].contract_desc.symbol.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[2].contract_desc.symbol=\"" << msg.fields.enhncd_mkt_stats_data[2].contract_desc.symbol.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[3].contract_desc.symbol=\"" << msg.fields.enhncd_mkt_stats_data[3].contract_desc.symbol.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[0].contract_desc.expiry_date=" << msg.fields.enhncd_mkt_stats_data[0].contract_desc.expiry_date.get().value()
       << ",enhncd_mkt_stats_data[1].contract_desc.expiry_date=" << msg.fields.enhncd_mkt_stats_data[1].contract_desc.expiry_date.get().value()
       << ",enhncd_mkt_stats_data[2].contract_desc.expiry_date=" << msg.fields.enhncd_mkt_stats_data[2].contract_desc.expiry_date.get().value()
       << ",enhncd_mkt_stats_data[3].contract_desc.expiry_date=" << msg.fields.enhncd_mkt_stats_data[3].contract_desc.expiry_date.get().value()
       << ",enhncd_mkt_stats_data[0].contract_desc.strike_price=" << msg.fields.enhncd_mkt_stats_data[0].contract_desc.strike_price.get().value()
       << ",enhncd_mkt_stats_data[1].contract_desc.strike_price=" << msg.fields.enhncd_mkt_stats_data[1].contract_desc.strike_price.get().value()
       << ",enhncd_mkt_stats_data[2].contract_desc.strike_price=" << msg.fields.enhncd_mkt_stats_data[2].contract_desc.strike_price.get().value()
       << ",enhncd_mkt_stats_data[3].contract_desc.strike_price=" << msg.fields.enhncd_mkt_stats_data[3].contract_desc.strike_price.get().value()
       << ",enhncd_mkt_stats_data[0].contract_desc.option_type=\"" << (msg.fields.enhncd_mkt_stats_data[0].contract_desc.option_type.get_trimmed().has_value() ? msg.fields.enhncd_mkt_stats_data[0].contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",enhncd_mkt_stats_data[1].contract_desc.option_type=\"" << (msg.fields.enhncd_mkt_stats_data[1].contract_desc.option_type.get_trimmed().has_value() ? msg.fields.enhncd_mkt_stats_data[1].contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",enhncd_mkt_stats_data[2].contract_desc.option_type=\"" << (msg.fields.enhncd_mkt_stats_data[2].contract_desc.option_type.get_trimmed().has_value() ? msg.fields.enhncd_mkt_stats_data[2].contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",enhncd_mkt_stats_data[3].contract_desc.option_type=\"" << (msg.fields.enhncd_mkt_stats_data[3].contract_desc.option_type.get_trimmed().has_value() ? msg.fields.enhncd_mkt_stats_data[3].contract_desc.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",enhncd_mkt_stats_data[0].contract_desc.ca_level=" << msg.fields.enhncd_mkt_stats_data[0].contract_desc.ca_level.get().value()
       << ",enhncd_mkt_stats_data[1].contract_desc.ca_level=" << msg.fields.enhncd_mkt_stats_data[1].contract_desc.ca_level.get().value()
       << ",enhncd_mkt_stats_data[2].contract_desc.ca_level=" << msg.fields.enhncd_mkt_stats_data[2].contract_desc.ca_level.get().value()
       << ",enhncd_mkt_stats_data[3].contract_desc.ca_level=" << msg.fields.enhncd_mkt_stats_data[3].contract_desc.ca_level.get().value()
       << ",enhncd_mkt_stats_data[0].market_type=\"" << nnfdirect_orderentry::market_type::to_string(msg.fields.enhncd_mkt_stats_data[0].market_type.get().value()) << '"'
       << ",enhncd_mkt_stats_data[1].market_type=\"" << nnfdirect_orderentry::market_type::to_string(msg.fields.enhncd_mkt_stats_data[1].market_type.get().value()) << '"'
       << ",enhncd_mkt_stats_data[2].market_type=\"" << nnfdirect_orderentry::market_type::to_string(msg.fields.enhncd_mkt_stats_data[2].market_type.get().value()) << '"'
       << ",enhncd_mkt_stats_data[3].market_type=\"" << nnfdirect_orderentry::market_type::to_string(msg.fields.enhncd_mkt_stats_data[3].market_type.get().value()) << '"'
       << ",enhncd_mkt_stats_data[0].open_price=" << msg.fields.enhncd_mkt_stats_data[0].open_price.get().value()
       << ",enhncd_mkt_stats_data[1].open_price=" << msg.fields.enhncd_mkt_stats_data[1].open_price.get().value()
       << ",enhncd_mkt_stats_data[2].open_price=" << msg.fields.enhncd_mkt_stats_data[2].open_price.get().value()
       << ",enhncd_mkt_stats_data[3].open_price=" << msg.fields.enhncd_mkt_stats_data[3].open_price.get().value()
       << ",enhncd_mkt_stats_data[0].high_price=" << msg.fields.enhncd_mkt_stats_data[0].high_price.get().value()
       << ",enhncd_mkt_stats_data[1].high_price=" << msg.fields.enhncd_mkt_stats_data[1].high_price.get().value()
       << ",enhncd_mkt_stats_data[2].high_price=" << msg.fields.enhncd_mkt_stats_data[2].high_price.get().value()
       << ",enhncd_mkt_stats_data[3].high_price=" << msg.fields.enhncd_mkt_stats_data[3].high_price.get().value()
       << ",enhncd_mkt_stats_data[0].low_price=" << msg.fields.enhncd_mkt_stats_data[0].low_price.get().value()
       << ",enhncd_mkt_stats_data[1].low_price=" << msg.fields.enhncd_mkt_stats_data[1].low_price.get().value()
       << ",enhncd_mkt_stats_data[2].low_price=" << msg.fields.enhncd_mkt_stats_data[2].low_price.get().value()
       << ",enhncd_mkt_stats_data[3].low_price=" << msg.fields.enhncd_mkt_stats_data[3].low_price.get().value()
       << ",enhncd_mkt_stats_data[0].closing_price=" << msg.fields.enhncd_mkt_stats_data[0].closing_price.get().value()
       << ",enhncd_mkt_stats_data[1].closing_price=" << msg.fields.enhncd_mkt_stats_data[1].closing_price.get().value()
       << ",enhncd_mkt_stats_data[2].closing_price=" << msg.fields.enhncd_mkt_stats_data[2].closing_price.get().value()
       << ",enhncd_mkt_stats_data[3].closing_price=" << msg.fields.enhncd_mkt_stats_data[3].closing_price.get().value()
       << ",enhncd_mkt_stats_data[0].total_quantity_traded_short=" << msg.fields.enhncd_mkt_stats_data[0].total_quantity_traded_short.get().value()
       << ",enhncd_mkt_stats_data[1].total_quantity_traded_short=" << msg.fields.enhncd_mkt_stats_data[1].total_quantity_traded_short.get().value()
       << ",enhncd_mkt_stats_data[2].total_quantity_traded_short=" << msg.fields.enhncd_mkt_stats_data[2].total_quantity_traded_short.get().value()
       << ",enhncd_mkt_stats_data[3].total_quantity_traded_short=" << msg.fields.enhncd_mkt_stats_data[3].total_quantity_traded_short.get().value()
       << ",enhncd_mkt_stats_data[0].total_value_traded=" << msg.fields.enhncd_mkt_stats_data[0].total_value_traded.get().value()
       << ",enhncd_mkt_stats_data[1].total_value_traded=" << msg.fields.enhncd_mkt_stats_data[1].total_value_traded.get().value()
       << ",enhncd_mkt_stats_data[2].total_value_traded=" << msg.fields.enhncd_mkt_stats_data[2].total_value_traded.get().value()
       << ",enhncd_mkt_stats_data[3].total_value_traded=" << msg.fields.enhncd_mkt_stats_data[3].total_value_traded.get().value()
       << ",enhncd_mkt_stats_data[0].previous_close_price=" << msg.fields.enhncd_mkt_stats_data[0].previous_close_price.get().value()
       << ",enhncd_mkt_stats_data[1].previous_close_price=" << msg.fields.enhncd_mkt_stats_data[1].previous_close_price.get().value()
       << ",enhncd_mkt_stats_data[2].previous_close_price=" << msg.fields.enhncd_mkt_stats_data[2].previous_close_price.get().value()
       << ",enhncd_mkt_stats_data[3].previous_close_price=" << msg.fields.enhncd_mkt_stats_data[3].previous_close_price.get().value()
       << ",enhncd_mkt_stats_data[0].open_interest_long=" << msg.fields.enhncd_mkt_stats_data[0].open_interest_long.get().value()
       << ",enhncd_mkt_stats_data[1].open_interest_long=" << msg.fields.enhncd_mkt_stats_data[1].open_interest_long.get().value()
       << ",enhncd_mkt_stats_data[2].open_interest_long=" << msg.fields.enhncd_mkt_stats_data[2].open_interest_long.get().value()
       << ",enhncd_mkt_stats_data[3].open_interest_long=" << msg.fields.enhncd_mkt_stats_data[3].open_interest_long.get().value()
       << ",enhncd_mkt_stats_data[0].chg_open_interest=" << msg.fields.enhncd_mkt_stats_data[0].chg_open_interest.get().value()
       << ",enhncd_mkt_stats_data[1].chg_open_interest=" << msg.fields.enhncd_mkt_stats_data[1].chg_open_interest.get().value()
       << ",enhncd_mkt_stats_data[2].chg_open_interest=" << msg.fields.enhncd_mkt_stats_data[2].chg_open_interest.get().value()
       << ",enhncd_mkt_stats_data[3].chg_open_interest=" << msg.fields.enhncd_mkt_stats_data[3].chg_open_interest.get().value()
       << ",enhncd_mkt_stats_data[0].indicator=\"" << msg.fields.enhncd_mkt_stats_data[0].indicator.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[1].indicator=\"" << msg.fields.enhncd_mkt_stats_data[1].indicator.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[2].indicator=\"" << msg.fields.enhncd_mkt_stats_data[2].indicator.get_trimmed().value() << '"'
       << ",enhncd_mkt_stats_data[3].indicator=\"" << msg.fields.enhncd_mkt_stats_data[3].indicator.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const market_index_report_message& msg) {
    os << "message_type=\"" << msg.fields.message_type.get().value() << '"'
       << ",index_name=\"" << msg.fields.index_name.get_trimmed().value() << '"'
       << ",mkt_index.market_opening_index=" << msg.fields.mkt_index.market_opening_index.get().value()
       << ",mkt_index.market_high_index=" << msg.fields.mkt_index.market_high_index.get().value()
       << ",mkt_index.market_low_index=" << msg.fields.mkt_index.market_low_index.get().value()
       << ",mkt_index.market_closing_index=" << msg.fields.mkt_index.market_closing_index.get().value()
       << ",mkt_index.market_start_index=" << msg.fields.mkt_index.market_start_index.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const industry_index_report_message& msg) {
    os << "message_type=\"" << msg.fields.message_type.get().value() << '"'
       << ",number_of_industry_records=" << msg.fields.number_of_industry_records.get().value()
       << ",industry_index[0].industry_name=\"" << msg.fields.industry_index[0].industry_name.get_trimmed().value() << '"'
       << ",industry_index[1].industry_name=\"" << msg.fields.industry_index[1].industry_name.get_trimmed().value() << '"'
       << ",industry_index[2].industry_name=\"" << msg.fields.industry_index[2].industry_name.get_trimmed().value() << '"'
       << ",industry_index[3].industry_name=\"" << msg.fields.industry_index[3].industry_name.get_trimmed().value() << '"'
       << ",industry_index[4].industry_name=\"" << msg.fields.industry_index[4].industry_name.get_trimmed().value() << '"'
       << ",industry_index[5].industry_name=\"" << msg.fields.industry_index[5].industry_name.get_trimmed().value() << '"'
       << ",industry_index[6].industry_name=\"" << msg.fields.industry_index[6].industry_name.get_trimmed().value() << '"'
       << ",industry_index[7].industry_name=\"" << msg.fields.industry_index[7].industry_name.get_trimmed().value() << '"'
       << ",industry_index[8].industry_name=\"" << msg.fields.industry_index[8].industry_name.get_trimmed().value() << '"'
       << ",industry_index[9].industry_name=\"" << msg.fields.industry_index[9].industry_name.get_trimmed().value() << '"'
       << ",industry_index[0].opening=" << msg.fields.industry_index[0].opening.get().value()
       << ",industry_index[1].opening=" << msg.fields.industry_index[1].opening.get().value()
       << ",industry_index[2].opening=" << msg.fields.industry_index[2].opening.get().value()
       << ",industry_index[3].opening=" << msg.fields.industry_index[3].opening.get().value()
       << ",industry_index[4].opening=" << msg.fields.industry_index[4].opening.get().value()
       << ",industry_index[5].opening=" << msg.fields.industry_index[5].opening.get().value()
       << ",industry_index[6].opening=" << msg.fields.industry_index[6].opening.get().value()
       << ",industry_index[7].opening=" << msg.fields.industry_index[7].opening.get().value()
       << ",industry_index[8].opening=" << msg.fields.industry_index[8].opening.get().value()
       << ",industry_index[9].opening=" << msg.fields.industry_index[9].opening.get().value()
       << ",industry_index[0].high=" << msg.fields.industry_index[0].high.get().value()
       << ",industry_index[1].high=" << msg.fields.industry_index[1].high.get().value()
       << ",industry_index[2].high=" << msg.fields.industry_index[2].high.get().value()
       << ",industry_index[3].high=" << msg.fields.industry_index[3].high.get().value()
       << ",industry_index[4].high=" << msg.fields.industry_index[4].high.get().value()
       << ",industry_index[5].high=" << msg.fields.industry_index[5].high.get().value()
       << ",industry_index[6].high=" << msg.fields.industry_index[6].high.get().value()
       << ",industry_index[7].high=" << msg.fields.industry_index[7].high.get().value()
       << ",industry_index[8].high=" << msg.fields.industry_index[8].high.get().value()
       << ",industry_index[9].high=" << msg.fields.industry_index[9].high.get().value()
       << ",industry_index[0].low=" << msg.fields.industry_index[0].low.get().value()
       << ",industry_index[1].low=" << msg.fields.industry_index[1].low.get().value()
       << ",industry_index[2].low=" << msg.fields.industry_index[2].low.get().value()
       << ",industry_index[3].low=" << msg.fields.industry_index[3].low.get().value()
       << ",industry_index[4].low=" << msg.fields.industry_index[4].low.get().value()
       << ",industry_index[5].low=" << msg.fields.industry_index[5].low.get().value()
       << ",industry_index[6].low=" << msg.fields.industry_index[6].low.get().value()
       << ",industry_index[7].low=" << msg.fields.industry_index[7].low.get().value()
       << ",industry_index[8].low=" << msg.fields.industry_index[8].low.get().value()
       << ",industry_index[9].low=" << msg.fields.industry_index[9].low.get().value()
       << ",industry_index[0].closing=" << msg.fields.industry_index[0].closing.get().value()
       << ",industry_index[1].closing=" << msg.fields.industry_index[1].closing.get().value()
       << ",industry_index[2].closing=" << msg.fields.industry_index[2].closing.get().value()
       << ",industry_index[3].closing=" << msg.fields.industry_index[3].closing.get().value()
       << ",industry_index[4].closing=" << msg.fields.industry_index[4].closing.get().value()
       << ",industry_index[5].closing=" << msg.fields.industry_index[5].closing.get().value()
       << ",industry_index[6].closing=" << msg.fields.industry_index[6].closing.get().value()
       << ",industry_index[7].closing=" << msg.fields.industry_index[7].closing.get().value()
       << ",industry_index[8].closing=" << msg.fields.industry_index[8].closing.get().value()
       << ",industry_index[9].closing=" << msg.fields.industry_index[9].closing.get().value()
       << ",industry_index[0].start=" << msg.fields.industry_index[0].start.get().value()
       << ",industry_index[1].start=" << msg.fields.industry_index[1].start.get().value()
       << ",industry_index[2].start=" << msg.fields.industry_index[2].start.get().value()
       << ",industry_index[3].start=" << msg.fields.industry_index[3].start.get().value()
       << ",industry_index[4].start=" << msg.fields.industry_index[4].start.get().value()
       << ",industry_index[5].start=" << msg.fields.industry_index[5].start.get().value()
       << ",industry_index[6].start=" << msg.fields.industry_index[6].start.get().value()
       << ",industry_index[7].start=" << msg.fields.industry_index[7].start.get().value()
       << ",industry_index[8].start=" << msg.fields.industry_index[8].start.get().value()
       << ",industry_index[9].start=" << msg.fields.industry_index[9].start.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const sector_index_report_message& msg) {
    os << "message_type=\"" << msg.fields.message_type.get().value() << '"'
       << ",industry_name=\"" << msg.fields.industry_name.get_trimmed().value() << '"'
       << ",number_of_industry_records=" << msg.fields.number_of_industry_records.get().value()
       << ",index_data[0].sector_name=\"" << msg.fields.index_data[0].sector_name.get_trimmed().value() << '"'
       << ",index_data[1].sector_name=\"" << msg.fields.index_data[1].sector_name.get_trimmed().value() << '"'
       << ",index_data[2].sector_name=\"" << msg.fields.index_data[2].sector_name.get_trimmed().value() << '"'
       << ",index_data[3].sector_name=\"" << msg.fields.index_data[3].sector_name.get_trimmed().value() << '"'
       << ",index_data[4].sector_name=\"" << msg.fields.index_data[4].sector_name.get_trimmed().value() << '"'
       << ",index_data[5].sector_name=\"" << msg.fields.index_data[5].sector_name.get_trimmed().value() << '"'
       << ",index_data[6].sector_name=\"" << msg.fields.index_data[6].sector_name.get_trimmed().value() << '"'
       << ",index_data[7].sector_name=\"" << msg.fields.index_data[7].sector_name.get_trimmed().value() << '"'
       << ",index_data[8].sector_name=\"" << msg.fields.index_data[8].sector_name.get_trimmed().value() << '"'
       << ",index_data[9].sector_name=\"" << msg.fields.index_data[9].sector_name.get_trimmed().value() << '"'
       << ",index_data[0].index_value=" << msg.fields.index_data[0].index_value.get().value()
       << ",index_data[1].index_value=" << msg.fields.index_data[1].index_value.get().value()
       << ",index_data[2].index_value=" << msg.fields.index_data[2].index_value.get().value()
       << ",index_data[3].index_value=" << msg.fields.index_data[3].index_value.get().value()
       << ",index_data[4].index_value=" << msg.fields.index_data[4].index_value.get().value()
       << ",index_data[5].index_value=" << msg.fields.index_data[5].index_value.get().value()
       << ",index_data[6].index_value=" << msg.fields.index_data[6].index_value.get().value()
       << ",index_data[7].index_value=" << msg.fields.index_data[7].index_value.get().value()
       << ",index_data[8].index_value=" << msg.fields.index_data[8].index_value.get().value()
       << ",index_data[9].index_value=" << msg.fields.index_data[9].index_value.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const spread_bhavcopy_message& msg) {
    os << "message_type=\"" << msg.fields.message_type.get().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const global_indices_message& msg) {
    os << "index_details.token=" << msg.fields.index_details.token.get().value()
       << ",index_details.name=\"" << msg.fields.index_details.name.get_trimmed().value() << '"'
       << ",index_details.open=" << msg.fields.index_details.open.get().value()
       << ",index_details.high=" << msg.fields.index_details.high.get().value()
       << ",index_details.low=" << msg.fields.index_details.low.get().value()
       << ",index_details.last=" << msg.fields.index_details.last.get().value()
       << ",index_details.close=" << msg.fields.index_details.close.get().value()
       << ",index_details.prev_close=" << msg.fields.index_details.prev_close.get().value()
       << ",index_details.life_high=" << msg.fields.index_details.life_high.get().value()
       << ",index_details.life_low=" << msg.fields.index_details.life_low.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const global_contracts_message& msg) {
    os << "contracts_details.token=" << msg.fields.contracts_details.token.get().value()
       << ",contracts_details.nse_symbol=\"" << msg.fields.contracts_details.nse_symbol.get_trimmed().value() << '"'
       << ",contracts_details.instrument_name=\"" << msg.fields.contracts_details.instrument_name.get_trimmed().value() << '"'
       << ",contracts_details.exp_day=" << msg.fields.contracts_details.exp_day.get().value()
       << ",contracts_details.exp_month=" << msg.fields.contracts_details.exp_month.get().value()
       << ",contracts_details.exp_year=" << msg.fields.contracts_details.exp_year.get().value()
       << ",contracts_details.option_type=\"" << (msg.fields.contracts_details.option_type.get_trimmed().has_value() ? msg.fields.contracts_details.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",contracts_details.strike_price=" << msg.fields.contracts_details.strike_price.get().value()
       << ",contracts_details.bid_price=" << msg.fields.contracts_details.bid_price.get().value()
       << ",contracts_details.ask_price=" << msg.fields.contracts_details.ask_price.get().value()
       << ",contracts_details.bid_size=" << msg.fields.contracts_details.bid_size.get().value()
       << ",contracts_details.ask_size=" << msg.fields.contracts_details.ask_size.get().value()
       << ",contracts_details.open=" << msg.fields.contracts_details.open.get().value()
       << ",contracts_details.high=" << msg.fields.contracts_details.high.get().value()
       << ",contracts_details.low=" << msg.fields.contracts_details.low.get().value()
       << ",contracts_details.last=" << msg.fields.contracts_details.last.get().value()
       << ",contracts_details.close=" << msg.fields.contracts_details.close.get().value()
       << ",contracts_details.prev_close=" << msg.fields.contracts_details.prev_close.get().value()
       << ",contracts_details.limit_high=" << msg.fields.contracts_details.limit_high.get().value()
       << ",contracts_details.limit_low=" << msg.fields.contracts_details.limit_low.get().value()
       << ",contracts_details.total_trades=" << msg.fields.contracts_details.total_trades.get().value()
       << ",contracts_details.open_interest_double=" << msg.fields.contracts_details.open_interest_double.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const box_sign_on_request_out_message& msg) {
    os << "box_id=" << msg.fields.box_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const contingency_broadcast_message& msg) {
    os << "stream_number=" << msg.fields.stream_number.get().value()
       << ",outage_status=\"" << nnfdirect_orderentry::outage_status::to_string(msg.fields.outage_status.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const collateral_user_status_change_response_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",col_user_bit=\"" << msg.fields.col_user_bit.get().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const user_trade_modify_cancel_status_change_response_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       << ",trd_mod_cxl_bit=\"" << msg.fields.trd_mod_cxl_bit.get().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const user_address_unlock_confirm_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const user_address_unlock_approve_message& msg) {
    os << "user_id=" << msg.fields.user_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const giveup_confirmation_message& msg) {
    os << "reason_code=\"" << (msg.fields.reason_code.get().has_value() ? nnfdirect_orderentry::reason_code::to_string(msg.fields.reason_code.get().value()) : std::string_view("null")) << '"'
       << ",giveup.order_number=" << msg.fields.giveup.order_number.get().value()
       << ",giveup.fill_number=" << msg.fields.giveup.fill_number.get().value()
       << ",giveup.instrument_name=\"" << msg.fields.giveup.instrument_name.get_trimmed().value() << '"'
       << ",giveup.symbol=\"" << msg.fields.giveup.symbol.get_trimmed().value() << '"'
       << ",giveup.expiry_date=" << msg.fields.giveup.expiry_date.get().value()
       << ",giveup.strike_price=" << msg.fields.giveup.strike_price.get().value()
       << ",giveup.option_type=\"" << (msg.fields.giveup.option_type.get_trimmed().has_value() ? msg.fields.giveup.option_type.get_trimmed().value() : std::string_view("null")) << '"'
       << ",giveup.ca_level=" << msg.fields.giveup.ca_level.get().value()
       << ",giveup.fill_volume=" << msg.fields.giveup.fill_volume.get().value()
       << ",giveup.fill_price=" << msg.fields.giveup.fill_price.get().value()
       << ",giveup.broker_id=\"" << (msg.fields.giveup.broker_id.get_trimmed().has_value() ? msg.fields.giveup.broker_id.get_trimmed().value() : std::string_view("null")) << '"'
       << ",giveup.buy_sell=\"" << nnfdirect_orderentry::buy_sell::to_string(msg.fields.giveup.buy_sell.get().value()) << '"'
       << ",giveup.book_type=\"" << nnfdirect_orderentry::book_type::to_string(msg.fields.giveup.book_type.get().value()) << '"'
       << ",giveup.last_modified_date_time=" << msg.fields.giveup.last_modified_date_time.get().value()
       << ",giveup.initiated_by_control=\"" << msg.fields.giveup.initiated_by_control.get().value() << '"'
       << ",giveup.open_close=\"" << msg.fields.giveup.open_close.get().value() << '"'
       << ",giveup.participant=\"" << msg.fields.giveup.participant.get_trimmed().value() << '"'
       << ",giveup.giveup_flag=\"" << msg.fields.giveup.giveup_flag.get().value() << '"'
       << ",giveup.deleted=\"" << msg.fields.giveup.deleted.get().value() << '"'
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
