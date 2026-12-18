#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/LastUpdateDtTime.hpp"

namespace nseindia::nsefo::orderentry::nnfdirect::v9_50_basic {

namespace nnfdirect_orderentry = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;

#pragma pack(push, 1)

// Exchange Portfolio Request Message
struct exchange_portfolio_request_message {

    struct fields_type {
        nnfdirect_orderentry::last_update_dt_time last_update_dt_time;
    };

    nnfdirect_orderentry::message_header header = {transaction_code::enum_type::exchange_portfolio_request_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnfdirect_orderentry::message_header) + sizeof(fields_type))};

    fields_type fields;

    // parse method
    static exchange_portfolio_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<exchange_portfolio_request_message*>(buffer);
    }

    // parse method const
    static const exchange_portfolio_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const exchange_portfolio_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(exchange_portfolio_request_message::fields_type, last_update_dt_time) == 0, "unexpected offset of exchange_portfolio_request_message::fields_type::last_update_dt_time");
static_assert(sizeof(exchange_portfolio_request_message::fields_type) == 4, "unexpected sizeof exchange_portfolio_request_message::fields_type");
static_assert(sizeof(exchange_portfolio_request_message) == sizeof(nnfdirect_orderentry::message_header) + 4, "unexpected sizeof exchange_portfolio_request_message");

#pragma pack(pop)
}
