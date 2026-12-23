#pragma once

#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/OrderType.hpp"
#include "../types/TimeInForce.hpp"

namespace iex::iexoptions::basicinboundsequencermatchingengine::ipc::v2026 {

using ::iex::iexoptions::matchingengine::ipc::v2026::replace_order_message;

}
