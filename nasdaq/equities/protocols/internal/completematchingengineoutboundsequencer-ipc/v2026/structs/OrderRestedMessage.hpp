#pragma once

#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/RefreshedFrom.hpp"
#include "../types/Repriced.hpp"
#include "../types/Display.hpp"
#include "../types/Attribution.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::order_rested_message;

}
