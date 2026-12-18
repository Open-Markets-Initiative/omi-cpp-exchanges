#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/BusinessRejectReason.hpp"
#include "../../fields/RefMsgType.hpp"
#include "../../fields/RefSeqNum.hpp"
#include "../../fields/Text.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// BusinessMessageReject message, MsgType j
struct BusinessMessageReject {

    char msg_type = 'j';

    RefSeqNum ref_seq_num;
    Text text;
    RefMsgType ref_msg_type;
    BusinessRejectReason business_reject_reason;
};

#pragma pack(pop)
}
