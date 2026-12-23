#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/AppId.hpp"
#include "../../types/SequenceNo.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/CancelRejectReason.hpp"
#include "../../structs/TransactTime.hpp"
#include "../../types/RfqId.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

namespace ntgi_nativetradinggateway = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

#pragma pack(push, 1)

// Order Cancel Reject Message
struct order_cancel_reject_message {

    struct fields_type {
        ntgi_nativetradinggateway::app_id app_id;
        ntgi_nativetradinggateway::sequence_no sequence_no;
        ntgi_nativetradinggateway::client_order_id client_order_id;
        ntgi_nativetradinggateway::order_id order_id;
        ntgi_nativetradinggateway::cancel_reject_reason cancel_reject_reason;
        ntgi_nativetradinggateway::transact_time transact_time;
        ntgi_nativetradinggateway::rfq_id rfq_id;
    };

    ntgi_nativetradinggateway::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggateway::message_header) + sizeof(fields_type) - 3), message_type::enum_type::order_cancel_reject_message};

    fields_type fields;

    // parse method
    static order_cancel_reject_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_cancel_reject_message*>(buffer);
    }

    // parse method const
    static const order_cancel_reject_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_cancel_reject_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_cancel_reject_message::fields_type, app_id) == 0, "unexpected offset of order_cancel_reject_message::fields_type::app_id");
static_assert(offsetof(order_cancel_reject_message::fields_type, sequence_no) == 1, "unexpected offset of order_cancel_reject_message::fields_type::sequence_no");
static_assert(offsetof(order_cancel_reject_message::fields_type, client_order_id) == 5, "unexpected offset of order_cancel_reject_message::fields_type::client_order_id");
static_assert(offsetof(order_cancel_reject_message::fields_type, order_id) == 25, "unexpected offset of order_cancel_reject_message::fields_type::order_id");
static_assert(offsetof(order_cancel_reject_message::fields_type, cancel_reject_reason) == 37, "unexpected offset of order_cancel_reject_message::fields_type::cancel_reject_reason");
static_assert(offsetof(order_cancel_reject_message::fields_type, transact_time) == 41, "unexpected offset of order_cancel_reject_message::fields_type::transact_time");
static_assert(offsetof(order_cancel_reject_message::fields_type, rfq_id) == 49, "unexpected offset of order_cancel_reject_message::fields_type::rfq_id");
static_assert(sizeof(order_cancel_reject_message::fields_type) == 59, "unexpected sizeof order_cancel_reject_message::fields_type");
static_assert(sizeof(order_cancel_reject_message) == sizeof(ntgi_nativetradinggateway::message_header) + 59, "unexpected sizeof order_cancel_reject_message");

#pragma pack(pop)
}
