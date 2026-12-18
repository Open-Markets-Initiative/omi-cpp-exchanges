#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/Text.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// Logout message, MsgType 5
struct Logout {

    char msg_type = '5';

    Text text;
};

#pragma pack(pop)
}
