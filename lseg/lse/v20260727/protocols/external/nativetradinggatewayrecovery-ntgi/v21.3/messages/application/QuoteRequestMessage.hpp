#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/QuoteReqId.hpp"
#include "../../types/OrderBook.hpp"
#include "../../types/PrivateQuote.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/Side.hpp"
#include "../../types/OrderQuantity.hpp"
#include "../../types/ExpireTime.hpp"
#include "../../types/MarketMakers.hpp"
#include "../../types/ContraTrader.hpp"
#include "../../types/ContraFirm.hpp"
#include "../../types/RfqId.hpp"
#include "../../types/ClientId.hpp"
#include "../../types/InvestmentDecisionMaker.hpp"
#include "../../types/ExecutingTrader.hpp"
#include "../../types/MiFidFlags.hpp"
#include "../../types/PartyRoleQualifiers.hpp"
#include "../../types/QuoteRequestType.hpp"
#include "../../types/Price.hpp"
#include "../../types/RfqExecutionDelay.hpp"
#include "../../types/RfqMinQuotes.hpp"
#include "../../types/AccountType.hpp"
#include "../../types/OrderCapacity.hpp"
#include "../../types/RfqDiscloseSide.hpp"
#include "../../types/ExpireTimeMilliseconds.hpp"
#include "../../types/AutoRfqExecStrategy.hpp"
#include "../../types/NumOfCompetitors.hpp"
#include "../../types/MarketMakerRank.hpp"
#include "../../types/Reserved23.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Quote Request Message
struct quote_request_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::quote_req_id quote_req_id;
        ntgi_nativetradinggatewayrecovery::order_book order_book;
        ntgi_nativetradinggatewayrecovery::private_quote private_quote;
        ntgi_nativetradinggatewayrecovery::instrument_id instrument_id;
        ntgi_nativetradinggatewayrecovery::side side;
        ntgi_nativetradinggatewayrecovery::order_quantity order_quantity;
        ntgi_nativetradinggatewayrecovery::expire_time expire_time;
        ntgi_nativetradinggatewayrecovery::market_makers market_makers;
        ntgi_nativetradinggatewayrecovery::contra_trader contra_trader;
        ntgi_nativetradinggatewayrecovery::contra_firm contra_firm;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
        ntgi_nativetradinggatewayrecovery::client_id client_id;
        ntgi_nativetradinggatewayrecovery::investment_decision_maker investment_decision_maker;
        ntgi_nativetradinggatewayrecovery::executing_trader executing_trader;
        ntgi_nativetradinggatewayrecovery::mi_fid_flags mi_fid_flags;
        ntgi_nativetradinggatewayrecovery::party_role_qualifiers party_role_qualifiers;
        ntgi_nativetradinggatewayrecovery::quote_request_type quote_request_type;
        ntgi_nativetradinggatewayrecovery::price price;
        ntgi_nativetradinggatewayrecovery::rfq_execution_delay rfq_execution_delay;
        ntgi_nativetradinggatewayrecovery::rfq_min_quotes rfq_min_quotes;
        ntgi_nativetradinggatewayrecovery::account_type account_type;
        ntgi_nativetradinggatewayrecovery::order_capacity order_capacity;
        ntgi_nativetradinggatewayrecovery::rfq_disclose_side rfq_disclose_side;
        ntgi_nativetradinggatewayrecovery::expire_time_milliseconds expire_time_milliseconds;
        ntgi_nativetradinggatewayrecovery::auto_rfq_exec_strategy auto_rfq_exec_strategy;
        ntgi_nativetradinggatewayrecovery::num_of_competitors num_of_competitors;
        ntgi_nativetradinggatewayrecovery::market_maker_rank market_maker_rank;
        ntgi_nativetradinggatewayrecovery::reserved_23 reserved_23;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::quote_request_message};

    fields_type fields;

    // parse method
    static quote_request_message* parse(std::byte* buffer) {
        return reinterpret_cast<quote_request_message*>(buffer);
    }

    // parse method const
    static const quote_request_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const quote_request_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(quote_request_message::fields_type, partition_id) == 0, "unexpected offset of quote_request_message::fields_type::partition_id");
