#pragma once

#include <cstddef>
#include "../../types/StreamId.hpp"
#include "../../types/StartSequenceNumber.hpp"
#include "../../types/EndSequenceNumber.hpp"
#include "../../types/ClientMessageType.hpp"

namespace nseindia::nsefo::snapshot::tbt::v7_1 {

namespace tbt_snapshot = ::nseindia::nsefo::snapshot::tbt::v7_1;

#pragma pack(push, 1)

// Order Book Snapshot Recovery Request Message
struct order_book_snapshot_recovery_request_message {

    struct fields_type {
        tbt_snapshot::stream_id stream_id;
        tbt_snapshot::start_sequence_number start_sequence_number;
        tbt_snapshot::end_sequence_number end_sequence_number;
    };

    tbt_snapshot::client_message_type client_message_type = tbt_snapshot::client_message_type::enum_type::order_book_snapshot_recovery_request_message;

    fields_type fields;

    // parse method
    static order_book_snapshot_recovery_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_book_snapshot_recovery_request_message*>(buffer);
    }

    // parse method const
    static const order_book_snapshot_recovery_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_book_snapshot_recovery_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(order_book_snapshot_recovery_request_message::fields_type, stream_id) == 0, "unexpected offset of order_book_snapshot_recovery_request_message::fields_type::stream_id");
static_assert(offsetof(order_book_snapshot_recovery_request_message::fields_type, start_sequence_number) == 2, "unexpected offset of order_book_snapshot_recovery_request_message::fields_type::start_sequence_number");
static_assert(offsetof(order_book_snapshot_recovery_request_message::fields_type, end_sequence_number) == 6, "unexpected offset of order_book_snapshot_recovery_request_message::fields_type::end_sequence_number");
static_assert(sizeof(order_book_snapshot_recovery_request_message::fields_type) == 10, "unexpected sizeof order_book_snapshot_recovery_request_message::fields_type");
static_assert(sizeof(order_book_snapshot_recovery_request_message) == sizeof(tbt_snapshot::client_message_type) + 10, "unexpected sizeof order_book_snapshot_recovery_request_message");

#pragma pack(pop)
}
