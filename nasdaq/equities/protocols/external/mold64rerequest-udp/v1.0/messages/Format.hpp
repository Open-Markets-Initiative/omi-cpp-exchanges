#pragma once

#include <ostream>
#include <string_view>

#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"

namespace nasdaq::common::mold64rerequest::udp::v1_0 {

namespace udp_mold64rerequest = ::nasdaq::common::mold64rerequest::udp::v1_0;

inline std::ostream& operator<<(std::ostream& os, const packet_header& value) {
    os << "session=\"" << value.session.get_trimmed().value() << '"'
       << ",sequence_number=" << value.sequence_number.get().value()
       << ",message_count=" << value.message_count.get().value()
       ;
    return os;
}

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",message_type=\"" << value.message_type.get().value() << '"'
       ;
    return os;
}

}
