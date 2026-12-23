#pragma once

#include <cstddef>
#include "../structs/RequestMessage.hpp"

namespace nasdaq::common::mold64rerequest::udp::v1_0 {

namespace udp_mold64rerequest = ::nasdaq::common::mold64rerequest::udp::v1_0;

#pragma pack(push, 1)

struct request_packet {

    udp_mold64rerequest::request_message request_message;

    // parse method
    static request_packet* parse(std::byte* buffer) {
        return reinterpret_cast<request_packet*>(buffer);
    }

    // parse method const
    static const request_packet* parse(const std::byte* buffer) {
        return reinterpret_cast<const request_packet*>(buffer);
    }
};

// layout verification
static_assert(offsetof(request_packet, request_message) == 0, "unexpected offset of request_packet::request_message");
static_assert(sizeof(request_packet) == 20, "unexpected sizeof request_packet");

#pragma pack(pop)
}
