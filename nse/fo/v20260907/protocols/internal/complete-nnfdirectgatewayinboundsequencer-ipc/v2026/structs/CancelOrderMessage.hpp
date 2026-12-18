#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/Token.hpp"

namespace nseindia::nsefo::complete::v20260907::nnfdirectgatewayinboundsequencer::ipc::v2026 {

namespace ipc_complete_v20260907_nnfdirectgatewayinboundsequencer = ::nseindia::nsefo::complete::v20260907::nnfdirectgatewayinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct cancel_order_message {

    ipc_complete_v20260907_nnfdirectgatewayinboundsequencer::timestamp timestamp;
    ipc_complete_v20260907_nnfdirectgatewayinboundsequencer::sequence sequence;
    ipc_complete_v20260907_nnfdirectgatewayinboundsequencer::order_id order_id;
    ipc_complete_v20260907_nnfdirectgatewayinboundsequencer::token token;

    // parse method
    static cancel_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<cancel_order_message*>(buffer);
    }

    // parse method const
    static const cancel_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const cancel_order_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(cancel_order_message, timestamp) == 0, "unexpected offset of cancel_order_message::timestamp");
static_assert(offsetof(cancel_order_message, sequence) == 8, "unexpected offset of cancel_order_message::sequence");
static_assert(offsetof(cancel_order_message, order_id) == 16, "unexpected offset of cancel_order_message::order_id");
static_assert(offsetof(cancel_order_message, token) == 24, "unexpected offset of cancel_order_message::token");
static_assert(sizeof(cancel_order_message) == 28, "unexpected sizeof cancel_order_message");

#pragma pack(pop)
}
