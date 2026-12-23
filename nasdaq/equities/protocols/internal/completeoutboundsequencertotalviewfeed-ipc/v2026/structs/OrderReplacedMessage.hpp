#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/OpenQuantity.hpp"
#include "../types/Display.hpp"
#include "../types/Arrival.hpp"
#include "../types/OrderState.hpp"
#include "../types/Showing.hpp"
#include "../types/Attribution.hpp"

namespace nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026 {

namespace ipc_completeoutboundsequencertotalviewfeed = ::nasdaq::nsmequities::completeoutboundsequencertotalviewfeed::ipc::v2026;

#pragma pack(push, 1)

struct order_replaced_message {

    ipc_completeoutboundsequencertotalviewfeed::timestamp timestamp;
    ipc_completeoutboundsequencertotalviewfeed::order_id order_id;
    ipc_completeoutboundsequencertotalviewfeed::replacement_id replacement_id;
    ipc_completeoutboundsequencertotalviewfeed::symbol symbol;
    ipc_completeoutboundsequencertotalviewfeed::side side;
    ipc_completeoutboundsequencertotalviewfeed::price price;
    ipc_completeoutboundsequencertotalviewfeed::quantity quantity;
    ipc_completeoutboundsequencertotalviewfeed::open_quantity open_quantity;
    ipc_completeoutboundsequencertotalviewfeed::display display;
    ipc_completeoutboundsequencertotalviewfeed::arrival arrival;
    ipc_completeoutboundsequencertotalviewfeed::order_state order_state;
    ipc_completeoutboundsequencertotalviewfeed::showing showing;
    ipc_completeoutboundsequencertotalviewfeed::attribution attribution;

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
static_assert(offsetof(order_replaced_message, symbol) == 24, "unexpected offset of order_replaced_message::symbol");
static_assert(offsetof(order_replaced_message, side) == 32, "unexpected offset of order_replaced_message::side");
static_assert(offsetof(order_replaced_message, price) == 33, "unexpected offset of order_replaced_message::price");
static_assert(offsetof(order_replaced_message, quantity) == 41, "unexpected offset of order_replaced_message::quantity");
static_assert(offsetof(order_replaced_message, open_quantity) == 45, "unexpected offset of order_replaced_message::open_quantity");
static_assert(offsetof(order_replaced_message, display) == 49, "unexpected offset of order_replaced_message::display");
static_assert(offsetof(order_replaced_message, arrival) == 50, "unexpected offset of order_replaced_message::arrival");
static_assert(offsetof(order_replaced_message, order_state) == 51, "unexpected offset of order_replaced_message::order_state");
static_assert(offsetof(order_replaced_message, showing) == 52, "unexpected offset of order_replaced_message::showing");
static_assert(offsetof(order_replaced_message, attribution) == 53, "unexpected offset of order_replaced_message::attribution");
static_assert(sizeof(order_replaced_message) == 57, "unexpected sizeof order_replaced_message");

#pragma pack(pop)
}
