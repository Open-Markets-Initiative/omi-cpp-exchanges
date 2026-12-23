#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/SecurityId.hpp"
#include "../types/Cross.hpp"
#include "../types/Price.hpp"
#include "../types/IndicativeOpeningQuantity.hpp"

namespace cme::matchingengine::v0 {

namespace ipc_matchingengine = ::cme::matchingengine::v0;

#pragma pack(push, 1)

struct indicative_opening_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::security_id security_id;
    ipc_matchingengine::cross cross;
    ipc_matchingengine::price price;
    ipc_matchingengine::indicative_opening_quantity indicative_opening_quantity;

    // parse method
    static indicative_opening_message* parse(std::byte* buffer) {
        return reinterpret_cast<indicative_opening_message*>(buffer);
    }

    // parse method const
    static const indicative_opening_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const indicative_opening_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(indicative_opening_message, timestamp) == 0, "unexpected offset of indicative_opening_message::timestamp");
static_assert(offsetof(indicative_opening_message, security_id) == 8, "unexpected offset of indicative_opening_message::security_id");
static_assert(offsetof(indicative_opening_message, cross) == 12, "unexpected offset of indicative_opening_message::cross");
static_assert(offsetof(indicative_opening_message, price) == 13, "unexpected offset of indicative_opening_message::price");
static_assert(offsetof(indicative_opening_message, indicative_opening_quantity) == 21, "unexpected offset of indicative_opening_message::indicative_opening_quantity");
static_assert(sizeof(indicative_opening_message) == 25, "unexpected sizeof indicative_opening_message");

#pragma pack(pop)
}
