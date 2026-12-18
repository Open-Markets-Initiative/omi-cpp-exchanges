#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/HeartBtInt.hpp"

namespace iexequities::order_entry {

#pragma pack(push, 1)

// Logon message, MsgType A
struct Logon {

    char msg_type = 'A';

    HeartBtInt heart_bt_int;
};

#pragma pack(pop)
}
