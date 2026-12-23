#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/MarketRequest.hpp"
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

struct market_state_request_message {

    ipc_matchingengine::timestamp timestamp;
    ipc_matchingengine::market_request market_request;
    ipc_matchingengine::market_action market_action;
    ipc_matchingengine::market_scope market_scope;
    ipc_matchingengine::symbol symbol;
    ipc_matchingengine::token token;
    ipc_matchingengine::halt_id halt_id;
    ipc_matchingengine::halt_reason halt_reason;
    ipc_matchingengine::market_operator market_operator;

    // parse method
    static market_state_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<market_state_request_message*>(buffer);
    }

    // parse method const
    static const market_state_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const market_state_request_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(market_state_request_message, timestamp) == 0, "unexpected offset of market_state_request_message::timestamp");
static_assert(offsetof(market_state_request_message, market_request) == 8, "unexpected offset of market_state_request_message::market_request");
static_assert(offsetof(market_state_request_message, market_action) == 16, "unexpected offset of market_state_request_message::market_action");
static_assert(offsetof(market_state_request_message, market_scope) == 17, "unexpected offset of market_state_request_message::market_scope");
static_assert(offsetof(market_state_request_message, symbol) == 18, "unexpected offset of market_state_request_message::symbol");
static_assert(offsetof(market_state_request_message, token) == 34, "unexpected offset of market_state_request_message::token");
static_assert(offsetof(market_state_request_message, halt_id) == 38, "unexpected offset of market_state_request_message::halt_id");
static_assert(offsetof(market_state_request_message, halt_reason) == 46, "unexpected offset of market_state_request_message::halt_reason");
static_assert(offsetof(market_state_request_message, market_operator) == 47, "unexpected offset of market_state_request_message::market_operator");
static_assert(sizeof(market_state_request_message) == 55, "unexpected sizeof market_state_request_message");

#pragma pack(pop)
}
