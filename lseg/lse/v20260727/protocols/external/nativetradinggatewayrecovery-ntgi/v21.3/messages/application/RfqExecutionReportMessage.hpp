#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/ExecutionId.hpp"
#include "../../types/RfqId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/ExecutionType.hpp"
#include "../../types/TradeMatchId.hpp"
#include "../../types/Side.hpp"
#include "../../types/ExecutedQuantity.hpp"
#include "../../types/ExecutedPrice.hpp"
#include "../../structs/TransactTime.hpp"
#include "../../types/Reserved8.hpp"
#include "../../types/SecondReserved8.hpp"
#include "../../types/RfqExecutionReportOrderStatus.hpp"
#include "../../types/LeavesQuantity.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/ThirdReserved8.hpp"
#include "../../types/FourthReserved8.hpp"
#include "../../types/ContraFirm.hpp"
#include "../../types/Capacity.hpp"
#include "../../types/ClearingAccount.hpp"
#include "../../types/WaiverFlags.hpp"
#include "../../types/ExecutionReportRefId.hpp"
#include "../../types/ContraOrderBook.hpp"
#include "../../types/AvgPx.hpp"
#include "../../types/LastMarket.hpp"
#include "../../types/Reserved7.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Rfq Execution Report Message
struct rfq_execution_report_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::execution_id execution_id;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
        ntgi_nativetradinggatewayrecovery::order_id order_id;
        ntgi_nativetradinggatewayrecovery::execution_type execution_type;
        ntgi_nativetradinggatewayrecovery::trade_match_id trade_match_id;
        ntgi_nativetradinggatewayrecovery::side side;
        ntgi_nativetradinggatewayrecovery::executed_quantity executed_quantity;
        ntgi_nativetradinggatewayrecovery::executed_price executed_price;
        ntgi_nativetradinggatewayrecovery::transact_time transact_time;
        ntgi_nativetradinggatewayrecovery::reserved_8 reserved_8;
        ntgi_nativetradinggatewayrecovery::second_reserved_8 second_reserved_8;
        ntgi_nativetradinggatewayrecovery::rfq_execution_report_order_status rfq_execution_report_order_status;
        ntgi_nativetradinggatewayrecovery::leaves_quantity leaves_quantity;
        ntgi_nativetradinggatewayrecovery::instrument_id instrument_id;
        ntgi_nativetradinggatewayrecovery::third_reserved_8 third_reserved_8;
        ntgi_nativetradinggatewayrecovery::fourth_reserved_8 fourth_reserved_8;
        ntgi_nativetradinggatewayrecovery::contra_firm contra_firm;
        ntgi_nativetradinggatewayrecovery::capacity capacity;
        ntgi_nativetradinggatewayrecovery::clearing_account clearing_account;
        ntgi_nativetradinggatewayrecovery::waiver_flags waiver_flags;
        ntgi_nativetradinggatewayrecovery::execution_report_ref_id execution_report_ref_id;
        ntgi_nativetradinggatewayrecovery::contra_order_book contra_order_book;
        ntgi_nativetradinggatewayrecovery::avg_px avg_px;
        ntgi_nativetradinggatewayrecovery::last_market last_market;
        ntgi_nativetradinggatewayrecovery::reserved_7 reserved_7;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::rfq_execution_report_message};

    fields_type fields;

    // parse method
    static rfq_execution_report_message* parse(std::byte* buffer) {
        return reinterpret_cast<rfq_execution_report_message*>(buffer);
    }

    // parse method const
    static const rfq_execution_report_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const rfq_execution_report_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(rfq_execution_report_message::fields_type, partition_id) == 0, "unexpected offset of rfq_execution_report_message::fields_type::partition_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, sequence_number) == 1, "unexpected offset of rfq_execution_report_message::fields_type::sequence_number");
