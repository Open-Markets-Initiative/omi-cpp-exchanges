#pragma once

#include <cstddef>
#include "../../types/StreamId.hpp"
#include "../../types/StartSequenceNumber.hpp"
#include "../../types/EndSequenceNumber.hpp"
#include "../../types/ClientMessageType.hpp"

namespace nseindia::nsefo::recovery::tbt::v7_1 {

namespace tbt_recovery = ::nseindia::nsefo::recovery::tbt::v7_1;

#pragma pack(push, 1)

// Tick Data Recovery Request Message
struct tick_data_recovery_request_message {

    struct fields_type {
        tbt_recovery::stream_id stream_id;
        tbt_recovery::start_sequence_number start_sequence_number;
        tbt_recovery::end_sequence_number end_sequence_number;
    };

    tbt_recovery::client_message_type client_message_type = tbt_recovery::client_message_type::enum_type::tick_data_recovery_request_message;

    fields_type fields;

    // parse method
    static tick_data_recovery_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<tick_data_recovery_request_message*>(buffer);
    }

    // parse method const
    static const tick_data_recovery_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const tick_data_recovery_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(tick_data_recovery_request_message::fields_type, stream_id) == 0, "unexpected offset of tick_data_recovery_request_message::fields_type::stream_id");
static_assert(offsetof(tick_data_recovery_request_message::fields_type, start_sequence_number) == 2, "unexpected offset of tick_data_recovery_request_message::fields_type::start_sequence_number");
static_assert(offsetof(tick_data_recovery_request_message::fields_type, end_sequence_number) == 6, "unexpected offset of tick_data_recovery_request_message::fields_type::end_sequence_number");
static_assert(sizeof(tick_data_recovery_request_message::fields_type) == 10, "unexpected sizeof tick_data_recovery_request_message::fields_type");
static_assert(sizeof(tick_data_recovery_request_message) == sizeof(tbt_recovery::client_message_type) + 10, "unexpected sizeof tick_data_recovery_request_message");

#pragma pack(pop)
}
