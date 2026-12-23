#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/OriginalClientOrderId.hpp"
#include "../../types/OrderId.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/Reserved1.hpp"
#include "../../types/SecondReserved1.hpp"
#include "../../types/Side.hpp"
#include "../../types/RfqId.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

namespace ntgi_nativetradinggateway = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;

#pragma pack(push, 1)

// Order Cancel Request Message
struct order_cancel_request_message {

    struct fields_type {
        ntgi_nativetradinggateway::client_order_id client_order_id;
        ntgi_nativetradinggateway::original_client_order_id original_client_order_id;
        ntgi_nativetradinggateway::order_id order_id;
        ntgi_nativetradinggateway::instrument_id instrument_id;
        ntgi_nativetradinggateway::reserved_1 reserved_1;
        ntgi_nativetradinggateway::second_reserved_1 second_reserved_1;
        ntgi_nativetradinggateway::side side;
        ntgi_nativetradinggateway::rfq_id rfq_id;
    };

    ntgi_nativetradinggateway::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggateway::message_header) + sizeof(fields_type) - 3), message_type::enum_type::order_cancel_request_message};

    fields_type fields;

    // parse method
    static order_cancel_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_cancel_request_message*>(buffer);
    }

    // parse method const
    static const order_cancel_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_cancel_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_cancel_request_message::fields_type, client_order_id) == 0, "unexpected offset of order_cancel_request_message::fields_type::client_order_id");
static_assert(offsetof(order_cancel_request_message::fields_type, original_client_order_id) == 20, "unexpected offset of order_cancel_request_message::fields_type::original_client_order_id");
static_assert(offsetof(order_cancel_request_message::fields_type, order_id) == 40, "unexpected offset of order_cancel_request_message::fields_type::order_id");
static_assert(offsetof(order_cancel_request_message::fields_type, instrument_id) == 52, "unexpected offset of order_cancel_request_message::fields_type::instrument_id");
static_assert(offsetof(order_cancel_request_message::fields_type, reserved_1) == 56, "unexpected offset of order_cancel_request_message::fields_type::reserved_1");
static_assert(offsetof(order_cancel_request_message::fields_type, second_reserved_1) == 57, "unexpected offset of order_cancel_request_message::fields_type::second_reserved_1");
static_assert(offsetof(order_cancel_request_message::fields_type, side) == 58, "unexpected offset of order_cancel_request_message::fields_type::side");
static_assert(offsetof(order_cancel_request_message::fields_type, rfq_id) == 59, "unexpected offset of order_cancel_request_message::fields_type::rfq_id");
static_assert(sizeof(order_cancel_request_message::fields_type) == 69, "unexpected sizeof order_cancel_request_message::fields_type");
static_assert(sizeof(order_cancel_request_message) == sizeof(ntgi_nativetradinggateway::message_header) + 69, "unexpected sizeof order_cancel_request_message");

#pragma pack(pop)
}
