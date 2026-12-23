#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/QuoteReqId.hpp"
#include "../../types/RejectCode.hpp"
#include "../../types/OrderBook.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderQuantity.hpp"
#include "../../types/MarketMakers.hpp"
#include "../../types/ContraTrader.hpp"
#include "../../types/RfqId.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Quote Request Reject Message
struct quote_request_reject_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::quote_req_id quote_req_id;
        ntgi_nativetradinggatewayrecovery::reject_code reject_code;
        ntgi_nativetradinggatewayrecovery::order_book order_book;
        ntgi_nativetradinggatewayrecovery::instrument_id instrument_id;
        ntgi_nativetradinggatewayrecovery::side side;
        ntgi_nativetradinggatewayrecovery::order_quantity order_quantity;
        ntgi_nativetradinggatewayrecovery::market_makers market_makers;
        ntgi_nativetradinggatewayrecovery::contra_trader contra_trader;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::quote_request_reject_message};

    fields_type fields;

    // parse method
    static quote_request_reject_message* parse(std::byte* buffer) {
        return reinterpret_cast<quote_request_reject_message*>(buffer);
    }

    // parse method const
    static const quote_request_reject_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const quote_request_reject_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(quote_request_reject_message::fields_type, partition_id) == 0, "unexpected offset of quote_request_reject_message::fields_type::partition_id");
static_assert(offsetof(quote_request_reject_message::fields_type, sequence_number) == 1, "unexpected offset of quote_request_reject_message::fields_type::sequence_number");
static_assert(offsetof(quote_request_reject_message::fields_type, quote_req_id) == 5, "unexpected offset of quote_request_reject_message::fields_type::quote_req_id");
static_assert(offsetof(quote_request_reject_message::fields_type, reject_code) == 15, "unexpected offset of quote_request_reject_message::fields_type::reject_code");
static_assert(offsetof(quote_request_reject_message::fields_type, order_book) == 19, "unexpected offset of quote_request_reject_message::fields_type::order_book");
static_assert(offsetof(quote_request_reject_message::fields_type, instrument_id) == 20, "unexpected offset of quote_request_reject_message::fields_type::instrument_id");
static_assert(offsetof(quote_request_reject_message::fields_type, side) == 24, "unexpected offset of quote_request_reject_message::fields_type::side");
static_assert(offsetof(quote_request_reject_message::fields_type, order_quantity) == 25, "unexpected offset of quote_request_reject_message::fields_type::order_quantity");
static_assert(offsetof(quote_request_reject_message::fields_type, market_makers) == 29, "unexpected offset of quote_request_reject_message::fields_type::market_makers");
static_assert(offsetof(quote_request_reject_message::fields_type, contra_trader) == 89, "unexpected offset of quote_request_reject_message::fields_type::contra_trader");
static_assert(offsetof(quote_request_reject_message::fields_type, rfq_id) == 100, "unexpected offset of quote_request_reject_message::fields_type::rfq_id");
static_assert(sizeof(quote_request_reject_message::fields_type) == 110, "unexpected sizeof quote_request_reject_message::fields_type");
static_assert(sizeof(quote_request_reject_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 110, "unexpected sizeof quote_request_reject_message");

#pragma pack(pop)
}
