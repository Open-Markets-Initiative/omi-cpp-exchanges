#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/SbeGroupSupport.hpp"
#include "../../structs/InnerHeader.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;


#pragma pack(push, 1)

// Update Local Database Data Message
struct update_local_database_data_message {

    struct fields_type {
        nnfdirect_orderentry::inner_header inner_header;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::update_local_database_data_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type))};

    static constexpr std::size_t max_message_size = 1280;
    static constexpr std::size_t tail_capacity = max_message_size - sizeof(nnfdirect_orderentry::message_header) - sizeof(fields_type);

    fields_type fields;
    std::byte tail[tail_capacity];

    // tail buffer accessors
    const std::byte* tail_begin() const { return tail; }
    const std::byte* tail_end() const {
        auto sz = header.message_length.get().value();
        return sz == sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type)
            ? tail + tail_capacity
            : tail + (sz - sizeof(nnfdirect_orderentry::message_header) - sizeof(fields_type));
    }

    // sequential access to variable-length regions
    external_var_data local_database_data() const {
        return { tail_begin(), static_cast<std::size_t>(header.message_length.get().value() - 80), tail_end() };
    }


    // parse method
    static update_local_database_data_message* parse(std::byte* buffer) {
        return reinterpret_cast<update_local_database_data_message*>(buffer);
    }

    // parse method const
    static const update_local_database_data_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const update_local_database_data_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(update_local_database_data_message::fields_type, inner_header) == 0, "unexpected offset of update_local_database_data_message::fields_type::inner_header");
static_assert(sizeof(update_local_database_data_message::fields_type) == 40, "unexpected sizeof update_local_database_data_message::fields_type");

#pragma pack(pop)
}

#include "details/UpdateLocalDatabaseDataMessageWriter.hpp"
#include "details/UpdateLocalDatabaseDataMessageReader.hpp"
