#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/QuoteMsgId.hpp"
#include "../../types/RfqId.hpp"
#include "../../types/BidId.hpp"
#include "../../types/OfferId.hpp"
#include "../../types/QuoteAckStatus.hpp"
#include "../../types/RejectCode.hpp"
#include "../../types/OrderBook.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Quote Ack Message
struct quote_ack_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::quote_msg_id quote_msg_id;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
        ntgi_nativetradinggatewayrecovery::bid_id bid_id;
        ntgi_nativetradinggatewayrecovery::offer_id offer_id;
        ntgi_nativetradinggatewayrecovery::quote_ack_status quote_ack_status;
        ntgi_nativetradinggatewayrecovery::reject_code reject_code;
        ntgi_nativetradinggatewayrecovery::order_book order_book;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::quote_ack_message};

    fields_type fields;

    // parse method
    static quote_ack_message* parse(std::byte* buffer) {
        return reinterpret_cast<quote_ack_message*>(buffer);
    }

    // parse method const
    static const quote_ack_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const quote_ack_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(quote_ack_message::fields_type, partition_id) == 0, "unexpected offset of quote_ack_message::fields_type::partition_id");
static_assert(offsetof(quote_ack_message::fields_type, sequence_number) == 1, "unexpected offset of quote_ack_message::fields_type::sequence_number");
static_assert(offsetof(quote_ack_message::fields_type, quote_msg_id) == 5, "unexpected offset of quote_ack_message::fields_type::quote_msg_id");
static_assert(offsetof(quote_ack_message::fields_type, rfq_id) == 25, "unexpected offset of quote_ack_message::fields_type::rfq_id");
static_assert(offsetof(quote_ack_message::fields_type, bid_id) == 35, "unexpected offset of quote_ack_message::fields_type::bid_id");
static_assert(offsetof(quote_ack_message::fields_type, offer_id) == 47, "unexpected offset of quote_ack_message::fields_type::offer_id");
static_assert(offsetof(quote_ack_message::fields_type, quote_ack_status) == 59, "unexpected offset of quote_ack_message::fields_type::quote_ack_status");
static_assert(offsetof(quote_ack_message::fields_type, reject_code) == 60, "unexpected offset of quote_ack_message::fields_type::reject_code");
static_assert(offsetof(quote_ack_message::fields_type, order_book) == 64, "unexpected offset of quote_ack_message::fields_type::order_book");
static_assert(sizeof(quote_ack_message::fields_type) == 65, "unexpected sizeof quote_ack_message::fields_type");
static_assert(sizeof(quote_ack_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 65, "unexpected sizeof quote_ack_message");

#pragma pack(pop)
}
