#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/Reference.hpp"
#include "../types/Flags.hpp"
#include "../types/RoundLot.hpp"
#include "../types/LuldTier.hpp"
#include "../types/ShortSaleTest.hpp"
#include "../types/Halted.hpp"
#include "../types/OperationalHalt.hpp"
#include "../types/RetailLiquidity.hpp"
#include "../types/NumberPrefix.hpp"
#include "../types/Listed.hpp"

namespace iex::iexequities::matchingengine::ipc::v2026 {

namespace ipc_matchingengine = ::iex::iexequities::matchingengine::ipc::v2026;

#pragma pack(push, 1)

struct instrument_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::reference reference;
    ipc_matchingengine::flags flags;
    ipc_matchingengine::round_lot round_lot;
    ipc_matchingengine::luld_tier luld_tier;
    ipc_matchingengine::short_sale_test short_sale_test;
    ipc_matchingengine::halted halted;
    ipc_matchingengine::operational_halt operational_halt;
    ipc_matchingengine::retail_liquidity retail_liquidity;
    ipc_matchingengine::number_prefix number_prefix;
    ipc_matchingengine::listed listed;

    // parse method
    static instrument_message* parse(std::byte* buffer) {
        return reinterpret_cast<instrument_message*>(buffer);
    }

    // parse method const
    static const instrument_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const instrument_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(instrument_message, timestamp) == 0, "unexpected offset of instrument_message::timestamp");
static_assert(offsetof(instrument_message, sequence) == 8, "unexpected offset of instrument_message::sequence");
static_assert(offsetof(instrument_message, symbol) == 16, "unexpected offset of instrument_message::symbol");
static_assert(offsetof(instrument_message, reference) == 24, "unexpected offset of instrument_message::reference");
static_assert(offsetof(instrument_message, flags) == 32, "unexpected offset of instrument_message::flags");
static_assert(offsetof(instrument_message, round_lot) == 33, "unexpected offset of instrument_message::round_lot");
static_assert(offsetof(instrument_message, luld_tier) == 37, "unexpected offset of instrument_message::luld_tier");
static_assert(offsetof(instrument_message, short_sale_test) == 38, "unexpected offset of instrument_message::short_sale_test");
static_assert(offsetof(instrument_message, halted) == 39, "unexpected offset of instrument_message::halted");
static_assert(offsetof(instrument_message, operational_halt) == 40, "unexpected offset of instrument_message::operational_halt");
static_assert(offsetof(instrument_message, retail_liquidity) == 41, "unexpected offset of instrument_message::retail_liquidity");
static_assert(offsetof(instrument_message, number_prefix) == 42, "unexpected offset of instrument_message::number_prefix");
static_assert(offsetof(instrument_message, listed) == 44, "unexpected offset of instrument_message::listed");
static_assert(sizeof(instrument_message) == 48, "unexpected sizeof instrument_message");

#pragma pack(pop)
}
