#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Partition.hpp"
#include "../types/PartitionSequence.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::lseg::lse::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct order_accepted_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::instrument_id instrument_id;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::partition partition;
    ipc_matchingengine::partition_sequence partition_sequence;

    // parse method
    static order_accepted_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_accepted_message*>(buffer);
    }

    // parse method const
    static const order_accepted_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_accepted_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_accepted_message, timestamp) == 0, "unexpected offset of order_accepted_message::timestamp");
static_assert(offsetof(order_accepted_message, order_id) == 8, "unexpected offset of order_accepted_message::order_id");
static_assert(offsetof(order_accepted_message, instrument_id) == 16, "unexpected offset of order_accepted_message::instrument_id");
static_assert(offsetof(order_accepted_message, side) == 20, "unexpected offset of order_accepted_message::side");
static_assert(offsetof(order_accepted_message, price) == 21, "unexpected offset of order_accepted_message::price");
static_assert(offsetof(order_accepted_message, quantity) == 29, "unexpected offset of order_accepted_message::quantity");
static_assert(offsetof(order_accepted_message, partition) == 33, "unexpected offset of order_accepted_message::partition");
static_assert(offsetof(order_accepted_message, partition_sequence) == 34, "unexpected offset of order_accepted_message::partition_sequence");
static_assert(sizeof(order_accepted_message) == 38, "unexpected sizeof order_accepted_message");

#pragma pack(pop)
}
