#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../structs/SbeGroupSupport.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;


#pragma pack(push, 1)

// Invalid Message Length Response Message
struct invalid_message_length_response_message {

    struct fields_type {
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::invalid_message_length_response_message, {}, {}, {}, {}, {}, {}, {}, {}};

    static constexpr std::size_t max_message_size = 1280;
    static constexpr std::size_t tail_capacity = max_message_size - sizeof(nnfdirect_orderentry::packet_header) - sizeof(nnfdirect_orderentry::checksum) - sizeof(nnfdirect_orderentry::message_header);

    std::byte tail[tail_capacity];

    // tail buffer accessors
    const std::byte* tail_begin() const { return tail; }
    const std::byte* tail_end() const {
        auto sz = header.packet_length.get().value();
        return sz == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)
            ? tail + tail_capacity
            : tail + (sz - sizeof(nnfdirect_orderentry::packet_header) - sizeof(nnfdirect_orderentry::checksum) - sizeof(nnfdirect_orderentry::message_header));
    }

    // sequential access to variable-length regions
    external_var_data returned_request() const {
        return { tail_begin(), static_cast<std::size_t>(message_header.message_length.get().value() - 40), tail_end() };
    }


    // parse method
    static invalid_message_length_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<invalid_message_length_response_message*>(buffer);
    }

    // parse method const
    static const invalid_message_length_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const invalid_message_length_response_message*>(buffer);
    }

};

// layout verification
static_assert(sizeof(invalid_message_length_response_message::fields_type) == 1, "unexpected sizeof invalid_message_length_response_message::fields_type");

#pragma pack(pop)
}

#include "details/InvalidMessageLengthResponseMessageWriter.hpp"
#include "details/InvalidMessageLengthResponseMessageReader.hpp"
