#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../structs/InnerHeader.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/InstrumentName.hpp"
#include "../../types/InstrumentDescription.hpp"
#include "../../types/InstrumentUpdateTime.hpp"
#include "../../types/DeleteFlag.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Instrument Master Change Message
struct instrument_master_change_message {

    struct fields_type {
        nnfdirect_orderentry::instrument_id instrument_id;
        nnfdirect_orderentry::instrument_name instrument_name;
        nnfdirect_orderentry::instrument_description instrument_description;
        nnfdirect_orderentry::instrument_update_time instrument_update_time;
        nnfdirect_orderentry::delete_flag delete_flag;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::update_local_database_data_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::inner_header))};
    nnfdirect_orderentry::inner_header inner_header;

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
static_assert(sizeof(instrument_master_change_message) == sizeof(nnfdirect_orderentry::message_header) + sizeof(nnfdirect_orderentry::inner_header) + 38, "unexpected sizeof instrument_master_change_message");

#pragma pack(pop)
}
