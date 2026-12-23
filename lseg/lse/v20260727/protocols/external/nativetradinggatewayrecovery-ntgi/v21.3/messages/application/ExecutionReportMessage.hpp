#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/AppId.hpp"
#include "../../types/SequenceNo.hpp"
#include "../../types/ExecutionId.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/ExecType.hpp"
#include "../../types/ExecutionReportRefId.hpp"
#include "../../types/ExecutionReportOrderStatus.hpp"
#include "../../types/OrderRejectCode.hpp"
#include "../../types/ExecutedPrice.hpp"
#include "../../types/ExecutedQty.hpp"
#include "../../types/LeavesQty.hpp"
#include "../../types/WaiverFlagsPostTradeFlags.hpp"
#include "../../types/DisplayQty.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/RestatementReason.hpp"
#include "../../types/ExecutionReportPeggedExecInst.hpp"
#include "../../types/Side.hpp"
#include "../../types/OwnerType.hpp"
#include "../../types/Reserved7.hpp"
#include "../../types/Counterparty.hpp"
#include "../../types/TradeLiquidityIndicator.hpp"
#include "../../types/TradeMatchId.hpp"
#include "../../structs/TransactTime.hpp"
#include "../../types/LastMarket.hpp"
#include "../../types/TypeOfTrade.hpp"
#include "../../types/Capacity.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/PublicOrderId.hpp"
#include "../../types/MinimumQuantity.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Execution Report Message
struct execution_report_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::app_id app_id;
        ntgi_nativetradinggatewayrecovery::sequence_no sequence_no;
        ntgi_nativetradinggatewayrecovery::execution_id execution_id;
        ntgi_nativetradinggatewayrecovery::client_order_id client_order_id;
        ntgi_nativetradinggatewayrecovery::order_id order_id;
        ntgi_nativetradinggatewayrecovery::exec_type exec_type;
        ntgi_nativetradinggatewayrecovery::execution_report_ref_id execution_report_ref_id;
        ntgi_nativetradinggatewayrecovery::execution_report_order_status execution_report_order_status;
        ntgi_nativetradinggatewayrecovery::order_reject_code order_reject_code;
        ntgi_nativetradinggatewayrecovery::executed_price executed_price;
        ntgi_nativetradinggatewayrecovery::executed_qty executed_qty;
        ntgi_nativetradinggatewayrecovery::leaves_qty leaves_qty;
        ntgi_nativetradinggatewayrecovery::waiver_flags_post_trade_flags waiver_flags_post_trade_flags;
        ntgi_nativetradinggatewayrecovery::display_qty display_qty;
        ntgi_nativetradinggatewayrecovery::instrument_id instrument_id;
        ntgi_nativetradinggatewayrecovery::restatement_reason restatement_reason;
        ntgi_nativetradinggatewayrecovery::execution_report_pegged_exec_inst execution_report_pegged_exec_inst;
        ntgi_nativetradinggatewayrecovery::side side;
        ntgi_nativetradinggatewayrecovery::owner_type owner_type;
        ntgi_nativetradinggatewayrecovery::reserved_7 reserved_7;
        ntgi_nativetradinggatewayrecovery::counterparty counterparty;
        ntgi_nativetradinggatewayrecovery::trade_liquidity_indicator trade_liquidity_indicator;
        ntgi_nativetradinggatewayrecovery::trade_match_id trade_match_id;
        ntgi_nativetradinggatewayrecovery::transact_time transact_time;
        ntgi_nativetradinggatewayrecovery::last_market last_market;
        ntgi_nativetradinggatewayrecovery::type_of_trade type_of_trade;
        ntgi_nativetradinggatewayrecovery::capacity capacity;
        ntgi_nativetradinggatewayrecovery::reserved_1 reserved_1;
        ntgi_nativetradinggatewayrecovery::public_order_id public_order_id;
        ntgi_nativetradinggatewayrecovery::minimum_quantity minimum_quantity;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::execution_report_message};

    fields_type fields;

    // parse method
    static execution_report_message* parse(std::byte* buffer) {
        return reinterpret_cast<execution_report_message*>(buffer);
    }

    // parse method const
    static const execution_report_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const execution_report_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(execution_report_message::fields_type, app_id) == 0, "unexpected offset of execution_report_message::fields_type::app_id");
