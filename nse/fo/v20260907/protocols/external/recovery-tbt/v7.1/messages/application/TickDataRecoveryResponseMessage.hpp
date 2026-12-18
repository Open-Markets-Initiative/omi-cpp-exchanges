#pragma once

#include <cstddef>
#include "../../types/RequestStatus.hpp"
#include "../../types/MessageType.hpp"

namespace nseindia::nsefo::recovery::tbt::v7_1 {

namespace tbt_recovery = ::nseindia::nsefo::recovery::tbt::v7_1;

#pragma pack(push, 1)

// Tick Data Recovery Response Message
struct tick_data_recovery_response_message {

    struct fields_type {
        tbt_recovery::request_status request_status;
    };

    tbt_recovery::message_type message_type = tbt_recovery::message_type::enum_type::tick_data_recovery_response_message;

    fields_type fields;

    // parse method
    static tick_data_recovery_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<tick_data_recovery_response_message*>(buffer);
    }

    // parse method const
    static const tick_data_recovery_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const tick_data_recovery_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(tick_data_recovery_response_message::fields_type, request_status) == 0, "unexpected offset of tick_data_recovery_response_message::fields_type::request_status");
static_assert(sizeof(tick_data_recovery_response_message::fields_type) == 1, "unexpected sizeof tick_data_recovery_response_message::fields_type");
static_assert(sizeof(tick_data_recovery_response_message) == sizeof(tbt_recovery::message_type) + 1, "unexpected sizeof tick_data_recovery_response_message");

#pragma pack(pop)
}
