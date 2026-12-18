#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/HandlInst.hpp"
#include "../../fields/IDSource.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/Rule80A.hpp"
#include "../../fields/SecurityID.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// NewOrderSingle message, MsgType D
struct NewOrderSingle {

    char msg_type = 'D';

    Account account;
    ClOrdID cl_ord_id;
    HandlInst handl_inst;
    IDSource idsource;
    OrderQty order_qty;
    OrdType ord_type;
    Price price;
    Rule80A rule80_a;
    SecurityID security_id;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
};

#pragma pack(pop)
}
