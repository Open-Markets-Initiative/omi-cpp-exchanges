#pragma once

#include <cstddef>
#include "../types/Session.hpp"
#include "../types/SequenceNumber.hpp"
#include "../types/RequestedMessageCount.hpp"

namespace nasdaq::common::mold64rerequest::udp::v1_0 {

namespace udp_mold64rerequest = ::nasdaq::common::mold64rerequest::udp::v1_0;

#pragma pack(push, 1)

struct request_message {

    udp_mold64rerequest::session session;
    udp_mold64rerequest::sequence_number sequence_number;
    udp_mold64rerequest::requested_message_count requested_message_count;

    // parse method
    static request_message* parse(std::byte* buffer) {
        return reinterpret_cast<request_message*>(buffer);
    }

    // parse method const
    static const request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const request_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(request_message, session) == 0, "unexpected offset of request_message::session");
static_assert(offsetof(request_message, sequence_number) == 10, "unexpected offset of request_message::sequence_number");
static_assert(offsetof(request_message, requested_message_count) == 18, "unexpected offset of request_message::requested_message_count");
static_assert(sizeof(request_message) == 20, "unexpected sizeof request_message");

#pragma pack(pop)
}
