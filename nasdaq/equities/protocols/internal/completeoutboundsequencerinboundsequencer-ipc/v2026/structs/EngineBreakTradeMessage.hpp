#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/BreakReason.hpp"

namespace nasdaq::nsmequities::completeoutboundsequencerinboundsequencer::ipc::v2026 {

namespace ipc_completeoutboundsequencerinboundsequencer = ::nasdaq::nsmequities::completeoutboundsequencerinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct engine_break_trade_message {

    ipc_completeoutboundsequencerinboundsequencer::timestamp timestamp;
    ipc_completeoutboundsequencerinboundsequencer::sequence sequence;
    ipc_completeoutboundsequencerinboundsequencer::execution_id execution_id;
    ipc_completeoutboundsequencerinboundsequencer::break_reason break_reason;

    // parse method
    static engine_break_trade_message* parse(std::byte* buffer) {
        return reinterpret_cast<engine_break_trade_message*>(buffer);
    }

    // parse method const
    static const engine_break_trade_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const engine_break_trade_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(engine_break_trade_message, timestamp) == 0, "unexpected offset of engine_break_trade_message::timestamp");
static_assert(offsetof(engine_break_trade_message, sequence) == 8, "unexpected offset of engine_break_trade_message::sequence");
static_assert(offsetof(engine_break_trade_message, execution_id) == 16, "unexpected offset of engine_break_trade_message::execution_id");
static_assert(offsetof(engine_break_trade_message, break_reason) == 24, "unexpected offset of engine_break_trade_message::break_reason");
static_assert(sizeof(engine_break_trade_message) == 25, "unexpected sizeof engine_break_trade_message");

#pragma pack(pop)
}
