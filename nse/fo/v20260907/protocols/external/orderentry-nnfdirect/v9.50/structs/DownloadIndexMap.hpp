#pragma once

#include <cstddef>
#include "../types/NoOfRecords.hpp"
#include "../structs/BcastIndexMapDetails.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct download_index_map {

    nnfdirect_orderentry::no_of_records no_of_records;
    nnfdirect_orderentry::bcast_index_map_details bcast_index_map_details[10];

    // parse method
    static download_index_map* parse(std::byte* buffer) {
        return reinterpret_cast<download_index_map*>(buffer);
    }

    // parse method const
    static const download_index_map* parse(const std::byte* buffer) {
        return reinterpret_cast<const download_index_map*>(buffer);
    }
};

// layout verification
static_assert(offsetof(download_index_map, no_of_records) == 0, "unexpected offset of download_index_map::no_of_records");
static_assert(offsetof(download_index_map, bcast_index_map_details) == 2, "unexpected offset of download_index_map::bcast_index_map_details");
static_assert(sizeof(download_index_map) == 412, "unexpected sizeof download_index_map");

#pragma pack(pop)
}
