#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/ExtendedExecInst.hpp"
#include "../../fields/HandlInst.hpp"
#include "../../fields/MinQty.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderCapacity.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/PegDifference.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/SymbolSfx.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// OrderCancelReplaceRequest message, MsgType G
struct OrderCancelReplaceRequest {

    char msg_type = 'G';

    ClOrdID cl_ord_id;
    ExecInst exec_inst;
    HandlInst handl_inst;
    OrderQty order_qty;
    OrdType ord_type;
    OrigClOrdID orig_cl_ord_id;
    OrderCapacity order_capacity;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
    Account account;
    Price price;
    SymbolSfx symbol_sfx;
    MinQty min_qty;
    ExtendedExecInst extended_exec_inst;
    PegDifference peg_difference;
};

#pragma pack(pop)
}
