#pragma once

#include "internal/matchingengine-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/Symbol.hpp"
#include "../types/BreakReason.hpp"
#include "../types/AggressorExecutionId.hpp"

namespace nasdaq::nsmequities::completematchingengine::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::trade_broken_message;

}
