#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/AvgPx.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ContraBroker.hpp"
#include "../../fields/CumQty.hpp"
#include "../../fields/ExecID.hpp"
#include "../../fields/ExecRestatementReason.hpp"
#include "../../fields/ExecTransType.hpp"
#include "../../fields/ExecType.hpp"
#include "../../fields/LastPx.hpp"
#include "../../fields/LastShares.hpp"
#include "../../fields/LeavesQty.hpp"
#include "../../fields/OrdRejReason.hpp"
#include "../../fields/OrdStatus.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Rule80A.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/Text.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"
#include "../../fields/TrdMatchID.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// ExecutionReport message, MsgType 8
struct ExecutionReport {

    char msg_type = '8';

    Account account;
    AvgPx avg_px;
    ClOrdID cl_ord_id;
    CumQty cum_qty;
    ExecID exec_id;
    ExecTransType exec_trans_type;
    LastPx last_px;
    LastShares last_shares;
    OrderID order_id;
    OrderQty order_qty;
    OrdStatus ord_status;
    OrdType ord_type;
    OrigClOrdID orig_cl_ord_id;
    Price price;
    Rule80A rule80_a;
    Side side;
    Symbol symbol;
    Text text;
    TimeInForce time_in_force;
    TransactTime transact_time;
    OrdRejReason ord_rej_reason;
    ExecType exec_type;
    LeavesQty leaves_qty;
    ExecRestatementReason exec_restatement_reason;
    ContraBroker contra_broker;
    TrdMatchID trd_match_id;
};

#pragma pack(pop)
}
