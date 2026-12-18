#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/HandlInst.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Rule80A.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// OrderCancelReplaceRequest message, MsgType G
struct OrderCancelReplaceRequest {

    char msg_type = 'G';

    ClOrdID cl_ord_id;
    HandlInst handl_inst;
    OrderQty order_qty;
    OrdType ord_type;
    OrigClOrdID orig_cl_ord_id;
    Price price;
    Rule80A rule80_a;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
};

#pragma pack(pop)
}
