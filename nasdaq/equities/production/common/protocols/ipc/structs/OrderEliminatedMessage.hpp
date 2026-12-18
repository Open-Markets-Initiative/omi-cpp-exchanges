#pragma once

#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/TimeInForce.hpp"
#include "../types/Display.hpp"
#include "../types/EliminationReason.hpp"

namespace nasdaq::nsmequities::completematchingengine::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::order_eliminated_message;

}
