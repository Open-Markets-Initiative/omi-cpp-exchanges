#pragma once

#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/AggressorOrderId.hpp"
#include "../types/RestingOrderId.hpp"
#include "../types/ExecutionId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Auction.hpp"
#include "../types/ReplacedOrderId.hpp"
#include "../types/Partition.hpp"
#include "../types/RestingSequence.hpp"
#include "../types/AggressorSequence.hpp"

namespace lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026 {

using ::lseg::lse::matchingengine::ipc::v2026::trade_message;

}
