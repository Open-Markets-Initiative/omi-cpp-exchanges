#pragma once

#include <ostream>
#include <string_view>

#include "SnapshotRequestMessage.hpp"
#include "ErrorResponseMessage.hpp"
#include "SnapshotStartMessage.hpp"
#include "SnapshotDataMessage.hpp"
#include "SystemEventMessage.hpp"
#include "SecurityDirectoryMessage.hpp"
#include "TradingStatusMessage.hpp"
#include "PriceLevelBuyUpdateMessage.hpp"
#include "PriceLevelSellUpdateMessage.hpp"
#include "TradeReportMessage.hpp"
#include "SnapshotEndMessage.hpp"
#include "../json/messages/snapshot_data_message_json.hpp"

namespace iex::iexequities::deep::snap::v1_6 {

namespace snap_deep = ::iex::iexequities::deep::snap::v1_6;

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",message_type=\"" << snap_deep::message_type::to_string(value.message_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const snapshot_request_message& msg) {
    os << "authentication_token=\"" << msg.fields.authentication_token.get_trimmed().value() << '"'
       << ",channel_id=" << msg.fields.channel_id.get().value()
       << ",session_id=" << msg.fields.session_id.get().value()
       << ",minimum_sequence_number=" << msg.fields.minimum_sequence_number.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const error_response_message& msg) {
    os << "reject_reason_code=\"" << snap_deep::reject_reason_code::to_string(msg.fields.reject_reason_code.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const snapshot_start_message& msg) {
    os << "snapshot_length=" << msg.fields.snapshot_length.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const snapshot_data_message& msg) {
    os << "iextp_header.version=" << static_cast<unsigned>(msg.fields.iextp_header.version.get().value())
       << ",iextp_header.message_protocol_id=" << msg.fields.iextp_header.message_protocol_id.get().value()
       << ",iextp_header.channel_id=" << msg.fields.iextp_header.channel_id.get().value()
       << ",iextp_header.session_id=" << msg.fields.iextp_header.session_id.get().value()
       << ",iextp_header.payload_length=" << msg.fields.iextp_header.payload_length.get().value()
       << ",iextp_header.message_count=" << msg.fields.iextp_header.message_count.get().value()
       << ",iextp_header.stream_offset=" << msg.fields.iextp_header.stream_offset.get().value()
       << ",iextp_header.first_message_sequence_number=" << msg.fields.iextp_header.first_message_sequence_number.get().value()
       << ",iextp_header.send_time=" << msg.fields.iextp_header.send_time.get().value()
       << ",iex_tp_message_block_length=" << msg.fields.iex_tp_message_block_length.get().value()
       << ",iex_tp_message_length=" << msg.fields.iex_tp_message_length.get().value()
       << ",iex_tp_message_type=\"" << snap_deep::iex_tp_message_type::to_string(msg.fields.iex_tp_message_type.get().value()) << '"'
       << ",tail=" << json::tail_to_json_string(msg)
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const system_event_message& msg) {
    os << "system_event=\"" << snap_deep::system_event::to_string(msg.fields.system_event.get().value()) << '"'
       << ",timestamp=" << msg.fields.timestamp.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const security_directory_message& msg) {
    os << "security_directory_flags=" << static_cast<unsigned>(msg.fields.security_directory_flags.get().value())
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",round_lot_size=" << msg.fields.round_lot_size.get().value()
       << ",adjusted_poc_price=" << msg.fields.adjusted_poc_price.get().value()
       << ",luld_tier=\"" << snap_deep::luld_tier::to_string(msg.fields.luld_tier.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trading_status_message& msg) {
    os << "trading_status=\"" << snap_deep::trading_status::to_string(msg.fields.trading_status.get().value()) << '"'
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",reason=\"" << msg.fields.reason.get_trimmed().value() << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const price_level_buy_update_message& msg) {
    os << "event_flags=\"" << snap_deep::event_flags::to_string(msg.fields.event_flags.get().value()) << '"'
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",size=" << msg.fields.size.get().value()
       << ",price=" << msg.fields.price.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const price_level_sell_update_message& msg) {
    os << "event_flags=\"" << snap_deep::event_flags::to_string(msg.fields.event_flags.get().value()) << '"'
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",size=" << msg.fields.size.get().value()
       << ",price=" << msg.fields.price.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_report_message& msg) {
    os << "sale_condition_flags=" << static_cast<unsigned>(msg.fields.sale_condition_flags.get().value())
       << ",timestamp=" << msg.fields.timestamp.get().value()
       << ",symbol=\"" << msg.fields.symbol.get_trimmed().value() << '"'
       << ",size=" << msg.fields.size.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",trade_id=" << msg.fields.trade_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const snapshot_end_message& msg) {
    os << "snapshot_sequence_number=" << msg.fields.snapshot_sequence_number.get().value()
       ;
    return os;
}

}
