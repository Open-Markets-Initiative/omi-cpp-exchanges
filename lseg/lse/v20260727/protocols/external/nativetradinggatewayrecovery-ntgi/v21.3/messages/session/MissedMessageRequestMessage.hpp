#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/AppId.hpp"
#include "../../types/LastMsgSeqNum.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Missed Message Request Message
struct missed_message_request_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::app_id app_id;
        ntgi_nativetradinggatewayrecovery::last_msg_seq_num last_msg_seq_num;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::missed_message_request_message};

    fields_type fields;

    // parse method
    static missed_message_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<missed_message_request_message*>(buffer);
    }

    // parse method const
    static const missed_message_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const missed_message_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(missed_message_request_message::fields_type, app_id) == 0, "unexpected offset of missed_message_request_message::fields_type::app_id");
static_assert(offsetof(missed_message_request_message::fields_type, last_msg_seq_num) == 1, "unexpected offset of missed_message_request_message::fields_type::last_msg_seq_num");
static_assert(sizeof(missed_message_request_message::fields_type) == 5, "unexpected sizeof missed_message_request_message::fields_type");
static_assert(sizeof(missed_message_request_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 5, "unexpected sizeof missed_message_request_message");

#pragma pack(pop)
}
