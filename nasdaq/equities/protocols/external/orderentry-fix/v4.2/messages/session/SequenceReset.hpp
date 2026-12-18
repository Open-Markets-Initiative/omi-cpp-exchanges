#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/GapFillFlag.hpp"
#include "../../fields/NewSeqNo.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// SequenceReset message, MsgType 4
struct SequenceReset {

    char msg_type = '4';

    GapFillFlag gap_fill_flag;
    NewSeqNo new_seq_no;
};

#pragma pack(pop)
}
