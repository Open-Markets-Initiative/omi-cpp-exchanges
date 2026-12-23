#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/Partition.hpp"
#include "../types/PartitionSequence.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::lseg::lse::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct order_eliminated_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::instrument_id instrument_id;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::time_in_force time_in_force;
    ipc_matchingengine::partition partition;
    ipc_matchingengine::partition_sequence partition_sequence;

    // parse method
    static order_eliminated_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_eliminated_message*>(buffer);
    }

    // parse method const
    static const order_eliminated_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_eliminated_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_eliminated_message, timestamp) == 0, "unexpected offset of order_eliminated_message::timestamp");
static_assert(offsetof(order_eliminated_message, order_id) == 8, "unexpected offset of order_eliminated_message::order_id");
static_assert(offsetof(order_eliminated_message, instrument_id) == 16, "unexpected offset of order_eliminated_message::instrument_id");
static_assert(offsetof(order_eliminated_message, side) == 20, "unexpected offset of order_eliminated_message::side");
static_assert(offsetof(order_eliminated_message, price) == 21, "unexpected offset of order_eliminated_message::price");
static_assert(offsetof(order_eliminated_message, quantity) == 29, "unexpected offset of order_eliminated_message::quantity");
static_assert(offsetof(order_eliminated_message, time_in_force) == 33, "unexpected offset of order_eliminated_message::time_in_force");
static_assert(offsetof(order_eliminated_message, partition) == 34, "unexpected offset of order_eliminated_message::partition");
static_assert(offsetof(order_eliminated_message, partition_sequence) == 35, "unexpected offset of order_eliminated_message::partition_sequence");
static_assert(sizeof(order_eliminated_message) == 39, "unexpected sizeof order_eliminated_message");

#pragma pack(pop)
}
