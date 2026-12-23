#pragma once

#include <cstddef>
#include "../types/StartOfMessage.hpp"
#include "../types/MessageLength.hpp"
#include "../types/MessageType.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

struct message_header {

    ntgi_nativetradinggatewayrecovery::start_of_message start_of_message;
    ntgi_nativetradinggatewayrecovery::message_length message_length;
    ntgi_nativetradinggatewayrecovery::message_type message_type;

    // parse method
    static message_header* parse(std::byte* buffer) {
        return reinterpret_cast<message_header*>(buffer);
    }

    // parse method const
    static const message_header* parse(const std::byte* buffer) {
        return reinterpret_cast<const message_header*>(buffer);
    }
};

// layout verification
static_assert(offsetof(message_header, start_of_message) == 0, "unexpected offset of message_header::start_of_message");
static_assert(offsetof(message_header, message_length) == 1, "unexpected offset of message_header::message_length");
static_assert(offsetof(message_header, message_type) == 3, "unexpected offset of message_header::message_type");
static_assert(sizeof(message_header) == 4, "unexpected sizeof message_header");

#pragma pack(pop)
}
