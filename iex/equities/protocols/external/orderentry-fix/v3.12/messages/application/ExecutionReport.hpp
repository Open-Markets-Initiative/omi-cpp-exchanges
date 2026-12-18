#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/AntiInternalizationQualifiersAIQID.hpp"
#include "../../fields/AvgPrice.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/CumQty.hpp"
#include "../../fields/EffectiveLimitPrice.hpp"
#include "../../fields/ExecID.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/ExecRefID.hpp"
#include "../../fields/ExecTransType.hpp"
#include "../../fields/ExecType.hpp"
#include "../../fields/ExpireTime.hpp"
#include "../../fields/ExtendedExecInst.hpp"
#include "../../fields/FeeCode.hpp"
#include "../../fields/LastMkt.hpp"
#include "../../fields/LeavesQty.hpp"
#include "../../fields/MEOrderID.hpp"
#include "../../fields/MaxFloor.hpp"
#include "../../fields/MinQty.hpp"
#include "../../fields/OrdStatus.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderCapacity.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigTime.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/STPReason.hpp"
#include "../../fields/SecondaryOrderID.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/SymbolSfx.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TradeLiquidityIndicator.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// ExecutionReport message, MsgType 8
struct ExecutionReport {

    char msg_type = '8';

    AvgPrice avg_price;
    ClOrdID cl_ord_id;
    CumQty cum_qty;
    ExecID exec_id;
    ExecInst exec_inst;
    ExecRefID exec_ref_id;
    ExecTransType exec_trans_type;
    LastMkt last_mkt;
    OrderID order_id;
    OrderQty order_qty;
    OrdStatus ord_status;
    OrdType ord_type;
    OrigTime orig_time;
    Price price;
    OrderCapacity order_capacity;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
    ClientID client_id;
    ExpireTime expire_time;
    ExecType exec_type;
    LeavesQty leaves_qty;
    MinQty min_qty;
    MaxFloor max_floor;
    Account account;
    SymbolSfx symbol_sfx;
    SecondaryOrderID secondary_order_id;
    AntiInternalizationQualifiersAIQID anti_internalization_qualifiers_aiqid;
    ExtendedExecInst extended_exec_inst;
    EffectiveLimitPrice effective_limit_price;
    TradeLiquidityIndicator trade_liquidity_indicator;
    FeeCode fee_code;
    STPReason stpreason;
    MEOrderID meorder_id;
};

#pragma pack(pop)
}
