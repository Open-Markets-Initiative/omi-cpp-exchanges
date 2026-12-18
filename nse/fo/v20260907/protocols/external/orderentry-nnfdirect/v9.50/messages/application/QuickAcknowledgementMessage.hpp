#pragma once

#include <cstddef>
#include "../../types/TraderId.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/ReferenceLong.hpp"
#include "../../types/ErrorCode.hpp"
#include "../../types/MessageLength.hpp"
#include "../../types/TransactionCode.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Quick Acknowledgement Message
struct quick_acknowledgement_message {

    struct fields_type {
        nnfdirect_orderentry::trader_id trader_id;
        nnfdirect_orderentry::timestamp timestamp;
        nnfdirect_orderentry::reference_long reference_long;
        nnfdirect_orderentry::error_code error_code;
        nnfdirect_orderentry::message_length message_length;
    };

    nnfdirect_orderentry::transaction_code transaction_code = nnfdirect_orderentry::transaction_code::enum_type::quick_acknowledgement_message_20401;

    fields_type fields;

    // parse method
    static quick_acknowledgement_message* parse(std::byte* buffer) {
        return reinterpret_cast<quick_acknowledgement_message*>(buffer);
    }

    // parse method const
    static const quick_acknowledgement_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const quick_acknowledgement_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(quick_acknowledgement_message::fields_type, trader_id) == 0, "unexpected offset of quick_acknowledgement_message::fields_type::trader_id");
static_assert(offsetof(quick_acknowledgement_message::fields_type, timestamp) == 4, "unexpected offset of quick_acknowledgement_message::fields_type::timestamp");
static_assert(offsetof(quick_acknowledgement_message::fields_type, reference_long) == 12, "unexpected offset of quick_acknowledgement_message::fields_type::reference_long");
static_assert(offsetof(quick_acknowledgement_message::fields_type, error_code) == 16, "unexpected offset of quick_acknowledgement_message::fields_type::error_code");
static_assert(offsetof(quick_acknowledgement_message::fields_type, message_length) == 18, "unexpected offset of quick_acknowledgement_message::fields_type::message_length");
static_assert(sizeof(quick_acknowledgement_message::fields_type) == 20, "unexpected sizeof quick_acknowledgement_message::fields_type");
static_assert(sizeof(quick_acknowledgement_message) == sizeof(nnfdirect_orderentry::transaction_code) + 20, "unexpected sizeof quick_acknowledgement_message");

#pragma pack(pop)
}
