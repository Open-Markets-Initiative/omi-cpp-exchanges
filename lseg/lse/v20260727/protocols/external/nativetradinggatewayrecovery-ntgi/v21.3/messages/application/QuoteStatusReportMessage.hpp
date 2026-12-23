#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/QuoteMsgId.hpp"
#include "../../types/QuoteReqId.hpp"
#include "../../types/QuoteStatus.hpp"
#include "../../types/RejectCode.hpp"
#include "../../types/OrderBook.hpp"
#include "../../types/MarketMakers.hpp"
#include "../../types/RfqId.hpp"
#include "../../types/ExpireTime.hpp"
#include "../../types/BidId.hpp"
#include "../../types/OfferId.hpp"
#include "../../types/ExpireTimeMilliseconds.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Quote Status Report Message
struct quote_status_report_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::quote_msg_id quote_msg_id;
        ntgi_nativetradinggatewayrecovery::quote_req_id quote_req_id;
        ntgi_nativetradinggatewayrecovery::quote_status quote_status;
        ntgi_nativetradinggatewayrecovery::reject_code reject_code;
        ntgi_nativetradinggatewayrecovery::order_book order_book;
        ntgi_nativetradinggatewayrecovery::market_makers market_makers;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
        ntgi_nativetradinggatewayrecovery::expire_time expire_time;
        ntgi_nativetradinggatewayrecovery::bid_id bid_id;
        ntgi_nativetradinggatewayrecovery::offer_id offer_id;
        ntgi_nativetradinggatewayrecovery::expire_time_milliseconds expire_time_milliseconds;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::quote_status_report_message};

    fields_type fields;

    // parse method
    static quote_status_report_message* parse(std::byte* buffer) {
        return reinterpret_cast<quote_status_report_message*>(buffer);
    }

    // parse method const
    static const quote_status_report_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const quote_status_report_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(quote_status_report_message::fields_type, partition_id) == 0, "unexpected offset of quote_status_report_message::fields_type::partition_id");
static_assert(offsetof(quote_status_report_message::fields_type, sequence_number) == 1, "unexpected offset of quote_status_report_message::fields_type::sequence_number");
static_assert(offsetof(quote_status_report_message::fields_type, quote_msg_id) == 5, "unexpected offset of quote_status_report_message::fields_type::quote_msg_id");
static_assert(offsetof(quote_status_report_message::fields_type, quote_req_id) == 25, "unexpected offset of quote_status_report_message::fields_type::quote_req_id");
static_assert(offsetof(quote_status_report_message::fields_type, quote_status) == 35, "unexpected offset of quote_status_report_message::fields_type::quote_status");
static_assert(offsetof(quote_status_report_message::fields_type, reject_code) == 36, "unexpected offset of quote_status_report_message::fields_type::reject_code");
static_assert(offsetof(quote_status_report_message::fields_type, order_book) == 40, "unexpected offset of quote_status_report_message::fields_type::order_book");
static_assert(offsetof(quote_status_report_message::fields_type, market_makers) == 41, "unexpected offset of quote_status_report_message::fields_type::market_makers");
static_assert(offsetof(quote_status_report_message::fields_type, rfq_id) == 101, "unexpected offset of quote_status_report_message::fields_type::rfq_id");
static_assert(offsetof(quote_status_report_message::fields_type, expire_time) == 111, "unexpected offset of quote_status_report_message::fields_type::expire_time");
static_assert(offsetof(quote_status_report_message::fields_type, bid_id) == 115, "unexpected offset of quote_status_report_message::fields_type::bid_id");
static_assert(offsetof(quote_status_report_message::fields_type, offer_id) == 127, "unexpected offset of quote_status_report_message::fields_type::offer_id");
static_assert(offsetof(quote_status_report_message::fields_type, expire_time_milliseconds) == 139, "unexpected offset of quote_status_report_message::fields_type::expire_time_milliseconds");
static_assert(sizeof(quote_status_report_message::fields_type) == 143, "unexpected sizeof quote_status_report_message::fields_type");
static_assert(sizeof(quote_status_report_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 143, "unexpected sizeof quote_status_report_message");

#pragma pack(pop)
}
