#pragma once

#include <ostream>
#include <string_view>

#include "application/SymbolMappingMessage.hpp"
#include "application/TradingStatusMessage.hpp"
#include "application/AddOrderNonCustomerMessage.hpp"
#include "application/DeleteOrderMessage.hpp"
#include "application/OrderExecutionMessage.hpp"
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

namespace sbe_marketdata = ::iex::iexoptions::marketdata::sbe::v1_04;

inline std::ostream& operator<<(std::ostream& os, const packet_header& value) {
    os << "packet_block_length=" << value.packet_block_length.get().value()
       << ",packet_template_id=" << value.packet_template_id.get().value()
       << ",packet_schema_id=" << value.packet_schema_id.get().value()
       << ",packet_version=" << value.packet_version.get().value()
       << ",channel_id=" << value.channel_id.get().value()
       << ",sequence_number=" << value.sequence_number.get().value()
       << ",sequence_time=" << value.sequence_time.get().value()
       << ",messages_block_length=" << static_cast<unsigned>(value.messages_block_length.get().value())
       << ",message_count=" << static_cast<unsigned>(value.message_count.get().value())
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "block_length=" << value.block_length.get().value()
       << ",template_id=\"" << sbe_marketdata::template_id::to_string(value.template_id.get().value()) << '"'
       << ",schema_id=" << value.schema_id.get().value()
       << ",version=" << value.version.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const symbol_mapping_message& msg) {
    os << "time=" << msg.fields.time.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",osi_symbol=\"" << msg.fields.osi_symbol.get_trimmed().value() << '"'
       << ",trading_ring=" << static_cast<int>(msg.fields.trading_ring.get().value())
       << ",closing_only_series=\"" << sbe_marketdata::closing_only_series::to_string(msg.fields.closing_only_series.get().value()) << '"'
       << ",underlying_id=" << msg.fields.underlying_id.get().value()
       << ",maturity_date=\"" << msg.fields.maturity_date.get_trimmed().value() << '"'
       << ",option_type=\"" << sbe_marketdata::option_type::to_string(msg.fields.option_type.get().value()) << '"'
       << ",strike_price=" << msg.fields.strike_price.get().value()
       << ",orp_enablement=\"" << sbe_marketdata::orp_enablement::to_string(msg.fields.orp_enablement.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const trading_status_message& msg) {
    os << "time=" << msg.fields.time.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",trading_status=\"" << sbe_marketdata::trading_status::to_string(msg.fields.trading_status.get().value()) << '"'
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const add_order_non_customer_message& msg) {
    os << "time=" << msg.fields.time.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",side=\"" << sbe_marketdata::side::to_string(msg.fields.side.get().value()) << '"'
       << ",price=" << msg.fields.price.get().value()
       << ",contracts=" << msg.fields.contracts.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const delete_order_message& msg) {
    os << "time=" << msg.fields.time.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const order_execution_message& msg) {
    os << "time=" << msg.fields.time.get().value()
       << ",instrument_id=" << msg.fields.instrument_id.get().value()
       << ",order_id=" << msg.fields.order_id.get().value()
       << ",trade_id=" << msg.fields.trade_id.get().value()
       << ",price=" << msg.fields.price.get().value()
       << ",executed_contracts=" << msg.fields.executed_contracts.get().value()
       << ",remaining_contracts=" << msg.fields.remaining_contracts.get().value()
       << ",trade_condition=\"" << msg.fields.trade_condition.get().value() << '"'
       ;
    return os;
}

}