static_assert(offsetof(quote_request_message::fields_type, sequence_number) == 1, "unexpected offset of quote_request_message::fields_type::sequence_number");
static_assert(offsetof(quote_request_message::fields_type, quote_req_id) == 5, "unexpected offset of quote_request_message::fields_type::quote_req_id");
static_assert(offsetof(quote_request_message::fields_type, order_book) == 15, "unexpected offset of quote_request_message::fields_type::order_book");
static_assert(offsetof(quote_request_message::fields_type, private_quote) == 16, "unexpected offset of quote_request_message::fields_type::private_quote");
static_assert(offsetof(quote_request_message::fields_type, instrument_id) == 17, "unexpected offset of quote_request_message::fields_type::instrument_id");
static_assert(offsetof(quote_request_message::fields_type, side) == 21, "unexpected offset of quote_request_message::fields_type::side");
static_assert(offsetof(quote_request_message::fields_type, order_quantity) == 22, "unexpected offset of quote_request_message::fields_type::order_quantity");
static_assert(offsetof(quote_request_message::fields_type, expire_time) == 26, "unexpected offset of quote_request_message::fields_type::expire_time");
static_assert(offsetof(quote_request_message::fields_type, market_makers) == 30, "unexpected offset of quote_request_message::fields_type::market_makers");
static_assert(offsetof(quote_request_message::fields_type, contra_trader) == 90, "unexpected offset of quote_request_message::fields_type::contra_trader");
static_assert(offsetof(quote_request_message::fields_type, contra_firm) == 101, "unexpected offset of quote_request_message::fields_type::contra_firm");
static_assert(offsetof(quote_request_message::fields_type, rfq_id) == 112, "unexpected offset of quote_request_message::fields_type::rfq_id");
static_assert(offsetof(quote_request_message::fields_type, client_id) == 122, "unexpected offset of quote_request_message::fields_type::client_id");
static_assert(offsetof(quote_request_message::fields_type, investment_decision_maker) == 126, "unexpected offset of quote_request_message::fields_type::investment_decision_maker");
static_assert(offsetof(quote_request_message::fields_type, executing_trader) == 130, "unexpected offset of quote_request_message::fields_type::executing_trader");
static_assert(offsetof(quote_request_message::fields_type, mi_fid_flags) == 134, "unexpected offset of quote_request_message::fields_type::mi_fid_flags");
static_assert(offsetof(quote_request_message::fields_type, party_role_qualifiers) == 135, "unexpected offset of quote_request_message::fields_type::party_role_qualifiers");
static_assert(offsetof(quote_request_message::fields_type, quote_request_type) == 136, "unexpected offset of quote_request_message::fields_type::quote_request_type");
static_assert(offsetof(quote_request_message::fields_type, price) == 137, "unexpected offset of quote_request_message::fields_type::price");
static_assert(offsetof(quote_request_message::fields_type, rfq_execution_delay) == 145, "unexpected offset of quote_request_message::fields_type::rfq_execution_delay");
static_assert(offsetof(quote_request_message::fields_type, rfq_min_quotes) == 146, "unexpected offset of quote_request_message::fields_type::rfq_min_quotes");
static_assert(offsetof(quote_request_message::fields_type, account_type) == 147, "unexpected offset of quote_request_message::fields_type::account_type");
static_assert(offsetof(quote_request_message::fields_type, order_capacity) == 148, "unexpected offset of quote_request_message::fields_type::order_capacity");
static_assert(offsetof(quote_request_message::fields_type, rfq_disclose_side) == 149, "unexpected offset of quote_request_message::fields_type::rfq_disclose_side");
static_assert(offsetof(quote_request_message::fields_type, expire_time_milliseconds) == 150, "unexpected offset of quote_request_message::fields_type::expire_time_milliseconds");
static_assert(offsetof(quote_request_message::fields_type, auto_rfq_exec_strategy) == 154, "unexpected offset of quote_request_message::fields_type::auto_rfq_exec_strategy");
static_assert(offsetof(quote_request_message::fields_type, num_of_competitors) == 155, "unexpected offset of quote_request_message::fields_type::num_of_competitors");
static_assert(offsetof(quote_request_message::fields_type, market_maker_rank) == 156, "unexpected offset of quote_request_message::fields_type::market_maker_rank");
static_assert(offsetof(quote_request_message::fields_type, reserved_23) == 157, "unexpected offset of quote_request_message::fields_type::reserved_23");
static_assert(sizeof(quote_request_message::fields_type) == 180, "unexpected sizeof quote_request_message::fields_type");
static_assert(sizeof(quote_request_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 180, "unexpected sizeof quote_request_message");

#pragma pack(pop)
}
