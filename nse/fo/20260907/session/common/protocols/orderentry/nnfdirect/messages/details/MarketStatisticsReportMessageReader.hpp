#pragma once

#include "MarketStatisticsReportMessageWriter.hpp"
#include <optional>
#include <stdexcept>
#include <string_view>

namespace nse::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50;


inline sbe_var_data<std::uint32_t> read_report_body(const market_statistics_report_message& msg) {
    return { msg.tail_begin(), msg.tail_end() };
}

}
