#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../types/UserId.hpp"
#include "../types/Reserved14.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Reset User Password Response Message
struct reset_user_password_response_message {

    struct fields_type {
        nnfdirect_orderentry::user_id user_id;
        nnfdirect_orderentry::reserved_14 reserved_14;
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::reset_user_password_response_message, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static reset_user_password_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<reset_user_password_response_message*>(buffer);
    }

    // parse method const
    static const reset_user_password_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const reset_user_password_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(reset_user_password_response_message::fields_type, user_id) == 0, "unexpected offset of reset_user_password_response_message::fields_type::user_id");
static_assert(offsetof(reset_user_password_response_message::fields_type, reserved_14) == 4, "unexpected offset of reset_user_password_response_message::fields_type::reserved_14");
static_assert(sizeof(reset_user_password_response_message::fields_type) == 18, "unexpected sizeof reset_user_password_response_message::fields_type");
static_assert(sizeof(reset_user_password_response_message) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 18, "unexpected sizeof reset_user_password_response_message");

#pragma pack(pop)
}
