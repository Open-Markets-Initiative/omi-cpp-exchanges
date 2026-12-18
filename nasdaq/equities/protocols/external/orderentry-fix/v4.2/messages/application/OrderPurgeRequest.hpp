#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Account.hpp"
#include "../../fields/ClOrdID.hpp"
#include "../../fields/ClientID.hpp"
#include "../../fields/GroupId.hpp"
#include "../../fields/PurgeRequestType.hpp"
#include "../../fields/Side.hpp"
#include "../../fields/Symbol.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// OrderPurgeRequest message, MsgType PQ
struct OrderPurgeRequest {

    char msg_type[2] = {'P','Q'};

    Account account;
    PurgeRequestType purge_request_type;
    ClientID client_id;
    Symbol symbol;
    Side side;
    GroupId group_id;
    ClOrdID cl_ord_id;
};

#pragma pack(pop)
}
