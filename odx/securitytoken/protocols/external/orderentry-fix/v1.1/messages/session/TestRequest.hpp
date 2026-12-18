#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/TestReqID.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// TestRequest message, MsgType 1
struct TestRequest {

    char msg_type = '1';

    TestReqID test_req_id;
};

#pragma pack(pop)
}
