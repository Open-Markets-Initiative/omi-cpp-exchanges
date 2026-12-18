#pragma once

#include <ostream>
#include <string_view>

#include "../structs/MessageHeader.hpp"

namespace nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026 {

namespace ipc_open_v20260907_matchingenginennfgateway = ::nseindia::nsefo::open::v20260907::matchingenginennfgateway::ipc::v2026;

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",message_type=\"" << value.message_type.get().value() << '"'
       ;
    return os;
}

}
