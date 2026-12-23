#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/RejectCode.hpp"
#include "../../types/PasswordExpiryDayCount.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Logon Reply Message
struct logon_reply_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::reject_code reject_code;
        ntgi_nativetradinggatewayrecovery::password_expiry_day_count password_expiry_day_count;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::logon_reply_message};

    fields_type fields;

    // parse method
    static logon_reply_message* parse(std::byte* buffer) {
        return reinterpret_cast<logon_reply_message*>(buffer);
    }

    // parse method const
    static const logon_reply_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const logon_reply_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(logon_reply_message::fields_type, reject_code) == 0, "unexpected offset of logon_reply_message::fields_type::reject_code");
static_assert(offsetof(logon_reply_message::fields_type, password_expiry_day_count) == 4, "unexpected offset of logon_reply_message::fields_type::password_expiry_day_count");
static_assert(sizeof(logon_reply_message::fields_type) == 34, "unexpected sizeof logon_reply_message::fields_type");
static_assert(sizeof(logon_reply_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 34, "unexpected sizeof logon_reply_message");

#pragma pack(pop)
}
