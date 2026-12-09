#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../types/Key.hpp"
#include "../types/ErrorMessage.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Error Response Message
struct error_response_message {

    struct fields_type {
        nnfdirect_orderentry::key key;
        nnfdirect_orderentry::error_message error_message;
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::error_response_message, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static error_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<error_response_message*>(buffer);
    }

    // parse method const
    static const error_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const error_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(error_response_message::fields_type, key) == 0, "unexpected offset of error_response_message::fields_type::key");
static_assert(offsetof(error_response_message::fields_type, error_message) == 14, "unexpected offset of error_response_message::fields_type::error_message");
static_assert(sizeof(error_response_message::fields_type) == 142, "unexpected sizeof error_response_message::fields_type");
static_assert(sizeof(error_response_message) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 142, "unexpected sizeof error_response_message");

#pragma pack(pop)
}
