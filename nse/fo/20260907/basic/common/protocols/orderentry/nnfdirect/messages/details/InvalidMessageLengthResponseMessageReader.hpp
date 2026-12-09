#pragma once

#include "InvalidMessageLengthResponseMessageWriter.hpp"
#include <optional>
#include <stdexcept>
#include <string_view>

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;


inline external_var_data read_returned_request(const invalid_message_length_response_message& msg) {
    return { msg.tail_begin(), static_cast<std::size_t>(msg.message_header.message_length.get().value() - 40), msg.tail_end() };
}

}
