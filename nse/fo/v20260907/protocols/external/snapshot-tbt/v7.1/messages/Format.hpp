#pragma once

#include <ostream>
#include <string_view>

#include "application/NewOrderMessage.hpp"
#include "application/NewSpreadOrderMessage.hpp"
#include "application/OrderBookSnapshotRecoveryRequestMessage.hpp"
#include "application/OrderBookSnapshotRecoveryResponseMessage.hpp"
#include "../structs/SnapshotHeader.hpp"
#include "../structs/StreamHeader.hpp"
#include "../structs/Message.hpp"

namespace nseindia::nsefo::snapshot::tbt::v7_1 {

namespace tbt_snapshot = ::nseindia::nsefo::snapshot::tbt::v7_1;

inline std::ostream& operator<<(std::ostream& os, const snapshot_header& value) {
    os << "trans_code=" << value.trans_code.get().value()
       << ",size=" << value.size.get().value()
       << ",number_of_records=" << value.number_of_records.get().value()
       << ",last_sequence_number=" << value.last_sequence_number.get().value()
       << ",stream_id=" << value.stream_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const stream_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",stream_id=" << value.stream_id.get().value()
       << ",sequence_number=" << value.sequence_number.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message& value) {
    os << "message_type=\"" << tbt_snapshot::message_type::to_string(value.message_type.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const new_order_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_snapshot::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const new_spread_order_message& msg) {
    os << "timestamp=" << msg.fields.timestamp.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",token=" << msg.fields.token.get().value()
       << ",order_type=\"" << tbt_snapshot::order_type::to_string(msg.fields.order_type.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",quantity=" << msg.fields.quantity.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_book_snapshot_recovery_request_message& msg) {
    os << "stream_id=" << msg.fields.stream_id.get().value()
       << ",start_sequence_number=" << msg.fields.start_sequence_number.get().value()
       << ",end_sequence_number=" << msg.fields.end_sequence_number.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_book_snapshot_recovery_response_message& msg) {
    os << "request_status=\"" << tbt_snapshot::request_status::to_string(msg.fields.request_status.get().value()) << '"'
       ;
    return os;
}

}
