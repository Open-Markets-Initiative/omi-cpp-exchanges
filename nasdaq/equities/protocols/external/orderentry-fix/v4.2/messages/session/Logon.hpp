#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/EncryptMethod.hpp"
#include "../../fields/HeartBtInt.hpp"
#include "../../fields/RawData.hpp"
#include "../../fields/RawDataLength.hpp"
#include "../../fields/ResetSeqNumFlag.hpp"

namespace nsmequities::order_entry {

#pragma pack(push, 1)

// Logon message, MsgType A
struct Logon {

    char msg_type = 'A';

    EncryptMethod encrypt_method;
    HeartBtInt heart_bt_int;
    ResetSeqNumFlag reset_seq_num_flag;
    RawDataLength raw_data_length;
    RawData raw_data;
};

#pragma pack(pop)
}
