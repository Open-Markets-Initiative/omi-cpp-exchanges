#pragma once

#include <cstddef>
#include "../structs/PacketHeader.hpp"
#include "../structs/MessageHeader.hpp"
#include "../types/BrokerId.hpp"
#include "../types/Reserved25.hpp"
#include "../types/BranchId.hpp"
#include "../structs/BranchLimits.hpp"
#include "../types/Checksum.hpp"

namespace nse::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Branch Order Value Limit Update Response Message
struct branch_order_value_limit_update_response_message {

    struct fields_type {
        nnfdirect_orderentry::broker_id broker_id;
        nnfdirect_orderentry::reserved_25 reserved_25;
        nnfdirect_orderentry::branch_id branch_id;
        nnfdirect_orderentry::branch_limits branch_limits[2];
    };

    nnfdirect_orderentry::packet_header header = {std::uint16_t(sizeof(nnfdirect_orderentry::packet_header) + sizeof(fields_type) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header)), {}};
    nnfdirect_orderentry::checksum checksum;
    nnfdirect_orderentry::message_header message_header = {transaction_code::enum_type::branch_order_value_limit_update_response_message, {}, {}, {}, {}, {}, {}, {}, {}};

    fields_type fields;

    // parse method
    static branch_order_value_limit_update_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<branch_order_value_limit_update_response_message*>(buffer);
    }

    // parse method const
    static const branch_order_value_limit_update_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const branch_order_value_limit_update_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(branch_order_value_limit_update_response_message::fields_type, broker_id) == 0, "unexpected offset of branch_order_value_limit_update_response_message::fields_type::broker_id");
static_assert(offsetof(branch_order_value_limit_update_response_message::fields_type, reserved_25) == 5, "unexpected offset of branch_order_value_limit_update_response_message::fields_type::reserved_25");
static_assert(offsetof(branch_order_value_limit_update_response_message::fields_type, branch_id) == 30, "unexpected offset of branch_order_value_limit_update_response_message::fields_type::branch_id");
static_assert(offsetof(branch_order_value_limit_update_response_message::fields_type, branch_limits) == 32, "unexpected offset of branch_order_value_limit_update_response_message::fields_type::branch_limits");
static_assert(sizeof(branch_order_value_limit_update_response_message::fields_type) == 96, "unexpected sizeof branch_order_value_limit_update_response_message::fields_type");
static_assert(sizeof(branch_order_value_limit_update_response_message) == sizeof(nnfdirect_orderentry::packet_header) + sizeof(nnfdirect_orderentry::checksum) + sizeof(nnfdirect_orderentry::message_header) + 96, "unexpected sizeof branch_order_value_limit_update_response_message");

#pragma pack(pop)
}
