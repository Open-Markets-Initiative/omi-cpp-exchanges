#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Symbol.hpp"
#include "../types/Cross.hpp"
#include "../types/Price.hpp"
#include "../types/PairedQuantity.hpp"
#include "../types/ImbalanceQuantity.hpp"
#include "../types/ImbalanceDirection.hpp"
#include "../types/CollarReference.hpp"
#include "../types/CollarUpper.hpp"
#include "../types/CollarLower.hpp"
#include "../types/CollarExtension.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::iex::iexequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct imbalance_indicated_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::cross cross;
    ipc_matchingengine::price price;
    ipc_matchingengine::paired_quantity paired_quantity;
    ipc_matchingengine::imbalance_quantity imbalance_quantity;
    ipc_matchingengine::imbalance_direction imbalance_direction;
    ipc_matchingengine::collar_reference collar_reference;
    ipc_matchingengine::collar_upper collar_upper;
    ipc_matchingengine::collar_lower collar_lower;
    ipc_matchingengine::collar_extension collar_extension;

    // parse method
    static imbalance_indicated_message* parse(std::byte* buffer) {
        return reinterpret_cast<imbalance_indicated_message*>(buffer);
    }

    // parse method const
    static const imbalance_indicated_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const imbalance_indicated_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(imbalance_indicated_message, timestamp) == 0, "unexpected offset of imbalance_indicated_message::timestamp");
static_assert(offsetof(imbalance_indicated_message, symbol) == 8, "unexpected offset of imbalance_indicated_message::symbol");
static_assert(offsetof(imbalance_indicated_message, cross) == 16, "unexpected offset of imbalance_indicated_message::cross");
static_assert(offsetof(imbalance_indicated_message, price) == 17, "unexpected offset of imbalance_indicated_message::price");
static_assert(offsetof(imbalance_indicated_message, paired_quantity) == 25, "unexpected offset of imbalance_indicated_message::paired_quantity");
static_assert(offsetof(imbalance_indicated_message, imbalance_quantity) == 33, "unexpected offset of imbalance_indicated_message::imbalance_quantity");
static_assert(offsetof(imbalance_indicated_message, imbalance_direction) == 41, "unexpected offset of imbalance_indicated_message::imbalance_direction");
static_assert(offsetof(imbalance_indicated_message, collar_reference) == 42, "unexpected offset of imbalance_indicated_message::collar_reference");
static_assert(offsetof(imbalance_indicated_message, collar_upper) == 50, "unexpected offset of imbalance_indicated_message::collar_upper");
static_assert(offsetof(imbalance_indicated_message, collar_lower) == 58, "unexpected offset of imbalance_indicated_message::collar_lower");
static_assert(offsetof(imbalance_indicated_message, collar_extension) == 66, "unexpected offset of imbalance_indicated_message::collar_extension");
static_assert(sizeof(imbalance_indicated_message) == 70, "unexpected sizeof imbalance_indicated_message");

#pragma pack(pop)
}
