#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/GroupId.hpp"
#include "../../fields/PurgeRequestResponse.hpp"
#include "../../fields/PurgeRequestType.hpp"
#include "../../fields/RejectReason.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// OrderPurgeResponse message, MsgType PR
struct OrderPurgeResponse {

    char msg_type[2] = {'P','R'};

    Account account;
    PurgeRequestType purge_request_type;
    PurgeRequestResponse purge_request_response;
    RejectReason reject_reason;
    ClientID client_id;
    Symbol symbol;
    Side side;
    GroupId group_id;
    ClOrdID cl_ord_id;
};

#pragma pack(pop)
}
