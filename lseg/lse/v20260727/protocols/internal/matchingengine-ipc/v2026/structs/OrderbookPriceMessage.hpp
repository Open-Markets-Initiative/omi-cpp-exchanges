#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/PriceType.hpp"
#include "../types/Price.hpp"
#include "../types/PriceSource.hpp"

namespace lseg::lse::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::lseg::lse::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct orderbook_price_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::instrument_id instrument_id;
    ipc_matchingengine::price_type price_type;
    ipc_matchingengine::price price;
    ipc_matchingengine::price_source price_source;

    // parse method
    static orderbook_price_message* parse(std::byte* buffer) {
        return reinterpret_cast<orderbook_price_message*>(buffer);
    }

    // parse method const
    static const orderbook_price_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const orderbook_price_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(orderbook_price_message, timestamp) == 0, "unexpected offset of orderbook_price_message::timestamp");
static_assert(offsetof(orderbook_price_message, instrument_id) == 8, "unexpected offset of orderbook_price_message::instrument_id");
static_assert(offsetof(orderbook_price_message, price_type) == 12, "unexpected offset of orderbook_price_message::price_type");
static_assert(offsetof(orderbook_price_message, price) == 13, "unexpected offset of orderbook_price_message::price");
static_assert(offsetof(orderbook_price_message, price_source) == 21, "unexpected offset of orderbook_price_message::price_source");
static_assert(sizeof(orderbook_price_message) == 22, "unexpected sizeof orderbook_price_message");

#pragma pack(pop)
}
