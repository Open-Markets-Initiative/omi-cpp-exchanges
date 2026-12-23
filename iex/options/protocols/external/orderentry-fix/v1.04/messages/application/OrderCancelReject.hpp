#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/AckStyle.hpp"
#include "../../fields/BulkAction.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/CxlRejResponseTo.hpp"
#include "../../fields/MPIDFilter.hpp"
#include "../../fields/NanosecondSendingTime.hpp"
#include "../../fields/NanosecondTransactTime.hpp"
#include "../../fields/OrdStatus.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/Text.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// OrderCancelReject message, MsgType 9
struct OrderCancelReject {

    char msg_type = '9';

    Account account;
    ClOrdID cl_ord_id;
    OrderID order_id;
    OrdStatus ord_status;
    OrigClOrdID orig_cl_ord_id;
    Symbol symbol;
    Text text;
    TransactTime transact_time;
    ClientID client_id;
    CxlRejResponseTo cxl_rej_response_to;
    NanosecondSendingTime nanosecond_sending_time;
    NanosecondTransactTime nanosecond_transact_time;
    AckStyle ack_style;
    MPIDFilter mpidfilter;
    BulkAction bulk_action;
};

#pragma pack(pop)
}