static_assert(offsetof(execution_report_message::fields_type, sequence_no) == 1, "unexpected offset of execution_report_message::fields_type::sequence_no");
static_assert(offsetof(execution_report_message::fields_type, execution_id) == 5, "unexpected offset of execution_report_message::fields_type::execution_id");
static_assert(offsetof(execution_report_message::fields_type, client_order_id) == 17, "unexpected offset of execution_report_message::fields_type::client_order_id");
static_assert(offsetof(execution_report_message::fields_type, order_id) == 37, "unexpected offset of execution_report_message::fields_type::order_id");
static_assert(offsetof(execution_report_message::fields_type, exec_type) == 49, "unexpected offset of execution_report_message::fields_type::exec_type");
static_assert(offsetof(execution_report_message::fields_type, execution_report_ref_id) == 50, "unexpected offset of execution_report_message::fields_type::execution_report_ref_id");
static_assert(offsetof(execution_report_message::fields_type, execution_report_order_status) == 62, "unexpected offset of execution_report_message::fields_type::execution_report_order_status");
static_assert(offsetof(execution_report_message::fields_type, order_reject_code) == 63, "unexpected offset of execution_report_message::fields_type::order_reject_code");
static_assert(offsetof(execution_report_message::fields_type, executed_price) == 67, "unexpected offset of execution_report_message::fields_type::executed_price");
static_assert(offsetof(execution_report_message::fields_type, executed_qty) == 75, "unexpected offset of execution_report_message::fields_type::executed_qty");
static_assert(offsetof(execution_report_message::fields_type, leaves_qty) == 79, "unexpected offset of execution_report_message::fields_type::leaves_qty");
static_assert(offsetof(execution_report_message::fields_type, waiver_flags_post_trade_flags) == 83, "unexpected offset of execution_report_message::fields_type::waiver_flags_post_trade_flags");
static_assert(offsetof(execution_report_message::fields_type, display_qty) == 84, "unexpected offset of execution_report_message::fields_type::display_qty");
static_assert(offsetof(execution_report_message::fields_type, instrument_id) == 88, "unexpected offset of execution_report_message::fields_type::instrument_id");
static_assert(offsetof(execution_report_message::fields_type, restatement_reason) == 92, "unexpected offset of execution_report_message::fields_type::restatement_reason");
static_assert(offsetof(execution_report_message::fields_type, execution_report_pegged_exec_inst) == 93, "unexpected offset of execution_report_message::fields_type::execution_report_pegged_exec_inst");
static_assert(offsetof(execution_report_message::fields_type, side) == 94, "unexpected offset of execution_report_message::fields_type::side");
static_assert(offsetof(execution_report_message::fields_type, owner_type) == 95, "unexpected offset of execution_report_message::fields_type::owner_type");
static_assert(offsetof(execution_report_message::fields_type, reserved_7) == 96, "unexpected offset of execution_report_message::fields_type::reserved_7");
static_assert(offsetof(execution_report_message::fields_type, counterparty) == 103, "unexpected offset of execution_report_message::fields_type::counterparty");
static_assert(offsetof(execution_report_message::fields_type, trade_liquidity_indicator) == 114, "unexpected offset of execution_report_message::fields_type::trade_liquidity_indicator");
static_assert(offsetof(execution_report_message::fields_type, trade_match_id) == 115, "unexpected offset of execution_report_message::fields_type::trade_match_id");
static_assert(offsetof(execution_report_message::fields_type, transact_time) == 123, "unexpected offset of execution_report_message::fields_type::transact_time");
static_assert(offsetof(execution_report_message::fields_type, last_market) == 131, "unexpected offset of execution_report_message::fields_type::last_market");
static_assert(offsetof(execution_report_message::fields_type, type_of_trade) == 132, "unexpected offset of execution_report_message::fields_type::type_of_trade");
static_assert(offsetof(execution_report_message::fields_type, capacity) == 133, "unexpected offset of execution_report_message::fields_type::capacity");
static_assert(offsetof(execution_report_message::fields_type, reserved_1) == 134, "unexpected offset of execution_report_message::fields_type::reserved_1");
static_assert(offsetof(execution_report_message::fields_type, public_order_id) == 135, "unexpected offset of execution_report_message::fields_type::public_order_id");
static_assert(offsetof(execution_report_message::fields_type, minimum_quantity) == 147, "unexpected offset of execution_report_message::fields_type::minimum_quantity");
static_assert(sizeof(execution_report_message::fields_type) == 151, "unexpected sizeof execution_report_message::fields_type");
static_assert(sizeof(execution_report_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 151, "unexpected sizeof execution_report_message");

#pragma pack(pop)
}
