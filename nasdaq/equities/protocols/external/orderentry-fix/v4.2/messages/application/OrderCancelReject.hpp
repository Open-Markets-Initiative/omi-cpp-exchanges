#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/CxlRejReason.hpp"
#include "../../fields/CxlRejResponseTo.hpp"
#include "../../fields/OrdStatus.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Text.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// OrderCancelReject message, MsgType 9
struct OrderCancelReject {

    char msg_type = '9';

    OrderID order_id;
    ClOrdID cl_ord_id;
    OrigClOrdID orig_cl_ord_id;
    OrdStatus ord_status;
    ClientID client_id;
    CxlRejReason cxl_rej_reason;
    CxlRejResponseTo cxl_rej_response_to;
    Text text;
};

#pragma pack(pop)
}
