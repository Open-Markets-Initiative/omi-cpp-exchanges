#pragma once

#include <cstddef>
#include "../types/GoodTillDateSeconds.hpp"
#include "../types/GoodTillDays.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

#pragma pack(push, 1)

union good_till_date_1 {
    ::nseindia::nsefo::orderentry::nnfdirect::v9_50::good_till_date_seconds good_till_date_seconds;
    ::nseindia::nsefo::orderentry::nnfdirect::v9_50::good_till_days good_till_days{};
};

static_assert(sizeof(good_till_date_1) == 4, "unexpected sizeof good_till_date_1");

#pragma pack(pop)
}
