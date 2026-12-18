#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/TestReqID.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// Heartbeat message, MsgType 0
struct Heartbeat {

    char msg_type = '0';

    TestReqID test_req_id;
};

#pragma pack(pop)
}
