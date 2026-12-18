#pragma once

#include "InvalidMessageLengthResponseMessageWriter.hpp"
#include <optional>
#include <stdexcept>
#include <string_view>

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;


inline external_var_data read_returned_request(const invalid_message_length_response_message& msg) {
    return { msg.tail_begin(), static_cast<std::size_t>(msg.header.message_length.get().value() - 40), msg.tail_end() };
}

}
