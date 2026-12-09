#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Symbol.hpp"
#include "../types/Cross.hpp"
#include "../types/Price.hpp"
#include "../types/PairedQuantity.hpp"
#include "../types/ImbalanceQuantity.hpp"
#include "../types/ImbalanceDirection.hpp"
#include "../types/FarPrice.hpp"
#include "../types/NearPrice.hpp"
#include "../types/ReferencePrice.hpp"
#include "../types/PriceVariation.hpp"
#include "../types/Early.hpp"

namespace nasdaq::nsmequities::sessionmatchingengine::ipc::v2026 {

namespace ipc_sessionmatchingengine = ::nasdaq::nsmequities::sessionmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct imbalance_indicated_message {

    ipc_sessionmatchingengine::timestamp timestamp;
    ipc_sessionmatchingengine::symbol symbol;
    ipc_sessionmatchingengine::cross cross;
    ipc_sessionmatchingengine::price price;
    ipc_sessionmatchingengine::paired_quantity paired_quantity;
    ipc_sessionmatchingengine::imbalance_quantity imbalance_quantity;
    ipc_sessionmatchingengine::imbalance_direction imbalance_direction;
    ipc_sessionmatchingengine::far_price far_price;
    ipc_sessionmatchingengine::near_price near_price;
    ipc_sessionmatchingengine::reference_price reference_price;
    ipc_sessionmatchingengine::price_variation price_variation;
    ipc_sessionmatchingengine::early early;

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
static_assert(offsetof(imbalance_indicated_message, far_price) == 42, "unexpected offset of imbalance_indicated_message::far_price");
static_assert(offsetof(imbalance_indicated_message, near_price) == 46, "unexpected offset of imbalance_indicated_message::near_price");
static_assert(offsetof(imbalance_indicated_message, reference_price) == 50, "unexpected offset of imbalance_indicated_message::reference_price");
static_assert(offsetof(imbalance_indicated_message, price_variation) == 54, "unexpected offset of imbalance_indicated_message::price_variation");
static_assert(offsetof(imbalance_indicated_message, early) == 55, "unexpected offset of imbalance_indicated_message::early");
static_assert(sizeof(imbalance_indicated_message) == 56, "unexpected sizeof imbalance_indicated_message");

#pragma pack(pop)
}
