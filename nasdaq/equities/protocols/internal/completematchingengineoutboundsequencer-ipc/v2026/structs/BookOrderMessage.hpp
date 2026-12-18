#pragma once

#include "internal/matchingengine-ipc/v2026/structs/BookOrderMessage.hpp"
#include "../types/Timestamp.hpp"
#include "../types/OrderId.hpp"
#include "../types/Symbol.hpp"
#include "../types/Side.hpp"
#include "../types/Price.hpp"
#include "../types/Quantity.hpp"
#include "../types/Display.hpp"
#include "../types/BookSequence.hpp"
#include "../types/BookPlace.hpp"

namespace nasdaq::nsmequities::completematchingengineoutboundsequencer::ipc::v2026 {

using ::nasdaq::nsmequities::matchingengine::ipc::v2026::book_order_message;

}
