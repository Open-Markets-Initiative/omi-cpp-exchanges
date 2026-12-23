#pragma once

#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/OpenQuantity.hpp"
#include "../types/Display.hpp"
#include "../types/Arrival.hpp"
#include "../types/OrderState.hpp"
#include "../types/Showing.hpp"
#include "../types/Attribution.hpp"

namespace nasdaq::nsmequities::completematchingengine::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::order_replaced_message;

}
