#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/Token.hpp"
#include "../types/BreakReason.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Auction.hpp"
#include "../types/AggressorSide.hpp"

namespace nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026 {

namespace ipc_complete_v20260907_matchingenginemtbtfeed = ::nseindia::nsefo::complete::v20260907::matchingenginemtbtfeed::ipc::v2026;

#pragma pack(push, 1)

struct trade_broken_message {

    ipc_complete_v20260907_matchingenginemtbtfeed::timestamp timestamp;
    ipc_complete_v20260907_matchingenginemtbtfeed::aggressor_order_id aggressor_order_id;
    ipc_complete_v20260907_matchingenginemtbtfeed::resting_order_id resting_order_id;
    ipc_complete_v20260907_matchingenginemtbtfeed::execution_id execution_id;
    ipc_complete_v20260907_matchingenginemtbtfeed::token token;
    ipc_complete_v20260907_matchingenginemtbtfeed::break_reason break_reason;
    ipc_complete_v20260907_matchingenginemtbtfeed::price price;
    ipc_complete_v20260907_matchingenginemtbtfeed::quantity quantity;
    ipc_complete_v20260907_matchingenginemtbtfeed::auction auction;
    ipc_complete_v20260907_matchingenginemtbtfeed::aggressor_side aggressor_side;

    // parse method
    static trade_broken_message* parse(std::byte* buffer) {
        return reinterpret_cast<trade_broken_message*>(buffer);
    }

    // parse method const
    static const trade_broken_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const trade_broken_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(trade_broken_message, timestamp) == 0, "unexpected offset of trade_broken_message::timestamp");
static_assert(offsetof(trade_broken_message, aggressor_order_id) == 8, "unexpected offset of trade_broken_message::aggressor_order_id");
static_assert(offsetof(trade_broken_message, resting_order_id) == 16, "unexpected offset of trade_broken_message::resting_order_id");
static_assert(offsetof(trade_broken_message, execution_id) == 24, "unexpected offset of trade_broken_message::execution_id");
static_assert(offsetof(trade_broken_message, token) == 32, "unexpected offset of trade_broken_message::token");
static_assert(offsetof(trade_broken_message, break_reason) == 36, "unexpected offset of trade_broken_message::break_reason");
static_assert(offsetof(trade_broken_message, price) == 37, "unexpected offset of trade_broken_message::price");
static_assert(offsetof(trade_broken_message, quantity) == 45, "unexpected offset of trade_broken_message::quantity");
static_assert(offsetof(trade_broken_message, auction) == 49, "unexpected offset of trade_broken_message::auction");
static_assert(offsetof(trade_broken_message, aggressor_side) == 50, "unexpected offset of trade_broken_message::aggressor_side");
static_assert(sizeof(trade_broken_message) == 51, "unexpected sizeof trade_broken_message");

#pragma pack(pop)
}
