#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/UserId.hpp"
#include "../../types/Reserved36.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// User Address Unlock Approve Message
struct user_address_unlock_approve_message {

    struct fields_type {
        nnfdirect_orderentry::user_id user_id;
        nnfdirect_orderentry::reserved_36 reserved_36;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::user_address_unlock_approve_message_5483, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type))};

    fields_type fields;

    // parse method
    static user_address_unlock_approve_message* parse(std::byte* buffer) {
        return reinterpret_cast<user_address_unlock_approve_message*>(buffer);
    }

    // parse method const
    static const user_address_unlock_approve_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const user_address_unlock_approve_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(user_address_unlock_approve_message::fields_type, user_id) == 0, "unexpected offset of user_address_unlock_approve_message::fields_type::user_id");
static_assert(offsetof(user_address_unlock_approve_message::fields_type, reserved_36) == 4, "unexpected offset of user_address_unlock_approve_message::fields_type::reserved_36");
static_assert(sizeof(user_address_unlock_approve_message::fields_type) == 40, "unexpected sizeof user_address_unlock_approve_message::fields_type");
static_assert(sizeof(user_address_unlock_approve_message) == sizeof(nnfdirect_orderentry::message_header) + 40, "unexpected sizeof user_address_unlock_approve_message");

#pragma pack(pop)
}
