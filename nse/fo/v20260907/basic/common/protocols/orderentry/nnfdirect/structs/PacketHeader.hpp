#pragma once

#include <cstddef>
#include "../types/PacketLength.hpp"
#include "../types/PacketSequenceNumber.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

struct packet_header {

    nnfdirect_orderentry::packet_length packet_length;
    nnfdirect_orderentry::packet_sequence_number packet_sequence_number;

    // parse method
    static packet_header* parse(std::byte* buffer) {
        return reinterpret_cast<packet_header*>(buffer);
    }

    // parse method const
    static const packet_header* parse(const std::byte* buffer) {
        return reinterpret_cast<const packet_header*>(buffer);
    }
};

// layout verification
static_assert(offsetof(packet_header, packet_length) == 0, "unexpected offset of packet_header::packet_length");
static_assert(offsetof(packet_header, packet_sequence_number) == 2, "unexpected offset of packet_header::packet_sequence_number");
static_assert(sizeof(packet_header) == 6, "unexpected sizeof packet_header");

#pragma pack(pop)
}
