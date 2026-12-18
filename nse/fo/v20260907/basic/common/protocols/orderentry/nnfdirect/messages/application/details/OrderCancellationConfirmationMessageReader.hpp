#pragma once

#include "OrderCancellationConfirmationMessageWriter.hpp"
#include <optional>
#include <stdexcept>
#include <string_view>

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;


inline sbe_var_data<std::uint32_t> read_cancellation_confirmation_body(const order_cancellation_confirmation_message& msg) {
    return { msg.tail_begin(), msg.tail_end() };
}

}
