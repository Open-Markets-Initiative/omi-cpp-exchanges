#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/AppId.hpp"
#include "../../types/AppStatus.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// System Status Message
struct system_status_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::app_id app_id;
        ntgi_nativetradinggatewayrecovery::app_status app_status;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::system_status_message};

    fields_type fields;

    // parse method
    static system_status_message* parse(std::byte* buffer) {
        return reinterpret_cast<system_status_message*>(buffer);
    }

    // parse method const
    static const system_status_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const system_status_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(system_status_message::fields_type, app_id) == 0, "unexpected offset of system_status_message::fields_type::app_id");
static_assert(offsetof(system_status_message::fields_type, app_status) == 1, "unexpected offset of system_status_message::fields_type::app_status");
static_assert(sizeof(system_status_message::fields_type) == 2, "unexpected sizeof system_status_message::fields_type");
static_assert(sizeof(system_status_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 2, "unexpected sizeof system_status_message");

#pragma pack(pop)
}
