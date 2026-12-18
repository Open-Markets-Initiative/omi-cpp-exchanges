#pragma once

#include <cstddef>
#include "../types/FirstMessageSequenceNumber.hpp"
#include "../types/LastMessageSequenceNumber.hpp"

namespace iex::iexequities::iextpgapfill::tcp::v1_26 {

namespace tcp_iextpgapfill = ::iex::iexequities::iextpgapfill::tcp::v1_26;

#pragma pack(push, 1)

struct request_range_block {

    tcp_iextpgapfill::first_message_sequence_number first_message_sequence_number;
    tcp_iextpgapfill::last_message_sequence_number last_message_sequence_number;

    // parse method
    static request_range_block* parse(std::byte* buffer) {
        return reinterpret_cast<request_range_block*>(buffer);
    }

    // parse method const
    static const request_range_block* parse(const std::byte* buffer) {
        return reinterpret_cast<const request_range_block*>(buffer);
    }
};

// layout verification
static_assert(offsetof(request_range_block, first_message_sequence_number) == 0, "unexpected offset of request_range_block::first_message_sequence_number");
static_assert(offsetof(request_range_block, last_message_sequence_number) == 8, "unexpected offset of request_range_block::last_message_sequence_number");
static_assert(sizeof(request_range_block) == 16, "unexpected sizeof request_range_block");

#pragma pack(pop)
}
