#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/SecurityId.hpp"
#include "../types/Cross.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"

namespace cme::matchingengine::v0 {

namespace ipc_matchingengine = ::cme::matchingengine::v0;

#pragma pack(push, 1)

struct cross_completed_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::security_id security_id;
    ipc_matchingengine::cross cross;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;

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
static_assert(offsetof(cross_completed_message, security_id) == 8, "unexpected offset of cross_completed_message::security_id");
static_assert(offsetof(cross_completed_message, cross) == 12, "unexpected offset of cross_completed_message::cross");
static_assert(offsetof(cross_completed_message, price) == 13, "unexpected offset of cross_completed_message::price");
static_assert(offsetof(cross_completed_message, quantity) == 21, "unexpected offset of cross_completed_message::quantity");
static_assert(sizeof(cross_completed_message) == 25, "unexpected sizeof cross_completed_message");

#pragma pack(pop)
}
