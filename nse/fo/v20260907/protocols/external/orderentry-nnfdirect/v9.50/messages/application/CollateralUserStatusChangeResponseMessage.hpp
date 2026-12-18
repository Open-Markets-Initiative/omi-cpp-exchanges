#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/UserId.hpp"
#include "../../types/ColUserBit.hpp"
#include "../../types/Reserved1.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50 {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;

#pragma pack(push, 1)

// Collateral User Status Change Response Message
struct collateral_user_status_change_response_message {

    struct fields_type {
        nnfdirect_orderentry::user_id user_id;
        nnfdirect_orderentry::col_user_bit col_user_bit;
        nnfdirect_orderentry::reserved_1 reserved_1;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::collateral_user_status_change_response_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type))};

    fields_type fields;

    // parse method
    static collateral_user_status_change_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<collateral_user_status_change_response_message*>(buffer);
    }

    // parse method const
    static const collateral_user_status_change_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const collateral_user_status_change_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(collateral_user_status_change_response_message::fields_type, user_id) == 0, "unexpected offset of collateral_user_status_change_response_message::fields_type::user_id");
static_assert(offsetof(collateral_user_status_change_response_message::fields_type, col_user_bit) == 4, "unexpected offset of collateral_user_status_change_response_message::fields_type::col_user_bit");
static_assert(offsetof(collateral_user_status_change_response_message::fields_type, reserved_1) == 5, "unexpected offset of collateral_user_status_change_response_message::fields_type::reserved_1");
static_assert(sizeof(collateral_user_status_change_response_message::fields_type) == 6, "unexpected sizeof collateral_user_status_change_response_message::fields_type");
static_assert(sizeof(collateral_user_status_change_response_message) == sizeof(nnfdirect_orderentry::message_header) + 6, "unexpected sizeof collateral_user_status_change_response_message");

#pragma pack(pop)
}
