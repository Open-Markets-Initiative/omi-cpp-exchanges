#pragma once

#include <cstdint>
#include "FixTags.hpp"

namespace iexiexequities::order_entry {

#pragma pack(push, 1)
struct BusinessMessageReject {
    uint32_t ref_seq_num;
    char ref_msg_type[256];
    int32_t business_reject_reason;
    char text[256];
};
#pragma pack(pop)

}  // namespace iexiexequities::order_entry
