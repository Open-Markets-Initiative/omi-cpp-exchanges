#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Display.hpp"
#include "../types/EndsEvent.hpp"
#include "../types/MarketSession.hpp"
#include "../types/RefreshedFrom.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::iex::iexequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct order_rested_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::side side;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::display display;
    ipc_matchingengine::ends_event ends_event;
    ipc_matchingengine::market_session market_session;
    ipc_matchingengine::refreshed_from refreshed_from;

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
static_assert(offsetof(order_rested_message, display) == 37, "unexpected offset of order_rested_message::display");
static_assert(offsetof(order_rested_message, ends_event) == 38, "unexpected offset of order_rested_message::ends_event");
static_assert(offsetof(order_rested_message, market_session) == 39, "unexpected offset of order_rested_message::market_session");
static_assert(offsetof(order_rested_message, refreshed_from) == 40, "unexpected offset of order_rested_message::refreshed_from");
static_assert(sizeof(order_rested_message) == 48, "unexpected sizeof order_rested_message");

#pragma pack(pop)
}
