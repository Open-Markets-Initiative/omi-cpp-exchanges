#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Token.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/DisclosedQuantity.hpp"
#include "../types/TriggerPrice.hpp"

namespace nseindia::nsefo::open::v20260907::nnfgatewaymatchingengine::ipc::v2026 {

namespace ipc_open_v20260907_nnfgatewaymatchingengine = ::nseindia::nsefo::open::v20260907::nnfgatewaymatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_open_v20260907_nnfgatewaymatchingengine::timestamp timestamp;
    ipc_open_v20260907_nnfgatewaymatchingengine::sequence sequence;
    ipc_open_v20260907_nnfgatewaymatchingengine::order_id order_id;
    ipc_open_v20260907_nnfgatewaymatchingengine::replacement_id replacement_id;
    ipc_open_v20260907_nnfgatewaymatchingengine::token token;
    ipc_open_v20260907_nnfgatewaymatchingengine::side side;
    ipc_open_v20260907_nnfgatewaymatchingengine::price price;
    ipc_open_v20260907_nnfgatewaymatchingengine::quantity quantity;
    ipc_open_v20260907_nnfgatewaymatchingengine::time_in_force time_in_force;
    ipc_open_v20260907_nnfgatewaymatchingengine::disclosed_quantity disclosed_quantity;
    ipc_open_v20260907_nnfgatewaymatchingengine::trigger_price trigger_price;

    // parse method
    static replace_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<replace_order_message*>(buffer);
    }

    // parse method const
    static const replace_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const replace_order_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(replace_order_message, timestamp) == 0, "unexpected offset of replace_order_message::timestamp");
static_assert(offsetof(replace_order_message, sequence) == 8, "unexpected offset of replace_order_message::sequence");
static_assert(offsetof(replace_order_message, order_id) == 16, "unexpected offset of replace_order_message::order_id");
static_assert(offsetof(replace_order_message, replacement_id) == 24, "unexpected offset of replace_order_message::replacement_id");
static_assert(offsetof(replace_order_message, token) == 32, "unexpected offset of replace_order_message::token");
static_assert(offsetof(replace_order_message, side) == 36, "unexpected offset of replace_order_message::side");
static_assert(offsetof(replace_order_message, price) == 37, "unexpected offset of replace_order_message::price");
static_assert(offsetof(replace_order_message, quantity) == 45, "unexpected offset of replace_order_message::quantity");
static_assert(offsetof(replace_order_message, time_in_force) == 49, "unexpected offset of replace_order_message::time_in_force");
static_assert(offsetof(replace_order_message, disclosed_quantity) == 50, "unexpected offset of replace_order_message::disclosed_quantity");
static_assert(offsetof(replace_order_message, trigger_price) == 58, "unexpected offset of replace_order_message::trigger_price");
static_assert(sizeof(replace_order_message) == 66, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
