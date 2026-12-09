#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../types/UserId.hpp"
#include "../types/Reserved145.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Sign Off Request Out Message
struct sign_off_request_out_message {

    struct fields_type {
        nnfdirect_orderentry::user_id user_id;
        nnfdirect_orderentry::reserved_145 reserved_145;
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::sign_off_request_out_message, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static sign_off_request_out_message* parse(std::byte* buffer) {
        return reinterpret_cast<sign_off_request_out_message*>(buffer);
    }

    // parse method const
    static const sign_off_request_out_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const sign_off_request_out_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(sign_off_request_out_message::fields_type, user_id) == 0, "unexpected offset of sign_off_request_out_message::fields_type::user_id");
static_assert(offsetof(sign_off_request_out_message::fields_type, reserved_145) == 4, "unexpected offset of sign_off_request_out_message::fields_type::reserved_145");
static_assert(sizeof(sign_off_request_out_message::fields_type) == 149, "unexpected sizeof sign_off_request_out_message::fields_type");
static_assert(sizeof(sign_off_request_out_message) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 149, "unexpected sizeof sign_off_request_out_message");

#pragma pack(pop)
}
