#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/RefMsgType.hpp"
#include "../../fields/RefSeqNum.hpp"
#include "../../fields/RefTagID.hpp"
#include "../../fields/SessionRejectReason.hpp"
#include "../../fields/Text.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// Reject message, MsgType 3
struct Reject {

    char msg_type = '3';

    RefSeqNum ref_seq_num;
    Text text;
    RefTagID ref_tag_id;
    RefMsgType ref_msg_type;
    SessionRejectReason session_reject_reason;
};

#pragma pack(pop)
}
