#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/SymbolSfx.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// OrderCancelRequest message, MsgType F
struct OrderCancelRequest {

    char msg_type = 'F';

    ClOrdID cl_ord_id;
    OrderQty order_qty;
    OrigClOrdID orig_cl_ord_id;
    Side side;
    Symbol symbol;
    TransactTime transact_time;
    SymbolSfx symbol_sfx;
};

#pragma pack(pop)
}
