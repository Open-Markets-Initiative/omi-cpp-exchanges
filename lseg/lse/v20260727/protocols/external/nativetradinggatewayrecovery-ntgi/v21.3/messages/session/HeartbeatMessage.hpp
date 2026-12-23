#pragma once

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

// Heartbeat Message
struct heartbeat_message {

    static constexpr auto name = "Heartbeat Message";

    // selected when message_type == '0'
    static constexpr auto field = "message_type";
    static constexpr char value = '0';

    // action properties
    static constexpr auto session = "Heartbeat";
};

}
