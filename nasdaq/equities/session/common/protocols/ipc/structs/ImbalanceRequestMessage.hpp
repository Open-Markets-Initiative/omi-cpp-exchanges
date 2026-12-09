#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/Cross.hpp"
#include "../types/Early.hpp"

namespace nasdaq::nsmequities::sessionmatchingengine::ipc::v2026 {

namespace ipc_sessionmatchingengine = ::nasdaq::nsmequities::sessionmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct imbalance_request_message {

    ipc_sessionmatchingengine::timestamp timestamp;
    ipc_sessionmatchingengine::sequence sequence;
    ipc_sessionmatchingengine::symbol symbol;
    ipc_sessionmatchingengine::cross cross;
    ipc_sessionmatchingengine::early early;

    // parse method
    static imbalance_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<imbalance_request_message*>(buffer);
    }

    // parse method const
    static const imbalance_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const imbalance_request_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(imbalance_request_message, timestamp) == 0, "unexpected offset of imbalance_request_message::timestamp");
static_assert(offsetof(imbalance_request_message, sequence) == 8, "unexpected offset of imbalance_request_message::sequence");
static_assert(offsetof(imbalance_request_message, symbol) == 16, "unexpected offset of imbalance_request_message::symbol");
static_assert(offsetof(imbalance_request_message, cross) == 24, "unexpected offset of imbalance_request_message::cross");
static_assert(offsetof(imbalance_request_message, early) == 25, "unexpected offset of imbalance_request_message::early");
static_assert(sizeof(imbalance_request_message) == 26, "unexpected sizeof imbalance_request_message");

#pragma pack(pop)
}
