#pragma once

#include <cstddef>
#include "../types/IndexName.hpp"
#include "../types/Token.hpp"
#include "../types/LastUpdateDateTime.hpp"
#include "../types/Reserved1.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct download_index_details {

    nnfdirect_orderentry::index_name index_name;
    nnfdirect_orderentry::token token;
    nnfdirect_orderentry::last_update_date_time last_update_date_time;
    nnfdirect_orderentry::reserved_1 reserved_1;

    // parse method
    static download_index_details* parse(std::byte* buffer) {
        return reinterpret_cast<download_index_details*>(buffer);
    }

    // parse method const
    static const download_index_details* parse(const std::byte* buffer) {
        return reinterpret_cast<const download_index_details*>(buffer);
    }
};

// layout verification
static_assert(offsetof(download_index_details, index_name) == 0, "unexpected offset of download_index_details::index_name");
static_assert(offsetof(download_index_details, token) == 15, "unexpected offset of download_index_details::token");
static_assert(offsetof(download_index_details, last_update_date_time) == 19, "unexpected offset of download_index_details::last_update_date_time");
static_assert(offsetof(download_index_details, reserved_1) == 23, "unexpected offset of download_index_details::reserved_1");
static_assert(sizeof(download_index_details) == 24, "unexpected sizeof download_index_details");

#pragma pack(pop)
}
