#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/RefSeqNum.hpp"
#include "../../fields/SessionRejectReason.hpp"
#include "../../fields/Text.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// SessionReject message, MsgType 3
struct SessionReject {

    char msg_type = '3';

    RefSeqNum ref_seq_num;
    Text text;
    SessionRejectReason session_reject_reason;
};

#pragma pack(pop)
}
