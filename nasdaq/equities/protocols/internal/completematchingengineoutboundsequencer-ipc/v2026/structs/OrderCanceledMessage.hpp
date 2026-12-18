#pragma once

#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Display.hpp"
#include "../types/Prevented.hpp"
#include "../types/PreventedLiquidity.hpp"
#include "../types/PreventedQuantity.hpp"
#include "../types/PreventedPrice.hpp"
#include "../types/PreventedStrategy.hpp"
#include "../types/EliminationReason.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::order_canceled_message;

}
