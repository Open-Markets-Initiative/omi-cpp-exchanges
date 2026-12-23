#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/RefusalReason.hpp"
#include "../types/Partition.hpp"
#include "../types/PartitionSequence.hpp"

namespace lseg::lse::basic::v20260727::matchingengineordercache::ipc::v2026 {

namespace ipc_basic_v20260727_matchingengineordercache = ::lseg::lse::basic::v20260727::matchingengineordercache::ipc::v2026;

#pragma pack(push, 1)

struct order_refused_message {

    ipc_basic_v20260727_matchingengineordercache::timestamp timestamp;
    ipc_basic_v20260727_matchingengineordercache::order_id order_id;
    ipc_basic_v20260727_matchingengineordercache::refusal_reason refusal_reason;
    ipc_basic_v20260727_matchingengineordercache::partition partition;
    ipc_basic_v20260727_matchingengineordercache::partition_sequence partition_sequence;

    // parse method
    static order_refused_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_refused_message*>(buffer);
    }

    // parse method const
    static const order_refused_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_refused_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_refused_message, timestamp) == 0, "unexpected offset of order_refused_message::timestamp");
static_assert(offsetof(order_refused_message, order_id) == 8, "unexpected offset of order_refused_message::order_id");
static_assert(offsetof(order_refused_message, refusal_reason) == 16, "unexpected offset of order_refused_message::refusal_reason");
static_assert(offsetof(order_refused_message, partition) == 17, "unexpected offset of order_refused_message::partition");
static_assert(offsetof(order_refused_message, partition_sequence) == 18, "unexpected offset of order_refused_message::partition_sequence");
static_assert(sizeof(order_refused_message) == 22, "unexpected sizeof order_refused_message");

#pragma pack(pop)
}
