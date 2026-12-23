#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Auction.hpp"
#include "../types/ReplacedOrderId.hpp"
#include "../types/Partition.hpp"
#include "../types/RestingSequence.hpp"
#include "../types/AggressorSequence.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::lseg::lse::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct trade_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::aggressor_order_id aggressor_order_id;
    ipc_matchingengine::resting_order_id resting_order_id;
    ipc_matchingengine::execution_id execution_id;
    ipc_matchingengine::instrument_id instrument_id;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::auction auction;
    ipc_matchingengine::replaced_order_id replaced_order_id;
    ipc_matchingengine::partition partition;
    ipc_matchingengine::resting_sequence resting_sequence;
    ipc_matchingengine::aggressor_sequence aggressor_sequence;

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
static_assert(offsetof(trade_message, auction) == 48, "unexpected offset of trade_message::auction");
static_assert(offsetof(trade_message, replaced_order_id) == 49, "unexpected offset of trade_message::replaced_order_id");
static_assert(offsetof(trade_message, partition) == 57, "unexpected offset of trade_message::partition");
static_assert(offsetof(trade_message, resting_sequence) == 58, "unexpected offset of trade_message::resting_sequence");
static_assert(offsetof(trade_message, aggressor_sequence) == 62, "unexpected offset of trade_message::aggressor_sequence");
static_assert(sizeof(trade_message) == 66, "unexpected sizeof trade_message");

#pragma pack(pop)
}
