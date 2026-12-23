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
#include "../types/OwnerGroup.hpp"
#include "../types/SelfMatchAction.hpp"
#include "../types/Client.hpp"
#include "../types/Member.hpp"

namespace nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026 {

namespace ipc_complete_v20260907_inboundsequencermatchingengine = ::nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_complete_v20260907_inboundsequencermatchingengine::timestamp timestamp;
    ipc_complete_v20260907_inboundsequencermatchingengine::sequence sequence;
    ipc_complete_v20260907_inboundsequencermatchingengine::order_id order_id;
    ipc_complete_v20260907_inboundsequencermatchingengine::replacement_id replacement_id;
    ipc_complete_v20260907_inboundsequencermatchingengine::token token;
    ipc_complete_v20260907_inboundsequencermatchingengine::side side;
    ipc_complete_v20260907_inboundsequencermatchingengine::price price;
    ipc_complete_v20260907_inboundsequencermatchingengine::quantity quantity;
    ipc_complete_v20260907_inboundsequencermatchingengine::time_in_force time_in_force;
    ipc_complete_v20260907_inboundsequencermatchingengine::disclosed_quantity disclosed_quantity;
    ipc_complete_v20260907_inboundsequencermatchingengine::trigger_price trigger_price;
    ipc_complete_v20260907_inboundsequencermatchingengine::owner_group owner_group;
    ipc_complete_v20260907_inboundsequencermatchingengine::self_match_action self_match_action;
    ipc_complete_v20260907_inboundsequencermatchingengine::client client;
    ipc_complete_v20260907_inboundsequencermatchingengine::member member;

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
static_assert(offsetof(replace_order_message, owner_group) == 66, "unexpected offset of replace_order_message::owner_group");
static_assert(offsetof(replace_order_message, self_match_action) == 74, "unexpected offset of replace_order_message::self_match_action");
static_assert(offsetof(replace_order_message, client) == 75, "unexpected offset of replace_order_message::client");
static_assert(offsetof(replace_order_message, member) == 85, "unexpected offset of replace_order_message::member");
static_assert(sizeof(replace_order_message) == 90, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
