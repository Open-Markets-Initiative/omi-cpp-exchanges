#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/ExecType.hpp"
#include "../../fields/NanosecondSendingTime.hpp"
#include "../../fields/NanosecondTransactTime.hpp"
#include "../../fields/TransactTime.hpp"

namespace iexoptions::order_entry {

#pragma pack(push, 1)

// ExecutionReport message, MsgType 8
struct ExecutionReport {

    char msg_type = '8';

    TransactTime transact_time;
    NanosecondSendingTime nanosecond_sending_time;
    NanosecondTransactTime nanosecond_transact_time;
    ExecType exec_type;
};

#pragma pack(pop)
}
