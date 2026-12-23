#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/MissedMessageReportResponseType.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Missed Message Report Message
struct missed_message_report_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::missed_message_report_response_type missed_message_report_response_type;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::missed_message_report_message};

    fields_type fields;

    // parse method
    static missed_message_report_message* parse(std::byte* buffer) {
        return reinterpret_cast<missed_message_report_message*>(buffer);
    }

    // parse method const
    static const missed_message_report_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const missed_message_report_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(missed_message_report_message::fields_type, missed_message_report_response_type) == 0, "unexpected offset of missed_message_report_message::fields_type::missed_message_report_response_type");
static_assert(sizeof(missed_message_report_message::fields_type) == 1, "unexpected sizeof missed_message_report_message::fields_type");
static_assert(sizeof(missed_message_report_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 1, "unexpected sizeof missed_message_report_message");

#pragma pack(pop)
}
