#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/DownloadHeader.hpp"
#include "../../types/BranchNumber.hpp"
#include "../../types/BrokerNumber.hpp"
#include "../../types/ActionCode.hpp"
#include "../../types/StBcastDestination.hpp"
#include "../../types/Reserved26.hpp"
#include "../../types/BroadCastMessageLength.hpp"
#include "../../types/BroadCastMessage.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Broadcast Journal Vct Message
struct broadcast_journal_vct_message {

    struct fields_type {
        nnfdirect_orderentry::branch_number branch_number;
        nnfdirect_orderentry::broker_number broker_number;
        nnfdirect_orderentry::action_code action_code;
        nnfdirect_orderentry::st_bcast_destination st_bcast_destination;
        nnfdirect_orderentry::reserved_26 reserved_26;
        nnfdirect_orderentry::broad_cast_message_length broad_cast_message_length;
        nnfdirect_orderentry::broad_cast_message broad_cast_message;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::message_record_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::download_header))};
    nnfdirect_orderentry::download_header download_header;

    fields_type fields;

    // parse method
    static broadcast_journal_vct_message* parse(std::byte* buffer) {
        return reinterpret_cast<broadcast_journal_vct_message*>(buffer);
    }

    // parse method const
    static const broadcast_journal_vct_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const broadcast_journal_vct_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(broadcast_journal_vct_message::fields_type, branch_number) == 0, "unexpected offset of broadcast_journal_vct_message::fields_type::branch_number");
static_assert(offsetof(broadcast_journal_vct_message::fields_type, broker_number) == 2, "unexpected offset of broadcast_journal_vct_message::fields_type::broker_number");
static_assert(offsetof(broadcast_journal_vct_message::fields_type, action_code) == 7, "unexpected offset of broadcast_journal_vct_message::fields_type::action_code");
static_assert(offsetof(broadcast_journal_vct_message::fields_type, st_bcast_destination) == 10, "unexpected offset of broadcast_journal_vct_message::fields_type::st_bcast_destination");
static_assert(offsetof(broadcast_journal_vct_message::fields_type, reserved_26) == 12, "unexpected offset of broadcast_journal_vct_message::fields_type::reserved_26");
static_assert(offsetof(broadcast_journal_vct_message::fields_type, broad_cast_message_length) == 38, "unexpected offset of broadcast_journal_vct_message::fields_type::broad_cast_message_length");
static_assert(offsetof(broadcast_journal_vct_message::fields_type, broad_cast_message) == 40, "unexpected offset of broadcast_journal_vct_message::fields_type::broad_cast_message");
static_assert(sizeof(broadcast_journal_vct_message::fields_type) == 279, "unexpected sizeof broadcast_journal_vct_message::fields_type");
static_assert(sizeof(broadcast_journal_vct_message) == sizeof(nnfdirect_orderentry::message_header) + sizeof(nnfdirect_orderentry::download_header) + 279, "unexpected sizeof broadcast_journal_vct_message");

#pragma pack(pop)
}
