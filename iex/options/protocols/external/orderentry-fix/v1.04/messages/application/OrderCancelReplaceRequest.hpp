#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/CustomerOrFirm.hpp"
#include "../../fields/ExecInst.hpp"
#include "../../fields/MaturityDay.hpp"
#include "../../fields/MaturityMonthYear.hpp"
#include "../../fields/OpenClose.hpp"
#include "../../fields/OrdType.hpp"
#include "../../fields/OrderQty.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Price.hpp"
#include "../../fields/PutOrCall.hpp"
#include "../../fields/SecurityType.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/StrikePrice.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TimeInForce.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// OrderCancelReplaceRequest message, MsgType G
struct OrderCancelReplaceRequest {

    char msg_type = 'G';

    Account account;
    ClOrdID cl_ord_id;
    ExecInst exec_inst;
    OrderQty order_qty;
    OrdType ord_type;
    OrigClOrdID orig_cl_ord_id;
    Price price;
    Side side;
    Symbol symbol;
    TimeInForce time_in_force;
    TransactTime transact_time;
    OpenClose open_close;
    SecurityType security_type;
    MaturityMonthYear maturity_month_year;
    PutOrCall put_or_call;
    StrikePrice strike_price;
    CustomerOrFirm customer_or_firm;
    MaturityDay maturity_day;
};

#pragma pack(pop)
}
