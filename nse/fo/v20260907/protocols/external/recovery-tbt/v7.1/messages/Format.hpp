#pragma once

#include <ostream>
#include <string_view>

#include "application/NewOrderMessage.hpp"
#include "application/OrderModificationMessage.hpp"
#include "application/OrderCancellationMessage.hpp"
#include "application/TradeMessage.hpp"
#include "application/NewSpreadOrderMessage.hpp"
#include "application/SpreadOrderModificationMessage.hpp"
#include "application/SpreadOrderCancellationMessage.hpp"
#include "application/SpreadTradeMessage.hpp"
#include "application/TradeCancelMessage.hpp"
#include "application/HeartbeatMessage.hpp"
#include "application/TickDataRecoveryResponseMessage.hpp"
#include "application/TickDataRecoveryRequestMessage.hpp"
#include "../structs/StreamHeader.hpp"
#include "../structs/Message.hpp"

namespace nseindia::nsefo::recovery::tbt::v7_1 {

namespace tbt_recovery = ::nseindia::nsefo::recovery::tbt::v7_1;

inline std::ostream& operator<<(std::ostream& os, const stream_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",stream_id=" << value.stream_id.get().value()
       << ",sequence_number=" << value.sequence_number.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message& value) {
    os << "message_type=\"" << tbt_recovery::message_type::to_string(value.message_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const new_order_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_recovery::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_modification_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_recovery::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_cancellation_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_recovery::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",buy_order_id=" << msg.fields.buy_order_id.get().value()
       << ",sell_order_id=" << msg.fields.sell_order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",trade_price=" << msg.fields.trade_price.get().value()
       << ",trade_quantity=" << msg.fields.trade_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const new_spread_order_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_recovery::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const spread_order_modification_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_recovery::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const spread_order_cancellation_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_recovery::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const spread_trade_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",buy_order_id=" << msg.fields.buy_order_id.get().value()
       << ",sell_order_id=" << msg.fields.sell_order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",trade_price=" << msg.fields.trade_price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trade_cancel_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",buy_order_id=" << msg.fields.buy_order_id.get().value()
       << ",sell_order_id=" << msg.fields.sell_order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",trade_price=" << msg.fields.trade_price.get().value()
       << ",trade_quantity=" << msg.fields.trade_quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const heartbeat_message& msg) {
    os << "last_sequence_no=" << msg.fields.last_sequence_no.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const tick_data_recovery_response_message& msg) {
    os << "request_status=\"" << tbt_recovery::request_status::to_string(msg.fields.request_status.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const tick_data_recovery_request_message& msg) {
    os << "stream_id=" << msg.fields.stream_id.get().value()
       << ",start_sequence_number=" << msg.fields.start_sequence_number.get().value()
       << ",end_sequence_number=" << msg.fields.end_sequence_number.get().value()
       ;
    return os;
}

}
