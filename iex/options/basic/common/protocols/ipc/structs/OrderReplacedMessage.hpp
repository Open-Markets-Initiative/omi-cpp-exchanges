#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Arrival.hpp"

namespace iex::iexoptions::basicmatchingengine::ipc::v2026 {

namespace ipc_basicmatchingengine = ::iex::iexoptions::basicmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct order_replaced_message {

    ipc_basicmatchingengine::timestamp timestamp;
    ipc_basicmatchingengine::order_id order_id;
    ipc_basicmatchingengine::replacement_id replacement_id;
    ipc_basicmatchingengine::instrument_id instrument_id;
    ipc_basicmatchingengine::side side;
    ipc_basicmatchingengine::price price;
    ipc_basicmatchingengine::quantity quantity;
    ipc_basicmatchingengine::arrival arrival;

    // parse method
    static order_replaced_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_replaced_message*>(buffer);
    }

    // parse method const
    static const order_replaced_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_replaced_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_replaced_message, timestamp) == 0, "unexpected offset of order_replaced_message::timestamp");
static_assert(offsetof(order_replaced_message, order_id) == 8, "unexpected offset of order_replaced_message::order_id");
static_assert(offsetof(order_replaced_message, replacement_id) == 16, "unexpected offset of order_replaced_message::replacement_id");
static_assert(offsetof(order_replaced_message, instrument_id) == 24, "unexpected offset of order_replaced_message::instrument_id");
static_assert(offsetof(order_replaced_message, side) == 28, "unexpected offset of order_replaced_message::side");
static_assert(offsetof(order_replaced_message, price) == 29, "unexpected offset of order_replaced_message::price");
static_assert(offsetof(order_replaced_message, quantity) == 37, "unexpected offset of order_replaced_message::quantity");
static_assert(offsetof(order_replaced_message, arrival) == 41, "unexpected offset of order_replaced_message::arrival");
static_assert(sizeof(order_replaced_message) == 42, "unexpected sizeof order_replaced_message");

#pragma pack(pop)
}
