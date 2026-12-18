#pragma once

#include <cstddef>
#include "../../types/LastSequenceNo.hpp"
#include "../../types/MessageType.hpp"

namespace nseindia::nsefo::recovery::tbt::v7_1 {

namespace tbt_recovery = ::nseindia::nsefo::recovery::tbt::v7_1;

#pragma pack(push, 1)

// Heartbeat Message
struct heartbeat_message {

    struct fields_type {
        tbt_recovery::last_sequence_no last_sequence_no;
    };

    tbt_recovery::message_type message_type = tbt_recovery::message_type::enum_type::heartbeat_message;

    fields_type fields;

    // parse method
    static heartbeat_message* parse(std::byte* buffer) {
        return reinterpret_cast<heartbeat_message*>(buffer);
    }

    // parse method const
    static const heartbeat_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const heartbeat_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(heartbeat_message::fields_type, last_sequence_no) == 0, "unexpected offset of heartbeat_message::fields_type::last_sequence_no");
static_assert(sizeof(heartbeat_message::fields_type) == 4, "unexpected sizeof heartbeat_message::fields_type");
static_assert(sizeof(heartbeat_message) == sizeof(tbt_recovery::message_type) + 4, "unexpected sizeof heartbeat_message");

#pragma pack(pop)
}
