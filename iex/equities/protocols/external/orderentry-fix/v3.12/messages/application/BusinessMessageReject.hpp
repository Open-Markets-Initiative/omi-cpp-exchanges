#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/BusinessRejectReason.hpp"
#include "../../fields/RefMsgType.hpp"
#include "../../fields/RefSeqNum.hpp"
#include "../../fields/Text.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// BusinessMessageReject message, MsgType j
struct BusinessMessageReject {

    char msg_type = 'j';

    RefSeqNum ref_seq_num;
    RefMsgType ref_msg_type;
    BusinessRejectReason business_reject_reason;
    Text text;
};

#pragma pack(pop)
}
