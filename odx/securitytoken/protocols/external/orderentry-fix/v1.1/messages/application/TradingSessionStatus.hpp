#pragma once

#include <cstdint>
#include "../../FixTags.hpp"
#include "../../fields/TradSesMode.hpp"
#include "../../fields/TradSesStatus.hpp"
#include "../../fields/TradingSessionID.hpp"

namespace odxsecuritytoken::order_entry {

#pragma pack(push, 1)

// TradingSessionStatus message, MsgType h
struct TradingSessionStatus {

    char msg_type = 'h';

    TradingSessionID trading_session_id;
    TradSesMode trad_ses_mode;
    TradSesStatus trad_ses_status;
};

#pragma pack(pop)
}
