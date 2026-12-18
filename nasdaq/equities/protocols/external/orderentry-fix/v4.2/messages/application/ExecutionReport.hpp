#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/AvgPx.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/ContraBroker.hpp"
#include "../../fields/CumQty.hpp"
#include "../../fields/CustomerType.hpp"
#include "../../fields/DisplayInst.hpp"
#include "../../fields/ExecBroker.hpp"
#include "../../fields/ExecID.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/ExecRefID.hpp"
#include "../../fields/ExecTransType.hpp"
#include "../../fields/ExecType.hpp"
#include "../../fields/ExtendedReasonCode.hpp"
#include "../../fields/GroupId.hpp"
#include "../../fields/IntradayIndicativePrice.hpp"
#include "../../fields/LeavesQty.hpp"
#include "../../fields/LiquidityFlag.hpp"
#include "../../fields/MaxFloor.hpp"
#include "../../fields/NoContraBrokers.hpp"
#include "../../fields/OrdStatus.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/PegDifference.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Rule80A.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TradeDate.hpp"
#include "../../fields/TransactTime.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// ExecutionReport message, MsgType 8
struct ExecutionReport {

    char msg_type = '8';

    OrderID order_id;
    ExecID exec_id;
    ExecTransType exec_trans_type;
    ExecBroker exec_broker;
    ExecType exec_type;
    OrdStatus ord_status;
    Symbol symbol;
    Side side;
    GroupId group_id;
    OrderQty order_qty;
    LeavesQty leaves_qty;
    CumQty cum_qty;
    AvgPx avg_px;
    ExecRefID exec_ref_id;
    Account account;
    ClOrdID cl_ord_id;
    Price price;
    PegDifference peg_difference;
    ClientID client_id;
    ExecInst exec_inst;
    DisplayInst display_inst;
    TradeDate trade_date;
    TimeInForce time_in_force;
    OrdType ord_type;
    TransactTime transact_time;
    Rule80A rule80_a;
    LiquidityFlag liquidity_flag;
    MaxFloor max_floor;
    CustomerType customer_type;
    IntradayIndicativePrice intraday_indicative_price;
    ContraBroker contra_broker;
    NoContraBrokers no_contra_brokers;
    ExtendedReasonCode extended_reason_code;
};

#pragma pack(pop)
}
