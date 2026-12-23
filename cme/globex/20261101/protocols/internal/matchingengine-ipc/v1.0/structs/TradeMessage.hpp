#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/TradeNumber.hpp"
#include "../types/MatchEvent.hpp"
#include "../types/EndsEvent.hpp"
#include "../types/SecurityId.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Auction.hpp"

namespace cme::matchingengine::v0 {

namespace ipc_matchingengine = ::cme::matchingengine::v0;

#pragma pack(push, 1)

struct trade_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::aggressor_order_id aggressor_order_id;
    ipc_matchingengine::resting_order_id resting_order_id;
    ipc_matchingengine::execution_id execution_id;
    ipc_matchingengine::trade_number trade_number;
    ipc_matchingengine::match_event match_event;
    ipc_matchingengine::ends_event ends_event;
    ipc_matchingengine::security_id security_id;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::auction auction;

    // parse method
    static trade_message* parse(std::byte* buffer) {
        return reinterpret_cast<trade_message*>(buffer);
    }

    // parse method const
    static const trade_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trade_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(trade_message, timestamp) == 0, "unexpected offset of trade_message::timestamp");
static_assert(offsetof(trade_message, aggressor_order_id) == 8, "unexpected offset of trade_message::aggressor_order_id");
static_assert(offsetof(trade_message, resting_order_id) == 16, "unexpected offset of trade_message::resting_order_id");
static_assert(offsetof(trade_message, execution_id) == 24, "unexpected offset of trade_message::execution_id");
static_assert(offsetof(trade_message, trade_number) == 32, "unexpected offset of trade_message::trade_number");
static_assert(offsetof(trade_message, match_event) == 36, "unexpected offset of trade_message::match_event");
static_assert(offsetof(trade_message, ends_event) == 40, "unexpected offset of trade_message::ends_event");
static_assert(offsetof(trade_message, security_id) == 41, "unexpected offset of trade_message::security_id");
static_assert(offsetof(trade_message, price) == 45, "unexpected offset of trade_message::price");
static_assert(offsetof(trade_message, quantity) == 53, "unexpected offset of trade_message::quantity");
static_assert(offsetof(trade_message, auction) == 57, "unexpected offset of trade_message::auction");
static_assert(sizeof(trade_message) == 58, "unexpected sizeof trade_message");

#pragma pack(pop)
}
