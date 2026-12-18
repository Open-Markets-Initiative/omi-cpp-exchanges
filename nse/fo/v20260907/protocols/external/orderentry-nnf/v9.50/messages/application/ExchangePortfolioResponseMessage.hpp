#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/NoOfRecords.hpp"
#include "../../types/MoreRecords.hpp"
#include "../../types/Filler.hpp"
#include "../../structs/PortfolioData.hpp"

namespace nseindia::nsefo::orderentry::nnf::v9_50 {

namespace nnf_orderentry = ::nseindia::nsefo::orderentry::nnf::v9_50;

#pragma pack(push, 1)

// Exchange Portfolio Response Message
struct exchange_portfolio_response_message {

    struct fields_type {
        nnf_orderentry::no_of_records no_of_records;
        nnf_orderentry::more_records more_records;
        nnf_orderentry::filler filler;
        nnf_orderentry::portfolio_data portfolio_data[15];
    };

    nnf_orderentry::message_header header = {transaction_code::enum_type::exchange_portfolio_response_message, {}, {}, {}, {}, {}, {}, {}, std::uint16_t(sizeof(nnf_orderentry::message_header) + sizeof(fields_type))};

    fields_type fields;

    // parse method
    static exchange_portfolio_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<exchange_portfolio_response_message*>(buffer);
    }

    // parse method const
    static const exchange_portfolio_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const exchange_portfolio_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(exchange_portfolio_response_message::fields_type, no_of_records) == 0, "unexpected offset of exchange_portfolio_response_message::fields_type::no_of_records");
static_assert(offsetof(exchange_portfolio_response_message::fields_type, more_records) == 2, "unexpected offset of exchange_portfolio_response_message::fields_type::more_records");
static_assert(offsetof(exchange_portfolio_response_message::fields_type, filler) == 3, "unexpected offset of exchange_portfolio_response_message::fields_type::filler");
static_assert(offsetof(exchange_portfolio_response_message::fields_type, portfolio_data) == 4, "unexpected offset of exchange_portfolio_response_message::fields_type::portfolio_data");
static_assert(sizeof(exchange_portfolio_response_message::fields_type) == 289, "unexpected sizeof exchange_portfolio_response_message::fields_type");
static_assert(sizeof(exchange_portfolio_response_message) == sizeof(nnf_orderentry::message_header) + 289, "unexpected sizeof exchange_portfolio_response_message");

#pragma pack(pop)
}
