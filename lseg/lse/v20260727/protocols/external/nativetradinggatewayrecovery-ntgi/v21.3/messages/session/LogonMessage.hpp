#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/UserName.hpp"
#include "../../types/Password.hpp"
#include "../../types/NewPassword.hpp"
#include "../../types/MessageVersion.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Logon Message
struct logon_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::user_name user_name;
        ntgi_nativetradinggatewayrecovery::password password;
        ntgi_nativetradinggatewayrecovery::new_password new_password;
        ntgi_nativetradinggatewayrecovery::message_version message_version;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::logon_message};

    fields_type fields;

    // parse method
    static logon_message* parse(std::byte* buffer) {
        return reinterpret_cast<logon_message*>(buffer);
    }

    // parse method const
    static const logon_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const logon_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(logon_message::fields_type, user_name) == 0, "unexpected offset of logon_message::fields_type::user_name");
static_assert(offsetof(logon_message::fields_type, password) == 25, "unexpected offset of logon_message::fields_type::password");
static_assert(offsetof(logon_message::fields_type, new_password) == 50, "unexpected offset of logon_message::fields_type::new_password");
static_assert(offsetof(logon_message::fields_type, message_version) == 75, "unexpected offset of logon_message::fields_type::message_version");
static_assert(sizeof(logon_message::fields_type) == 76, "unexpected sizeof logon_message::fields_type");
static_assert(sizeof(logon_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 76, "unexpected sizeof logon_message");

#pragma pack(pop)
}