static_assert(offsetof(rfq_execution_report_message::fields_type, execution_id) == 5, "unexpected offset of rfq_execution_report_message::fields_type::execution_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, rfq_id) == 17, "unexpected offset of rfq_execution_report_message::fields_type::rfq_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, order_id) == 27, "unexpected offset of rfq_execution_report_message::fields_type::order_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, execution_type) == 39, "unexpected offset of rfq_execution_report_message::fields_type::execution_type");
static_assert(offsetof(rfq_execution_report_message::fields_type, trade_match_id) == 40, "unexpected offset of rfq_execution_report_message::fields_type::trade_match_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, side) == 48, "unexpected offset of rfq_execution_report_message::fields_type::side");
static_assert(offsetof(rfq_execution_report_message::fields_type, executed_quantity) == 49, "unexpected offset of rfq_execution_report_message::fields_type::executed_quantity");
static_assert(offsetof(rfq_execution_report_message::fields_type, executed_price) == 53, "unexpected offset of rfq_execution_report_message::fields_type::executed_price");
static_assert(offsetof(rfq_execution_report_message::fields_type, transact_time) == 61, "unexpected offset of rfq_execution_report_message::fields_type::transact_time");
static_assert(offsetof(rfq_execution_report_message::fields_type, reserved_8) == 69, "unexpected offset of rfq_execution_report_message::fields_type::reserved_8");
static_assert(offsetof(rfq_execution_report_message::fields_type, second_reserved_8) == 77, "unexpected offset of rfq_execution_report_message::fields_type::second_reserved_8");
static_assert(offsetof(rfq_execution_report_message::fields_type, rfq_execution_report_order_status) == 85, "unexpected offset of rfq_execution_report_message::fields_type::rfq_execution_report_order_status");
static_assert(offsetof(rfq_execution_report_message::fields_type, leaves_quantity) == 86, "unexpected offset of rfq_execution_report_message::fields_type::leaves_quantity");
static_assert(offsetof(rfq_execution_report_message::fields_type, instrument_id) == 90, "unexpected offset of rfq_execution_report_message::fields_type::instrument_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, third_reserved_8) == 94, "unexpected offset of rfq_execution_report_message::fields_type::third_reserved_8");
static_assert(offsetof(rfq_execution_report_message::fields_type, fourth_reserved_8) == 102, "unexpected offset of rfq_execution_report_message::fields_type::fourth_reserved_8");
static_assert(offsetof(rfq_execution_report_message::fields_type, contra_firm) == 110, "unexpected offset of rfq_execution_report_message::fields_type::contra_firm");
static_assert(offsetof(rfq_execution_report_message::fields_type, capacity) == 121, "unexpected offset of rfq_execution_report_message::fields_type::capacity");
static_assert(offsetof(rfq_execution_report_message::fields_type, clearing_account) == 122, "unexpected offset of rfq_execution_report_message::fields_type::clearing_account");
static_assert(offsetof(rfq_execution_report_message::fields_type, waiver_flags) == 123, "unexpected offset of rfq_execution_report_message::fields_type::waiver_flags");
static_assert(offsetof(rfq_execution_report_message::fields_type, execution_report_ref_id) == 124, "unexpected offset of rfq_execution_report_message::fields_type::execution_report_ref_id");
static_assert(offsetof(rfq_execution_report_message::fields_type, contra_order_book) == 136, "unexpected offset of rfq_execution_report_message::fields_type::contra_order_book");
static_assert(offsetof(rfq_execution_report_message::fields_type, avg_px) == 137, "unexpected offset of rfq_execution_report_message::fields_type::avg_px");
static_assert(offsetof(rfq_execution_report_message::fields_type, last_market) == 145, "unexpected offset of rfq_execution_report_message::fields_type::last_market");
static_assert(offsetof(rfq_execution_report_message::fields_type, reserved_7) == 146, "unexpected offset of rfq_execution_report_message::fields_type::reserved_7");
static_assert(sizeof(rfq_execution_report_message::fields_type) == 153, "unexpected sizeof rfq_execution_report_message::fields_type");
static_assert(sizeof(rfq_execution_report_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 153, "unexpected sizeof rfq_execution_report_message");

#pragma pack(pop)
}
