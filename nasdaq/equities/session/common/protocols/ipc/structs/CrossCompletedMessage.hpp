#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Symbol.hpp"
#include "../types/Cross.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/ExecutionId.hpp"

namespace nasdaq::nsmequities::sessionmatchingengine::ipc::v2026 {

namespace ipc_sessionmatchingengine = ::nasdaq::nsmequities::sessionmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct cross_completed_message {

    ipc_sessionmatchingengine::timestamp timestamp;
    ipc_sessionmatchingengine::symbol symbol;
    ipc_sessionmatchingengine::cross cross;
    ipc_sessionmatchingengine::price price;
    ipc_sessionmatchingengine::quantity quantity;
    ipc_sessionmatchingengine::execution_id execution_id;

    // parse method
    static cross_completed_message* parse(std::byte* buffer) {
        return reinterpret_cast<cross_completed_message*>(buffer);
    }

    // parse method const
    static const cross_completed_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const cross_completed_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(cross_completed_message, timestamp) == 0, "unexpected offset of cross_completed_message::timestamp");
static_assert(offsetof(cross_completed_message, symbol) == 8, "unexpected offset of cross_completed_message::symbol");
static_assert(offsetof(cross_completed_message, cross) == 16, "unexpected offset of cross_completed_message::cross");
static_assert(offsetof(cross_completed_message, price) == 17, "unexpected offset of cross_completed_message::price");
static_assert(offsetof(cross_completed_message, quantity) == 25, "unexpected offset of cross_completed_message::quantity");
static_assert(offsetof(cross_completed_message, execution_id) == 29, "unexpected offset of cross_completed_message::execution_id");
static_assert(sizeof(cross_completed_message) == 37, "unexpected sizeof cross_completed_message");

#pragma pack(pop)
}
