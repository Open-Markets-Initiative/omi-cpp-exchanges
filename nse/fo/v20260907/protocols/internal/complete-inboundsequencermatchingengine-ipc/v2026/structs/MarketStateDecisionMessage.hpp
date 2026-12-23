#pragma once

#include "internal/matchingengine-ipc/v2026.session/structs/MarketStateDecisionMessage.hpp"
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

namespace nseindia::nsefo::complete::v20260907::inboundsequencermatchingengine::ipc::v2026 {

using ::nseindia::nsefo::matchingengine::ipc::v2026_session::market_state_decision_message;

}
