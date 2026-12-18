#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/CxlRejReason.hpp"
#include "../../fields/CxlRejResponseTo.hpp"
#include "../../fields/OrdStatus.hpp"
#include "../../fields/OrderID.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/SymbolSfx.hpp"
#include "../../fields/Text.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// OrderCancelReject message, MsgType 9
struct OrderCancelReject {

    char msg_type = '9';

    ClOrdID cl_ord_id;
    OrderID order_id;
    OrdStatus ord_status;
    OrigClOrdID orig_cl_ord_id;
    CxlRejReason cxl_rej_reason;
    CxlRejResponseTo cxl_rej_response_to;
    Account account;
    Text text;
    SymbolSfx symbol_sfx;
};

#pragma pack(pop)
}
