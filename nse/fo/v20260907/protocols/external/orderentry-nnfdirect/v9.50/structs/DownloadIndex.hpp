#pragma once

#include <cstddef>
#include "../types/NoOfRecords.hpp"
#include "../structs/DownloadIndexDetails.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

struct download_index {

    nnfdirect_orderentry::no_of_records no_of_records;
    nnfdirect_orderentry::download_index_details download_index_details[17];

    // parse method
    static download_index* parse(std::byte* buffer) {
        return reinterpret_cast<download_index*>(buffer);
    }

    // parse method const
    static const download_index* parse(const std::byte* buffer) {
        return reinterpret_cast<const download_index*>(buffer);
    }
};

// layout verification
static_assert(offsetof(download_index, no_of_records) == 0, "unexpected offset of download_index::no_of_records");
static_assert(offsetof(download_index, download_index_details) == 2, "unexpected offset of download_index::download_index_details");
static_assert(sizeof(download_index) == 410, "unexpected sizeof download_index");

#pragma pack(pop)
}
