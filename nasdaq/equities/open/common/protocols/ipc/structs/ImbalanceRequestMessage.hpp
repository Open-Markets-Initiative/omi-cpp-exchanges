#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/Cross.hpp"
#include "../types/Early.hpp"

namespace nasdaq::nsmequities::openmatchingengine::ipc::v2026 {

namespace ipc_openmatchingengine = ::nasdaq::nsmequities::openmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct imbalance_request_message {

    ipc_openmatchingengine::timestamp timestamp;
    ipc_openmatchingengine::sequence sequence;
    ipc_openmatchingengine::symbol symbol;
    ipc_openmatchingengine::cross cross;
    ipc_openmatchingengine::early early;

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
