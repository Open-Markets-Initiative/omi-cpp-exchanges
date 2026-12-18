#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/InnerHeader.hpp"
#include "../../types/ParticipantId.hpp"
#include "../../types/ParticipantName.hpp"
#include "../../types/ParticipantStatus.hpp"
#include "../../types/ParticipantUpdateDateTime.hpp"
#include "../../types/DeleteFlag.hpp"

namespace nseindia::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nseindia::nsefo::orderentry::nnf::v9_50;

#pragma pack(push, 1)

// Participant Master Change Message
struct participant_master_change_message {

    struct fields_type {
        nnf_orderentry::participant_id participant_id;
        nnf_orderentry::participant_name participant_name;
        nnf_orderentry::participant_status participant_status;
        nnf_orderentry::participant_update_date_time participant_update_date_time;
        nnf_orderentry::delete_flag delete_flag;
    };

    nnf_orderentry::message_header header = {transaction_code::enum_type::update_local_database_data_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnf_orderentry::message_header) + sizeof(fields_type) + sizeof(nnf_orderentry::inner_header))};
    nnf_orderentry::inner_header inner_header;

    fields_type fields;

    // parse method
    static participant_master_change_message* parse(std::byte* buffer) {
        return reinterpret_cast<participant_master_change_message*>(buffer);
    }

    // parse method const
    static const participant_master_change_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const participant_master_change_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(participant_master_change_message::fields_type, participant_id) == 0, "unexpected offset of participant_master_change_message::fields_type::participant_id");
static_assert(offsetof(participant_master_change_message::fields_type, participant_name) == 12, "unexpected offset of participant_master_change_message::fields_type::participant_name");
static_assert(offsetof(participant_master_change_message::fields_type, participant_status) == 37, "unexpected offset of participant_master_change_message::fields_type::participant_status");
static_assert(offsetof(participant_master_change_message::fields_type, participant_update_date_time) == 38, "unexpected offset of participant_master_change_message::fields_type::participant_update_date_time");
static_assert(offsetof(participant_master_change_message::fields_type, delete_flag) == 42, "unexpected offset of participant_master_change_message::fields_type::delete_flag");
static_assert(sizeof(participant_master_change_message::fields_type) == 43, "unexpected sizeof participant_master_change_message::fields_type");
static_assert(sizeof(participant_master_change_message) == sizeof(nnf_orderentry::message_header) + sizeof(nnf_orderentry::inner_header) + 43, "unexpected sizeof participant_master_change_message");

#pragma pack(pop)
}
