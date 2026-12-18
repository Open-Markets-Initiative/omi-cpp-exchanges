#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// OrderCancelRequest message, MsgType F
struct OrderCancelRequest {

    char msg_type = 'F';

    OrigClOrdID orig_cl_ord_id;
    ClOrdID cl_ord_id;
    Symbol symbol;
    Side side;
    OrderQty order_qty;
    OrderID order_id;
    ClientID client_id;
};

#pragma pack(pop)
}
