#pragma once

#include <cstddef>
#include "../../types/RequestStatus.hpp"
#include "../../types/ResponseMessageType.hpp"

namespace nseindia::nsefo::snapshot::tbt::v7_1 {

namespace tbt_snapshot = ::nseindia::nsefo::snapshot::tbt::v7_1;

#pragma pack(push, 1)

// Order Book Snapshot Recovery Response Message
struct order_book_snapshot_recovery_response_message {

    struct fields_type {
        tbt_snapshot::request_status request_status;
    };

    tbt_snapshot::response_message_type response_message_type = tbt_snapshot::response_message_type::enum_type::order_book_snapshot_recovery_response_message;

    fields_type fields;

    // parse method
    static order_book_snapshot_recovery_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_book_snapshot_recovery_response_message*>(buffer);
    }

    // parse method const
    static const order_book_snapshot_recovery_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_book_snapshot_recovery_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_book_snapshot_recovery_response_message::fields_type, request_status) == 0, "unexpected offset of order_book_snapshot_recovery_response_message::fields_type::request_status");
static_assert(sizeof(order_book_snapshot_recovery_response_message::fields_type) == 1, "unexpected sizeof order_book_snapshot_recovery_response_message::fields_type");
static_assert(sizeof(order_book_snapshot_recovery_response_message) == sizeof(tbt_snapshot::response_message_type) + 1, "unexpected sizeof order_book_snapshot_recovery_response_message");

#pragma pack(pop)
}
