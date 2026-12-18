#pragma once

#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Auction.hpp"
#include "../types/RestingDisplay.hpp"
#include "../types/AggressorDisplay.hpp"
#include "../types/RestingMidpoint.hpp"
#include "../types/ReplacedOrderId.hpp"
#include "../types/RestingReserve.hpp"
#include "../types/AggressorExecutionId.hpp"
#include "../types/MarketSession.hpp"
#include "../types/RestingImproved.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::trade_message;

}
