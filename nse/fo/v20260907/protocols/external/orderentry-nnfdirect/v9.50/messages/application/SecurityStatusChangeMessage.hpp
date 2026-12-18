#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/InnerHeader.hpp"
#include "../../types/NumberOfRecords.hpp"
#include "../../structs/TokenAndEligibility.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Security Status Change Message
struct security_status_change_message {

    struct fields_type {
        nnfdirect_orderentry::number_of_records number_of_records;
        nnfdirect_orderentry::token_and_eligibility token_and_eligibility[35];
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::update_local_database_data_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::inner_header))};
    nnfdirect_orderentry::inner_header inner_header;

    fields_type fields;

    // parse method
    static security_status_change_message* parse(std::byte* buffer) {
        return reinterpret_cast<security_status_change_message*>(buffer);
    }

    // parse method const
    static const security_status_change_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const security_status_change_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(security_status_change_message::fields_type, number_of_records) == 0, "unexpected offset of security_status_change_message::fields_type::number_of_records");
static_assert(offsetof(security_status_change_message::fields_type, token_and_eligibility) == 2, "unexpected offset of security_status_change_message::fields_type::token_and_eligibility");
static_assert(sizeof(security_status_change_message::fields_type) == 422, "unexpected sizeof security_status_change_message::fields_type");
static_assert(sizeof(security_status_change_message) == sizeof(nnfdirect_orderentry::message_header) + sizeof(nnfdirect_orderentry::inner_header) + 422, "unexpected sizeof security_status_change_message");

#pragma pack(pop)
}
