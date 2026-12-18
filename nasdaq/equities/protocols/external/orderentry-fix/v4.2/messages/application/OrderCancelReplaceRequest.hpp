#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/AIQGroupID.hpp"
#include "../../fields/AIQStrategy.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/DisplayInst.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/HandlInst.hpp"
#include "../../fields/LocateReqd.hpp"
#include "../../fields/MaxFloor.hpp"
#include "../../fields/MinQty.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Rule80A.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TimeInForce.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// OrderCancelReplaceRequest message, MsgType G
struct OrderCancelReplaceRequest {

    char msg_type = 'G';

    OrigClOrdID orig_cl_ord_id;
    ClOrdID cl_ord_id;
    HandlInst handl_inst;
    Symbol symbol;
    Side side;
    OrderQty order_qty;
    OrdType ord_type;
    Price price;
    LocateReqd locate_reqd;
    OrderID order_id;
    ClientID client_id;
    ExecInst exec_inst;
    DisplayInst display_inst;
    TimeInForce time_in_force;
    Rule80A rule80_a;
    Account account;
    MinQty min_qty;
    MaxFloor max_floor;
    AIQStrategy aiqstrategy;
    AIQGroupID aiqgroup_id;
};

#pragma pack(pop)
}
