#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"

namespace cme::matchingengine::v0 {

namespace ipc_matchingengine = ::cme::matchingengine::v0;

#pragma pack(push, 1)

struct indicative_opening_request_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;

    // parse method
    static indicative_opening_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<indicative_opening_request_message*>(buffer);
    }

    // parse method const
    static const indicative_opening_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const indicative_opening_request_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(indicative_opening_request_message, timestamp) == 0, "unexpected offset of indicative_opening_request_message::timestamp");
static_assert(offsetof(indicative_opening_request_message, sequence) == 8, "unexpected offset of indicative_opening_request_message::sequence");
static_assert(sizeof(indicative_opening_request_message) == 16, "unexpected sizeof indicative_opening_request_message");

#pragma pack(pop)
}
