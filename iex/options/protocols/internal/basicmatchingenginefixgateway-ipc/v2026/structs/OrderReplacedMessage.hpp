#pragma once

#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/ReplacementId.hpp"
#include "../types/InstrumentId.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Arrival.hpp"

namespace iex::iexoptions::basicmatchingenginefixgateway::ipc::v2026 {

using ::iex::iexoptions::matchingengine::ipc::v2026::order_replaced_message;

}
