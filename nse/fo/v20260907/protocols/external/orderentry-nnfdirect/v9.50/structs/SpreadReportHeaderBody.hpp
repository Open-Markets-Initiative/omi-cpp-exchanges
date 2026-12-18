#pragma once

#include <cstddef>
#include "../types/OrgScope.hpp"
#include "../types/ReportDate.hpp"
#include "../types/UserType.hpp"
#include "../types/BrokerNumber.hpp"
#include "../types/BrokerName.hpp"
#include "../types/TraderNumber.hpp"
#include "../types/TraderName.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct spread_report_header_body {

    nnfdirect_orderentry::org_scope org_scope;
    nnfdirect_orderentry::report_date report_date;
    nnfdirect_orderentry::user_type user_type;
    nnfdirect_orderentry::broker_number broker_number;
    nnfdirect_orderentry::broker_name broker_name;
    nnfdirect_orderentry::trader_number trader_number;
    nnfdirect_orderentry::trader_name trader_name;

    // parse method
    static spread_report_header_body* parse(std::byte* buffer) {
        return reinterpret_cast<spread_report_header_body*>(buffer);
    }

    // parse method const
    static const spread_report_header_body* parse(const std::byte* buffer) {
        return reinterpret_cast<const spread_report_header_body*>(buffer);
    }
};

// layout verification
static_assert(offsetof(spread_report_header_body, org_scope) == 0, "unexpected offset of spread_report_header_body::org_scope");
static_assert(offsetof(spread_report_header_body, report_date) == 1, "unexpected offset of spread_report_header_body::report_date");
static_assert(offsetof(spread_report_header_body, user_type) == 5, "unexpected offset of spread_report_header_body::user_type");
static_assert(offsetof(spread_report_header_body, broker_number) == 7, "unexpected offset of spread_report_header_body::broker_number");
static_assert(offsetof(spread_report_header_body, broker_name) == 12, "unexpected offset of spread_report_header_body::broker_name");
static_assert(offsetof(spread_report_header_body, trader_number) == 37, "unexpected offset of spread_report_header_body::trader_number");
static_assert(offsetof(spread_report_header_body, trader_name) == 41, "unexpected offset of spread_report_header_body::trader_name");
static_assert(sizeof(spread_report_header_body) == 67, "unexpected sizeof spread_report_header_body");

#pragma pack(pop)
}
