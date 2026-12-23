#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/RejectCode.hpp"
#include "../../types/RejectReason.hpp"
#include "../../types/RejectedMessageType.hpp"
#include "../../types/ClientOrderId.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Reject Message
struct reject_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::reject_code reject_code;
        ntgi_nativetradinggatewayrecovery::reject_reason reject_reason;
        ntgi_nativetradinggatewayrecovery::rejected_message_type rejected_message_type;
        ntgi_nativetradinggatewayrecovery::client_order_id client_order_id;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::reject_message};

    fields_type fields;

    // parse method
    static reject_message* parse(std::byte* buffer) {
        return reinterpret_cast<reject_message*>(buffer);
    }

    // parse method const
    static const reject_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const reject_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(reject_message::fields_type, reject_code) == 0, "unexpected offset of reject_message::fields_type::reject_code");
static_assert(offsetof(reject_message::fields_type, reject_reason) == 4, "unexpected offset of reject_message::fields_type::reject_reason");
static_assert(offsetof(reject_message::fields_type, rejected_message_type) == 34, "unexpected offset of reject_message::fields_type::rejected_message_type");
static_assert(offsetof(reject_message::fields_type, client_order_id) == 35, "unexpected offset of reject_message::fields_type::client_order_id");
static_assert(sizeof(reject_message::fields_type) == 55, "unexpected sizeof reject_message::fields_type");
static_assert(sizeof(reject_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 55, "unexpected sizeof reject_message");

#pragma pack(pop)
}
