#pragma once

#include "GatewayRouterResponseMessageWriter.hpp"
#include <optional>
#include <stdexcept>
#include <string_view>

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;


inline sbe_var_data<std::uint32_t> read_cryptographic_tail(const gateway_router_response_message& msg) {
    return { msg.tail_begin(), msg.tail_end() };
}

}
