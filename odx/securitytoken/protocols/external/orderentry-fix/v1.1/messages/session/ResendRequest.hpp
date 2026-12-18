#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/BeginSeqNo.hpp"
#include "../../fields/EndSeqNo.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// ResendRequest message, MsgType 2
struct ResendRequest {

    char msg_type = '2';

    BeginSeqNo begin_seq_no;
    EndSeqNo end_seq_no;
};

#pragma pack(pop)
}
