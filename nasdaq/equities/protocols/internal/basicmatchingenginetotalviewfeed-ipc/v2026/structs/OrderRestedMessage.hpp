#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"

namespace nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026 {

namespace ipc_basicmatchingenginetotalviewfeed = ::nasdaq::nsmequities::basicmatchingenginetotalviewfeed::ipc::v2026;

#pragma pack(push, 1)

struct order_rested_message {

    ipc_basicmatchingenginetotalviewfeed::timestamp timestamp;
    ipc_basicmatchingenginetotalviewfeed::order_id order_id;
    ipc_basicmatchingenginetotalviewfeed::symbol symbol;
    ipc_basicmatchingenginetotalviewfeed::side side;
    ipc_basicmatchingenginetotalviewfeed::price price;
    ipc_basicmatchingenginetotalviewfeed::quantity quantity;

    // parse method
    static order_rested_message* parse(std::byte* buffer) {
        return reinterpret_cast<order_rested_message*>(buffer);
    }

    // parse method const
    static const order_rested_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const order_rested_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(order_rested_message, timestamp) == 0, "unexpected offset of order_rested_message::timestamp");
static_assert(offsetof(order_rested_message, order_id) == 8, "unexpected offset of order_rested_message::order_id");
static_assert(offsetof(order_rested_message, symbol) == 16, "unexpected offset of order_rested_message::symbol");
static_assert(offsetof(order_rested_message, side) == 24, "unexpected offset of order_rested_message::side");
static_assert(offsetof(order_rested_message, price) == 25, "unexpected offset of order_rested_message::price");
static_assert(offsetof(order_rested_message, quantity) == 33, "unexpected offset of order_rested_message::quantity");
static_assert(sizeof(order_rested_message) == 37, "unexpected sizeof order_rested_message");

#pragma pack(pop)
}
