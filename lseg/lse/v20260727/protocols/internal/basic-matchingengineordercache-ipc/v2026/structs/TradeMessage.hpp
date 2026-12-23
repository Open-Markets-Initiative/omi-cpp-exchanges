#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/ReplacedOrderId.hpp"
#include "../types/Partition.hpp"
#include "../types/RestingSequence.hpp"
#include "../types/AggressorSequence.hpp"

namespace lseg::lse::basic::v20260727::matchingengineordercache::ipc::v2026 {

namespace ipc_basic_v20260727_matchingengineordercache = ::lseg::lse::basic::v20260727::matchingengineordercache::ipc::v2026;

#pragma pack(push, 1)

struct trade_message {

    ipc_basic_v20260727_matchingengineordercache::timestamp timestamp;
    ipc_basic_v20260727_matchingengineordercache::aggressor_order_id aggressor_order_id;
    ipc_basic_v20260727_matchingengineordercache::resting_order_id resting_order_id;
    ipc_basic_v20260727_matchingengineordercache::execution_id execution_id;
    ipc_basic_v20260727_matchingengineordercache::instrument_id instrument_id;
    ipc_basic_v20260727_matchingengineordercache::price price;
    ipc_basic_v20260727_matchingengineordercache::quantity quantity;
    ipc_basic_v20260727_matchingengineordercache::replaced_order_id replaced_order_id;
    ipc_basic_v20260727_matchingengineordercache::partition partition;
    ipc_basic_v20260727_matchingengineordercache::resting_sequence resting_sequence;
    ipc_basic_v20260727_matchingengineordercache::aggressor_sequence aggressor_sequence;

    // parse method
    static trade_message* parse(std::byte* buffer) {
        return reinterpret_cast<trade_message*>(buffer);
    }

    // parse method const
    static const trade_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trade_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(trade_message, timestamp) == 0, "unexpected offset of trade_message::timestamp");
static_assert(offsetof(trade_message, aggressor_order_id) == 8, "unexpected offset of trade_message::aggressor_order_id");
static_assert(offsetof(trade_message, resting_order_id) == 16, "unexpected offset of trade_message::resting_order_id");
static_assert(offsetof(trade_message, execution_id) == 24, "unexpected offset of trade_message::execution_id");
static_assert(offsetof(trade_message, instrument_id) == 32, "unexpected offset of trade_message::instrument_id");
static_assert(offsetof(trade_message, price) == 36, "unexpected offset of trade_message::price");
static_assert(offsetof(trade_message, quantity) == 44, "unexpected offset of trade_message::quantity");
static_assert(offsetof(trade_message, replaced_order_id) == 48, "unexpected offset of trade_message::replaced_order_id");
static_assert(offsetof(trade_message, partition) == 56, "unexpected offset of trade_message::partition");
static_assert(offsetof(trade_message, resting_sequence) == 57, "unexpected offset of trade_message::resting_sequence");
static_assert(offsetof(trade_message, aggressor_sequence) == 61, "unexpected offset of trade_message::aggressor_sequence");
static_assert(sizeof(trade_message) == 65, "unexpected sizeof trade_message");

#pragma pack(pop)
}
