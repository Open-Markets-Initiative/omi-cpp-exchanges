#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/Display.hpp"
#include "../types/Attribution.hpp"
#include "../types/CrossType.hpp"
#include "../types/Peg.hpp"
#include "../types/MinQty.hpp"
#include "../types/PegOffset.hpp"
#include "../types/PostOnly.hpp"
#include "../types/TradeNow.hpp"
#include "../types/ShortSale.hpp"
#include "../types/MaxFloor.hpp"
#include "../types/RandomReserve.hpp"
#include "../types/DiscretionPrice.hpp"
#include "../types/DiscretionType.hpp"
#include "../types/SelfMatchGroup.hpp"
#include "../types/SelfMatchLevel.hpp"
#include "../types/SelfMatchStrategy.hpp"
#include "../types/AiqStrategy.hpp"
#include "../types/ExpireTime.hpp"
#include "../types/ImbalanceOnly.hpp"
#include "../types/ProtectionPercent.hpp"
#include "../types/ProtectionAmount.hpp"
#include "../types/ExtendedClose.hpp"
#include "../types/ExtendedLifeBook.hpp"

namespace nasdaq::nsmequities::openmatchingengine::ipc::v2026 {

namespace ipc_openmatchingengine = ::nasdaq::nsmequities::openmatchingengine::ipc::v2026;

#pragma pack(push, 1)

struct replace_order_message {

    ipc_openmatchingengine::timestamp timestamp;
    ipc_openmatchingengine::sequence sequence;
    ipc_openmatchingengine::order_id order_id;
    ipc_openmatchingengine::replacement_id replacement_id;
    ipc_openmatchingengine::symbol symbol;
    ipc_openmatchingengine::side side;
    ipc_openmatchingengine::price price;
    ipc_openmatchingengine::quantity quantity;
    ipc_openmatchingengine::time_in_force time_in_force;
    ipc_openmatchingengine::display display;
    ipc_openmatchingengine::attribution attribution;
    ipc_openmatchingengine::cross_type cross_type;
    ipc_openmatchingengine::peg peg;
    ipc_openmatchingengine::min_qty min_qty;
    ipc_openmatchingengine::peg_offset peg_offset;
    ipc_openmatchingengine::post_only post_only;
    ipc_openmatchingengine::trade_now trade_now;
    ipc_openmatchingengine::short_sale short_sale;
    ipc_openmatchingengine::max_floor max_floor;
    ipc_openmatchingengine::random_reserve random_reserve;
    ipc_openmatchingengine::discretion_price discretion_price;
    ipc_openmatchingengine::discretion_type discretion_type;
    ipc_openmatchingengine::self_match_group self_match_group;
    ipc_openmatchingengine::self_match_level self_match_level;
    ipc_openmatchingengine::self_match_strategy self_match_strategy;
    ipc_openmatchingengine::aiq_strategy aiq_strategy;
    ipc_openmatchingengine::expire_time expire_time;
    ipc_openmatchingengine::imbalance_only imbalance_only;
    ipc_openmatchingengine::protection_percent protection_percent;
    ipc_openmatchingengine::protection_amount protection_amount;
    ipc_openmatchingengine::extended_close extended_close;
    ipc_openmatchingengine::extended_life_book extended_life_book;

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
static_assert(offsetof(replace_order_message, price) == 41, "unexpected offset of replace_order_message::price");
static_assert(offsetof(replace_order_message, quantity) == 49, "unexpected offset of replace_order_message::quantity");
static_assert(offsetof(replace_order_message, time_in_force) == 53, "unexpected offset of replace_order_message::time_in_force");
static_assert(offsetof(replace_order_message, display) == 54, "unexpected offset of replace_order_message::display");
static_assert(offsetof(replace_order_message, attribution) == 55, "unexpected offset of replace_order_message::attribution");
static_assert(offsetof(replace_order_message, cross_type) == 59, "unexpected offset of replace_order_message::cross_type");
static_assert(offsetof(replace_order_message, peg) == 60, "unexpected offset of replace_order_message::peg");
static_assert(offsetof(replace_order_message, min_qty) == 61, "unexpected offset of replace_order_message::min_qty");
static_assert(offsetof(replace_order_message, peg_offset) == 65, "unexpected offset of replace_order_message::peg_offset");
static_assert(offsetof(replace_order_message, post_only) == 69, "unexpected offset of replace_order_message::post_only");
static_assert(offsetof(replace_order_message, trade_now) == 70, "unexpected offset of replace_order_message::trade_now");
static_assert(offsetof(replace_order_message, short_sale) == 71, "unexpected offset of replace_order_message::short_sale");
static_assert(offsetof(replace_order_message, max_floor) == 72, "unexpected offset of replace_order_message::max_floor");
static_assert(offsetof(replace_order_message, random_reserve) == 76, "unexpected offset of replace_order_message::random_reserve");
static_assert(offsetof(replace_order_message, discretion_price) == 80, "unexpected offset of replace_order_message::discretion_price");
static_assert(offsetof(replace_order_message, discretion_type) == 88, "unexpected offset of replace_order_message::discretion_type");
static_assert(offsetof(replace_order_message, self_match_group) == 89, "unexpected offset of replace_order_message::self_match_group");
static_assert(offsetof(replace_order_message, self_match_level) == 97, "unexpected offset of replace_order_message::self_match_level");
static_assert(offsetof(replace_order_message, self_match_strategy) == 98, "unexpected offset of replace_order_message::self_match_strategy");
static_assert(offsetof(replace_order_message, aiq_strategy) == 99, "unexpected offset of replace_order_message::aiq_strategy");
static_assert(offsetof(replace_order_message, expire_time) == 100, "unexpected offset of replace_order_message::expire_time");
static_assert(offsetof(replace_order_message, imbalance_only) == 104, "unexpected offset of replace_order_message::imbalance_only");
static_assert(offsetof(replace_order_message, protection_percent) == 105, "unexpected offset of replace_order_message::protection_percent");
static_assert(offsetof(replace_order_message, protection_amount) == 109, "unexpected offset of replace_order_message::protection_amount");
static_assert(offsetof(replace_order_message, extended_close) == 117, "unexpected offset of replace_order_message::extended_close");
static_assert(offsetof(replace_order_message, extended_life_book) == 118, "unexpected offset of replace_order_message::extended_life_book");
static_assert(sizeof(replace_order_message) == 119, "unexpected sizeof replace_order_message");

#pragma pack(pop)
}
