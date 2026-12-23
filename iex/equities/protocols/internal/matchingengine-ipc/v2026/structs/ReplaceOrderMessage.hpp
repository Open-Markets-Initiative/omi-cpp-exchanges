#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/ShortSale.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/OrderType.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/Display.hpp"
#include "../types/CrossType.hpp"
#include "../types/Peg.hpp"
#include "../types/Instruction.hpp"
#include "../types/PegDifference.hpp"
#include "../types/MinQty.hpp"
#include "../types/SelfMatchGroup.hpp"
#include "../types/SelfMatchModifier.hpp"
#include "../types/PostOnly.hpp"
#include "../types/TradeNow.hpp"
#include "../types/PegFixing.hpp"
#include "../types/MaxFloor.hpp"
#include "../types/RandomReserve.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::iex::iexequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::order_id order_id;
    ipc_matchingengine::replacement_id replacement_id;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::side side;
    ipc_matchingengine::short_sale short_sale;
    ipc_matchingengine::price price;
    ipc_matchingengine::quantity quantity;
    ipc_matchingengine::order_type order_type;
    ipc_matchingengine::time_in_force time_in_force;
    ipc_matchingengine::display display;
    ipc_matchingengine::cross_type cross_type;
    ipc_matchingengine::peg peg;
    ipc_matchingengine::instruction instruction;
    ipc_matchingengine::peg_difference peg_difference;
    ipc_matchingengine::min_qty min_qty;
    ipc_matchingengine::self_match_group self_match_group;
    ipc_matchingengine::self_match_modifier self_match_modifier;
    ipc_matchingengine::post_only post_only;
    ipc_matchingengine::trade_now trade_now;
    ipc_matchingengine::peg_fixing peg_fixing;
    ipc_matchingengine::max_floor max_floor;
    ipc_matchingengine::random_reserve random_reserve;

    // parse method
    static replace_order_message* parse(std::byte* buffer) {
        return reinterpret_cast<replace_order_message*>(buffer);
    }

    // parse method const
    static const replace_order_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const replace_order_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(replace_order_message, timestamp) == 0, "unexpected offset of replace_order_message::timestamp");
static_assert(offsetof(replace_order_message, sequence) == 8, "unexpected offset of replace_order_message::sequence");
static_assert(offsetof(replace_order_message, order_id) == 16, "unexpected offset of replace_order_message::order_id");
static_assert(offsetof(replace_order_message, replacement_id) == 24, "unexpected offset of replace_order_message::replacement_id");
static_assert(offsetof(replace_order_message, symbol) == 32, "unexpected offset of replace_order_message::symbol");
static_assert(offsetof(replace_order_message, side) == 40, "unexpected offset of replace_order_message::side");
static_assert(offsetof(replace_order_message, short_sale) == 41, "unexpected offset of replace_order_message::short_sale");
static_assert(offsetof(replace_order_message, price) == 42, "unexpected offset of replace_order_message::price");
static_assert(offsetof(replace_order_message, quantity) == 50, "unexpected offset of replace_order_message::quantity");
static_assert(offsetof(replace_order_message, order_type) == 54, "unexpected offset of replace_order_message::order_type");
static_assert(offsetof(replace_order_message, time_in_force) == 55, "unexpected offset of replace_order_message::time_in_force");
static_assert(offsetof(replace_order_message, display) == 56, "unexpected offset of replace_order_message::display");
static_assert(offsetof(replace_order_message, cross_type) == 57, "unexpected offset of replace_order_message::cross_type");
static_assert(offsetof(replace_order_message, peg) == 58, "unexpected offset of replace_order_message::peg");
static_assert(offsetof(replace_order_message, instruction) == 59, "unexpected offset of replace_order_message::instruction");
static_assert(offsetof(replace_order_message, peg_difference) == 60, "unexpected offset of replace_order_message::peg_difference");
static_assert(offsetof(replace_order_message, min_qty) == 68, "unexpected offset of replace_order_message::min_qty");
static_assert(offsetof(replace_order_message, self_match_group) == 72, "unexpected offset of replace_order_message::self_match_group");
static_assert(offsetof(replace_order_message, self_match_modifier) == 80, "unexpected offset of replace_order_message::self_match_modifier");
static_assert(offsetof(replace_order_message, post_only) == 81, "unexpected offset of replace_order_message::post_only");
static_assert(offsetof(replace_order_message, trade_now) == 82, "unexpected offset of replace_order_message::trade_now");
static_assert(offsetof(replace_order_message, peg_fixing) == 83, "unexpected offset of replace_order_message::peg_fixing");
static_assert(offsetof(replace_order_message, max_floor) == 84, "unexpected offset of replace_order_message::max_floor");
static_assert(offsetof(replace_order_message, random_reserve) == 88, "unexpected offset of replace_order_message::random_reserve");
static_assert(sizeof(replace_order_message) == 92, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
