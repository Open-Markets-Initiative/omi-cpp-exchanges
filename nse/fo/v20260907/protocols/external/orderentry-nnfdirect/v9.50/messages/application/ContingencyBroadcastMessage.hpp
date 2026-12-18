#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/StreamNumber.hpp"
#include "../../types/OutageStatus.hpp"
#include "../../types/Reserved200.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Contingency Broadcast Message
struct contingency_broadcast_message {

    struct fields_type {
        nnfdirect_orderentry::stream_number stream_number;
        nnfdirect_orderentry::outage_status outage_status;
        nnfdirect_orderentry::reserved_200 reserved_200;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::contingency_broadcast_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type))};

    fields_type fields;

    // parse method
    static contingency_broadcast_message* parse(std::byte* buffer) {
        return reinterpret_cast<contingency_broadcast_message*>(buffer);
    }

    // parse method const
    static const contingency_broadcast_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const contingency_broadcast_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(contingency_broadcast_message::fields_type, stream_number) == 0, "unexpected offset of contingency_broadcast_message::fields_type::stream_number");
static_assert(offsetof(contingency_broadcast_message::fields_type, outage_status) == 2, "unexpected offset of contingency_broadcast_message::fields_type::outage_status");
static_assert(offsetof(contingency_broadcast_message::fields_type, reserved_200) == 4, "unexpected offset of contingency_broadcast_message::fields_type::reserved_200");
static_assert(sizeof(contingency_broadcast_message::fields_type) == 204, "unexpected sizeof contingency_broadcast_message::fields_type");
static_assert(sizeof(contingency_broadcast_message) == sizeof(nnfdirect_orderentry::message_header) + 204, "unexpected sizeof contingency_broadcast_message");

#pragma pack(pop)
}
