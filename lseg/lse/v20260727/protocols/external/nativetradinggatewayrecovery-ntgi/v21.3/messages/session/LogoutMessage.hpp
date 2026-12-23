#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/Reason.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Logout Message
struct logout_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::reason reason;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::logout_message};

    fields_type fields;

    // parse method
    static logout_message* parse(std::byte* buffer) {
        return reinterpret_cast<logout_message*>(buffer);
    }

    // parse method const
    static const logout_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const logout_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(logout_message::fields_type, reason) == 0, "unexpected offset of logout_message::fields_type::reason");
static_assert(sizeof(logout_message::fields_type) == 20, "unexpected sizeof logout_message::fields_type");
static_assert(sizeof(logout_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 20, "unexpected sizeof logout_message");

#pragma pack(pop)
}
