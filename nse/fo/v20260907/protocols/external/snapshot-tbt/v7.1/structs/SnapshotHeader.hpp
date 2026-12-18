#pragma once

#include <cstddef>
#include "../types/TransCode.hpp"
#include "../types/SizeType.hpp"
#include "../types/NumberOfRecords.hpp"
#include "../types/LastSequenceNumber.hpp"
#include "../types/StreamId.hpp"

namespace nseindia::nsefo::snapshot::tbt::v7_1 {

namespace tbt_snapshot = ::nseindia::nsefo::snapshot::tbt::v7_1;

#pragma pack(push, 1)

struct snapshot_header {

    tbt_snapshot::trans_code trans_code;
    tbt_snapshot::size_type size;
    tbt_snapshot::number_of_records number_of_records;
    tbt_snapshot::last_sequence_number last_sequence_number;
    tbt_snapshot::stream_id stream_id;

    // parse method
    static snapshot_header* parse(std::byte* buffer) {
        return reinterpret_cast<snapshot_header*>(buffer);
    }

    // parse method const
    static const snapshot_header* parse(const std::byte* buffer) {
        return reinterpret_cast<const snapshot_header*>(buffer);
    }
};

// layout verification
static_assert(offsetof(snapshot_header, trans_code) == 0, "unexpected offset of snapshot_header::trans_code");
static_assert(offsetof(snapshot_header, size) == 2, "unexpected offset of snapshot_header::size");
static_assert(offsetof(snapshot_header, number_of_records) == 6, "unexpected offset of snapshot_header::number_of_records");
static_assert(offsetof(snapshot_header, last_sequence_number) == 10, "unexpected offset of snapshot_header::last_sequence_number");
static_assert(offsetof(snapshot_header, stream_id) == 14, "unexpected offset of snapshot_header::stream_id");
static_assert(sizeof(snapshot_header) == 16, "unexpected sizeof snapshot_header");

#pragma pack(pop)
}
