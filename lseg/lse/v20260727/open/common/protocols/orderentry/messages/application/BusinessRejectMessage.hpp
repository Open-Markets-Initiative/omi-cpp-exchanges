#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/AppId.hpp"
#include "../../types/SequenceNo.hpp"
#include "../../types/RejectCode.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/OrderId.hpp"
#include "../../structs/TransactTime.hpp"
#include "../../types/Reserved10.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

namespace ntgi_nativetradinggateway = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

#pragma pack(push, 1)

// Business Reject Message
struct business_reject_message {

    struct fields_type {
        ntgi_nativetradinggateway::app_id app_id;
        ntgi_nativetradinggateway::sequence_no sequence_no;
        ntgi_nativetradinggateway::reject_code reject_code;
        ntgi_nativetradinggateway::client_order_id client_order_id;
        ntgi_nativetradinggateway::order_id order_id;
        ntgi_nativetradinggateway::transact_time transact_time;
        ntgi_nativetradinggateway::reserved_10 reserved_10;
    };

    ntgi_nativetradinggateway::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggateway::message_header) + sizeof(fields_type) - 3), message_type::enum_type::business_reject_message};

    fields_type fields;

    // parse method
    static business_reject_message* parse(std::byte* buffer) {
        return reinterpret_cast<business_reject_message*>(buffer);
    }

    // parse method const
    static const business_reject_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const business_reject_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(business_reject_message::fields_type, app_id) == 0, "unexpected offset of business_reject_message::fields_type::app_id");
static_assert(offsetof(business_reject_message::fields_type, sequence_no) == 1, "unexpected offset of business_reject_message::fields_type::sequence_no");
static_assert(offsetof(business_reject_message::fields_type, reject_code) == 5, "unexpected offset of business_reject_message::fields_type::reject_code");
static_assert(offsetof(business_reject_message::fields_type, client_order_id) == 9, "unexpected offset of business_reject_message::fields_type::client_order_id");
static_assert(offsetof(business_reject_message::fields_type, order_id) == 29, "unexpected offset of business_reject_message::fields_type::order_id");
static_assert(offsetof(business_reject_message::fields_type, transact_time) == 41, "unexpected offset of business_reject_message::fields_type::transact_time");
static_assert(offsetof(business_reject_message::fields_type, reserved_10) == 49, "unexpected offset of business_reject_message::fields_type::reserved_10");
static_assert(sizeof(business_reject_message::fields_type) == 59, "unexpected sizeof business_reject_message::fields_type");
static_assert(sizeof(business_reject_message) == sizeof(ntgi_nativetradinggateway::message_header) + 59, "unexpected sizeof business_reject_message");

#pragma pack(pop)
}
