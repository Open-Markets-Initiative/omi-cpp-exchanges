#pragma once

#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/Partition.hpp"
#include "../types/PartitionSequence.hpp"

namespace lseg::lse::open::v20260727::matchingengineordercache::ipc::v2026 {

using ::lseg::lse::matchingengine::ipc::v2026::order_eliminated_message;

}
