#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Symbol.hpp"
#include "../types/PriceTestReason.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

namespace ipc_completematchingengineoutboundsequencer = ::nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct price_test_message {

    ipc_completematchingengineoutboundsequencer::timestamp timestamp;
    ipc_completematchingengineoutboundsequencer::symbol symbol;
    ipc_completematchingengineoutboundsequencer::price_test_reason price_test_reason;

    // parse method
    static price_test_message* parse(std::byte* buffer) {
        return reinterpret_cast<price_test_message*>(buffer);
    }

    // parse method const
    static const price_test_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const price_test_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(price_test_message, timestamp) == 0, "unexpected offset of price_test_message::timestamp");
static_assert(offsetof(price_test_message, symbol) == 8, "unexpected offset of price_test_message::symbol");
static_assert(offsetof(price_test_message, price_test_reason) == 16, "unexpected offset of price_test_message::price_test_reason");
static_assert(sizeof(price_test_message) == 17, "unexpected sizeof price_test_message");

#pragma pack(pop)
}
