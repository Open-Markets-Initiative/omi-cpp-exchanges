#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/InnerHeader.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/InstrumentName.hpp"
#include "../../types/InstrumentDescription.hpp"
#include "../../types/InstrumentUpdateTime.hpp"
#include "../../types/DeleteFlag.hpp"

namespace nseindia::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nseindia::nsefo::orderentry::nnf::v9_50;

#pragma pack(push, 1)

// Instrument Master Change Message
struct instrument_master_change_message {

    struct fields_type {
        nnf_orderentry::instrument_id instrument_id;
        nnf_orderentry::instrument_name instrument_name;
        nnf_orderentry::instrument_description instrument_description;
        nnf_orderentry::instrument_update_time instrument_update_time;
        nnf_orderentry::delete_flag delete_flag;
    };

    nnf_orderentry::message_header header = {transaction_code::enum_type::update_local_database_data_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnf_orderentry::message_header) + sizeof(fields_type) + sizeof(nnf_orderentry::inner_header))};
    nnf_orderentry::inner_header inner_header;

    fields_type fields;

    // parse method
    static instrument_master_change_message* parse(std::byte* buffer) {
        return reinterpret_cast<instrument_master_change_message*>(buffer);
    }

    // parse method const
    static const instrument_master_change_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const instrument_master_change_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(instrument_master_change_message::fields_type, instrument_id) == 0, "unexpected offset of instrument_master_change_message::fields_type::instrument_id");
static_assert(offsetof(instrument_master_change_message::fields_type, instrument_name) == 2, "unexpected offset of instrument_master_change_message::fields_type::instrument_name");
static_assert(offsetof(instrument_master_change_message::fields_type, instrument_description) == 8, "unexpected offset of instrument_master_change_message::fields_type::instrument_description");
static_assert(offsetof(instrument_master_change_message::fields_type, instrument_update_time) == 33, "unexpected offset of instrument_master_change_message::fields_type::instrument_update_time");
static_assert(offsetof(instrument_master_change_message::fields_type, delete_flag) == 37, "unexpected offset of instrument_master_change_message::fields_type::delete_flag");
static_assert(sizeof(instrument_master_change_message::fields_type) == 38, "unexpected sizeof instrument_master_change_message::fields_type");
static_assert(sizeof(instrument_master_change_message) == sizeof(nnf_orderentry::message_header) + sizeof(nnf_orderentry::inner_header) + 38, "unexpected sizeof instrument_master_change_message");

#pragma pack(pop)
}
