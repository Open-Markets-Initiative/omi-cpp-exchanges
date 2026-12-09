#pragma once

#include <ostream>
#include <string_view>

#include "../structs/MessageHeader.hpp"

namespace nse::nsefo::basicmatchingengine::ipc::v2026_basic {

namespace ipc_basicmatchingengine = ::nse::nsefo::basicmatchingengine::ipc::v2026_basic;

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",message_type=\"" << value.message_type.get().value() << '"'
       ;
    return os;
}

}
