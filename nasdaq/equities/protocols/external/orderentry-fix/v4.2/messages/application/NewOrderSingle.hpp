#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/AIQGroupID.hpp"
#include "../../fields/AIQStrategy.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/CrossTradeFlag.hpp"
#include "../../fields/CustomerType.hpp"
#include "../../fields/DisplayExecInst.hpp"
#include "../../fields/DisplayInst.hpp"
#include "../../fields/DisplayPegDifference.hpp"
#include "../../fields/DisplayPrice.hpp"
#include "../../fields/DisplayRange.hpp"
#include "../../fields/ExecBroker.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/ExpireTime.hpp"
#include "../../fields/FutSettDate.hpp"
#include "../../fields/GroupId.hpp"
#include "../../fields/HandlInst.hpp"
#include "../../fields/LocateBroker.hpp"
#include "../../fields/LocateReqd.hpp"
#include "../../fields/MarketabilityInstructions.hpp"
#include "../../fields/MaxFloor.hpp"
#include "../../fields/MinQty.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/PegDifference.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Rule80A.hpp"
#include "../../fields/SettlmntTyp.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/Text.hpp"
#include "../../fields/TimeInForce.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// NewOrderSingle message, MsgType D
struct NewOrderSingle {

    char msg_type = 'D';

    ClOrdID cl_ord_id;
    HandlInst handl_inst;
    Symbol symbol;
    Side side;
    GroupId group_id;
    OrderQty order_qty;
    OrdType ord_type;
    Price price;
    ClientID client_id;
    ExecBroker exec_broker;
    Account account;
    SettlmntTyp settlmnt_typ;
    FutSettDate fut_sett_date;
    ExecInst exec_inst;
    DisplayInst display_inst;
    MinQty min_qty;
    MaxFloor max_floor;
    LocateReqd locate_reqd;
    TimeInForce time_in_force;
    Rule80A rule80_a;
    PegDifference peg_difference;
    Text text;
    ExpireTime expire_time;
    MarketabilityInstructions marketability_instructions;
    DisplayRange display_range;
    DisplayExecInst display_exec_inst;
    DisplayPrice display_price;
    DisplayPegDifference display_peg_difference;
    CrossTradeFlag cross_trade_flag;
    CustomerType customer_type;
    LocateBroker locate_broker;
    AIQStrategy aiqstrategy;
    AIQGroupID aiqgroup_id;
};

#pragma pack(pop)
}
