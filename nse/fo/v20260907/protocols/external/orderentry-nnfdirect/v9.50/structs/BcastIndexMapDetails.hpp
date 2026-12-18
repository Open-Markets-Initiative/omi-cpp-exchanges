#pragma once

#include <cstddef>
#include "../types/BcastName.hpp"
#include "../types/ChangedName.hpp"
#include "../types/DeleteFlag.hpp"
#include "../types/LastUpdateDateTime.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct bcast_index_map_details {

    nnfdirect_orderentry::bcast_name bcast_name;
    nnfdirect_orderentry::changed_name changed_name;
    nnfdirect_orderentry::delete_flag delete_flag;
    nnfdirect_orderentry::last_update_date_time last_update_date_time;

    // parse method
    static bcast_index_map_details* parse(std::byte* buffer) {
        return reinterpret_cast<bcast_index_map_details*>(buffer);
    }

    // parse method const
    static const bcast_index_map_details* parse(const std::byte* buffer) {
        return reinterpret_cast<const bcast_index_map_details*>(buffer);
    }
};

// layout verification
static_assert(offsetof(bcast_index_map_details, bcast_name) == 0, "unexpected offset of bcast_index_map_details::bcast_name");
static_assert(offsetof(bcast_index_map_details, changed_name) == 26, "unexpected offset of bcast_index_map_details::changed_name");
static_assert(offsetof(bcast_index_map_details, delete_flag) == 36, "unexpected offset of bcast_index_map_details::delete_flag");
static_assert(offsetof(bcast_index_map_details, last_update_date_time) == 37, "unexpected offset of bcast_index_map_details::last_update_date_time");
static_assert(sizeof(bcast_index_map_details) == 41, "unexpected sizeof bcast_index_map_details");

#pragma pack(pop)
}
