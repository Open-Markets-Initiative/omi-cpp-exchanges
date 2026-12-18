#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ContraBroker.hpp"
#include "../../fields/ExecID.hpp"
#include "../../fields/ExecRefID.hpp"
#include "../../fields/ExecTransType.hpp"
#include "../../fields/FeeCode.hpp"
#include "../../fields/LastPx.hpp"
#include "../../fields/LastShares.hpp"
#include "../../fields/NoContraBrokers.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrigTime.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/SymbolSfx.hpp"
#include "../../fields/TradeLiquidityIndicator.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// IEXTradeBust message, MsgType UCC
struct IEXTradeBust {

    char msg_type[3] = {'U','C','C'};

    ClOrdID cl_ord_id;
    ExecID exec_id;
    ExecRefID exec_ref_id;
    ExecTransType exec_trans_type;
    LastPx last_px;
    LastShares last_shares;
    OrderID order_id;
    OrigTime orig_time;
    Side side;
    Symbol symbol;
    TransactTime transact_time;
    ContraBroker contra_broker;
    NoContraBrokers no_contra_brokers;
    Account account;
    SymbolSfx symbol_sfx;
    TradeLiquidityIndicator trade_liquidity_indicator;
    FeeCode fee_code;
};

#pragma pack(pop)
}
