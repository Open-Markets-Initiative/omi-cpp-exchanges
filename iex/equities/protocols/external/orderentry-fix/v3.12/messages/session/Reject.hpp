#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/RefSeqNum.hpp"
#include "../../fields/SessionRejectReason.hpp"
#include "../../fields/Text.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// Reject message, MsgType 3
struct Reject {

    char msg_type = '3';

    RefSeqNum ref_seq_num;
    SessionRejectReason session_reject_reason;
    Text text;
};

#pragma pack(pop)
}
