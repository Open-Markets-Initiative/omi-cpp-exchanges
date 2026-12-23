#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/AckStyle.hpp"
#include "../../fields/BulkAction.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/MPIDFilter.hpp"
#include "../../fields/OrigClOrdID.hpp"
#include "../../fields/Symbol.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// OrderCancelRequest message, MsgType F
struct OrderCancelRequest {

    char msg_type = 'F';

    ClOrdID cl_ord_id;
    OrigClOrdID orig_cl_ord_id;
    Symbol symbol;
    TransactTime transact_time;
    AckStyle ack_style;
    MPIDFilter mpidfilter;
    BulkAction bulk_action;
};

#pragma pack(pop)
}
