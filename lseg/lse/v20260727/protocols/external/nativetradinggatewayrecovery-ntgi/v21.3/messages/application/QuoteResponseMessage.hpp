#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/QuoteMsgId.hpp"
#include "../../types/RfqId.hpp"
#include "../../types/QuoteRespType.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderQuantity.hpp"
#include "../../types/LimitPrice.hpp"
#include "../../types/OrderBook.hpp"
#include "../../types/BidId.hpp"
#include "../../types/OfferId.hpp"
#include "../../types/Capacity.hpp"
#include "../../types/ClearingAccount.hpp"
#include "../../types/Reserved8.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Quote Response Message
struct quote_response_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::quote_msg_id quote_msg_id;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
        ntgi_nativetradinggatewayrecovery::quote_resp_type quote_resp_type;
        ntgi_nativetradinggatewayrecovery::instrument_id instrument_id;
        ntgi_nativetradinggatewayrecovery::side side;
        ntgi_nativetradinggatewayrecovery::order_quantity order_quantity;
        ntgi_nativetradinggatewayrecovery::limit_price limit_price;
        ntgi_nativetradinggatewayrecovery::order_book order_book;
        ntgi_nativetradinggatewayrecovery::bid_id bid_id;
        ntgi_nativetradinggatewayrecovery::offer_id offer_id;
        ntgi_nativetradinggatewayrecovery::capacity capacity;
        ntgi_nativetradinggatewayrecovery::clearing_account clearing_account;
        ntgi_nativetradinggatewayrecovery::reserved_8 reserved_8;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::quote_response_message};

    fields_type fields;

    // parse method
    static quote_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<quote_response_message*>(buffer);
    }

    // parse method const
    static const quote_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const quote_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(quote_response_message::fields_type, partition_id) == 0, "unexpected offset of quote_response_message::fields_type::partition_id");
static_assert(offsetof(quote_response_message::fields_type, sequence_number) == 1, "unexpected offset of quote_response_message::fields_type::sequence_number");
static_assert(offsetof(quote_response_message::fields_type, quote_msg_id) == 5, "unexpected offset of quote_response_message::fields_type::quote_msg_id");
static_assert(offsetof(quote_response_message::fields_type, rfq_id) == 25, "unexpected offset of quote_response_message::fields_type::rfq_id");
static_assert(offsetof(quote_response_message::fields_type, quote_resp_type) == 35, "unexpected offset of quote_response_message::fields_type::quote_resp_type");
static_assert(offsetof(quote_response_message::fields_type, instrument_id) == 36, "unexpected offset of quote_response_message::fields_type::instrument_id");
static_assert(offsetof(quote_response_message::fields_type, side) == 40, "unexpected offset of quote_response_message::fields_type::side");
static_assert(offsetof(quote_response_message::fields_type, order_quantity) == 41, "unexpected offset of quote_response_message::fields_type::order_quantity");
static_assert(offsetof(quote_response_message::fields_type, limit_price) == 45, "unexpected offset of quote_response_message::fields_type::limit_price");
static_assert(offsetof(quote_response_message::fields_type, order_book) == 53, "unexpected offset of quote_response_message::fields_type::order_book");
static_assert(offsetof(quote_response_message::fields_type, bid_id) == 54, "unexpected offset of quote_response_message::fields_type::bid_id");
static_assert(offsetof(quote_response_message::fields_type, offer_id) == 66, "unexpected offset of quote_response_message::fields_type::offer_id");
static_assert(offsetof(quote_response_message::fields_type, capacity) == 78, "unexpected offset of quote_response_message::fields_type::capacity");
static_assert(offsetof(quote_response_message::fields_type, clearing_account) == 79, "unexpected offset of quote_response_message::fields_type::clearing_account");
static_assert(offsetof(quote_response_message::fields_type, reserved_8) == 80, "unexpected offset of quote_response_message::fields_type::reserved_8");
static_assert(sizeof(quote_response_message::fields_type) == 88, "unexpected sizeof quote_response_message::fields_type");
static_assert(sizeof(quote_response_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 88, "unexpected sizeof quote_response_message");

#pragma pack(pop)
}
