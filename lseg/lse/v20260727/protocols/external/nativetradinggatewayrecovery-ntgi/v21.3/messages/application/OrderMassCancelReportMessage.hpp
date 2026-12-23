#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/AppId.hpp"
#include "../../types/SequenceNo.hpp"
#include "../../types/ClientOrderId.hpp"
#include "../../types/MassCancelResponse.hpp"
#include "../../types/MassCancelRejectReason.hpp"
#include "../../types/Reserved4.hpp"
#include "../../structs/TransactTime.hpp"
#include "../../types/Reserved10.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Order Mass Cancel Report Message
struct order_mass_cancel_report_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::app_id app_id;
        ntgi_nativetradinggatewayrecovery::sequence_no sequence_no;
        ntgi_nativetradinggatewayrecovery::client_order_id client_order_id;
        ntgi_nativetradinggatewayrecovery::mass_cancel_response mass_cancel_response;
        ntgi_nativetradinggatewayrecovery::mass_cancel_reject_reason mass_cancel_reject_reason;
        ntgi_nativetradinggatewayrecovery::reserved_4 reserved_4;
        ntgi_nativetradinggatewayrecovery::transact_time transact_time;
        ntgi_nativetradinggatewayrecovery::reserved_10 reserved_10;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::order_mass_cancel_report_message};

    fields_type fields;

    // parse method
    static order_mass_cancel_report_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_mass_cancel_report_message*>(buffer);
    }

    // parse method const
    static const order_mass_cancel_report_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_mass_cancel_report_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_mass_cancel_report_message::fields_type, app_id) == 0, "unexpected offset of order_mass_cancel_report_message::fields_type::app_id");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, sequence_no) == 1, "unexpected offset of order_mass_cancel_report_message::fields_type::sequence_no");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, client_order_id) == 5, "unexpected offset of order_mass_cancel_report_message::fields_type::client_order_id");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, mass_cancel_response) == 25, "unexpected offset of order_mass_cancel_report_message::fields_type::mass_cancel_response");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, mass_cancel_reject_reason) == 26, "unexpected offset of order_mass_cancel_report_message::fields_type::mass_cancel_reject_reason");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, reserved_4) == 30, "unexpected offset of order_mass_cancel_report_message::fields_type::reserved_4");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, transact_time) == 34, "unexpected offset of order_mass_cancel_report_message::fields_type::transact_time");
static_assert(offsetof(order_mass_cancel_report_message::fields_type, reserved_10) == 42, "unexpected offset of order_mass_cancel_report_message::fields_type::reserved_10");
static_assert(sizeof(order_mass_cancel_report_message::fields_type) == 52, "unexpected sizeof order_mass_cancel_report_message::fields_type");
static_assert(sizeof(order_mass_cancel_report_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 52, "unexpected sizeof order_mass_cancel_report_message");

#pragma pack(pop)
}
