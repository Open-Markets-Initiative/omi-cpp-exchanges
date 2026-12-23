#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/MarketDecision.hpp"
#include "../types/MarketRequest.hpp"
#include "../types/MarketRefusal.hpp"
#include "../types/MarketAction.hpp"
#include "../types/MarketScope.hpp"
#include "../types/Symbol.hpp"
#include "../types/Token.hpp"
#include "../types/HaltId.hpp"
#include "../types/HaltReason.hpp"
#include "../types/MarketOperator.hpp"

namespace nseindia::nsefo::matchingengine::ipc::v2026_session {

namespace ipc_matchingengine = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

#pragma pack(push, 1)

struct market_state_decision_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::sequence sequence;
    ipc_matchingengine::market_decision market_decision;
    ipc_matchingengine::market_request market_request;
    ipc_matchingengine::market_refusal market_refusal;
    ipc_matchingengine::market_action market_action;
    ipc_matchingengine::market_scope market_scope;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::token token;
    ipc_matchingengine::halt_id halt_id;
    ipc_matchingengine::halt_reason halt_reason;
    ipc_matchingengine::market_operator market_operator;

    // parse method
    static market_state_decision_message* parse(std::byte* buffer) {
        return reinterpret_cast<market_state_decision_message*>(buffer);
    }

    // parse method const
    static const market_state_decision_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const market_state_decision_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(market_state_decision_message, timestamp) == 0, "unexpected offset of market_state_decision_message::timestamp");
static_assert(offsetof(market_state_decision_message, sequence) == 8, "unexpected offset of market_state_decision_message::sequence");
static_assert(offsetof(market_state_decision_message, market_decision) == 16, "unexpected offset of market_state_decision_message::market_decision");
static_assert(offsetof(market_state_decision_message, market_request) == 24, "unexpected offset of market_state_decision_message::market_request");
static_assert(offsetof(market_state_decision_message, market_refusal) == 32, "unexpected offset of market_state_decision_message::market_refusal");
static_assert(offsetof(market_state_decision_message, market_action) == 33, "unexpected offset of market_state_decision_message::market_action");
static_assert(offsetof(market_state_decision_message, market_scope) == 34, "unexpected offset of market_state_decision_message::market_scope");
static_assert(offsetof(market_state_decision_message, symbol) == 35, "unexpected offset of market_state_decision_message::symbol");
static_assert(offsetof(market_state_decision_message, token) == 51, "unexpected offset of market_state_decision_message::token");
static_assert(offsetof(market_state_decision_message, halt_id) == 55, "unexpected offset of market_state_decision_message::halt_id");
static_assert(offsetof(market_state_decision_message, halt_reason) == 63, "unexpected offset of market_state_decision_message::halt_reason");
static_assert(offsetof(market_state_decision_message, market_operator) == 64, "unexpected offset of market_state_decision_message::market_operator");
static_assert(sizeof(market_state_decision_message) == 72, "unexpected sizeof market_state_decision_message");

#pragma pack(pop)
}
