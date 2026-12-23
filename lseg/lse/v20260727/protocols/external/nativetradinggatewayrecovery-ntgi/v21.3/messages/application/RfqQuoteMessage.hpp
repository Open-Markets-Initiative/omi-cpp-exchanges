#pragma once

#include <cstddef>
#include "../../structs/MessageHeader.hpp"
#include "../../types/PartitionId.hpp"
#include "../../types/SequenceNumber.hpp"
#include "../../types/QuoteMsgId.hpp"
#include "../../types/RfqId.hpp"
#include "../../types/InstrumentId.hpp"
#include "../../types/BidPrice.hpp"
#include "../../types/BidQuantity.hpp"
#include "../../types/OfferPrice.hpp"
#include "../../types/OfferQuantity.hpp"
#include "../../types/AutoCancel.hpp"
#include "../../types/MarketMaker.hpp"
#include "../../types/MarketMakerFirm.hpp"
#include "../../types/BidId.hpp"
#include "../../types/OfferId.hpp"
#include "../../types/Capacity.hpp"
#include "../../types/ClearingAccount.hpp"
#include "../../types/ClientId.hpp"
#include "../../types/InvestmentDecisionMaker.hpp"
#include "../../types/ExecutingTrader.hpp"
#include "../../types/MiFidFlags.hpp"
#include "../../types/PartyRoleQualifiers.hpp"
#include "../../types/Reserved16.hpp"

namespace lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3 {

namespace ntgi_nativetradinggatewayrecovery = ::lseg::millennium::nativetradinggatewayrecovery::ntgi::v21_3;

#pragma pack(push, 1)

// Rfq Quote Message
struct rfq_quote_message {

    struct fields_type {
        ntgi_nativetradinggatewayrecovery::partition_id partition_id;
        ntgi_nativetradinggatewayrecovery::sequence_number sequence_number;
        ntgi_nativetradinggatewayrecovery::quote_msg_id quote_msg_id;
        ntgi_nativetradinggatewayrecovery::rfq_id rfq_id;
        ntgi_nativetradinggatewayrecovery::instrument_id instrument_id;
        ntgi_nativetradinggatewayrecovery::bid_price bid_price;
        ntgi_nativetradinggatewayrecovery::bid_quantity bid_quantity;
        ntgi_nativetradinggatewayrecovery::offer_price offer_price;
        ntgi_nativetradinggatewayrecovery::offer_quantity offer_quantity;
        ntgi_nativetradinggatewayrecovery::auto_cancel auto_cancel;
        ntgi_nativetradinggatewayrecovery::market_maker market_maker;
        ntgi_nativetradinggatewayrecovery::market_maker_firm market_maker_firm;
        ntgi_nativetradinggatewayrecovery::bid_id bid_id;
        ntgi_nativetradinggatewayrecovery::offer_id offer_id;
        ntgi_nativetradinggatewayrecovery::capacity capacity;
        ntgi_nativetradinggatewayrecovery::clearing_account clearing_account;
        ntgi_nativetradinggatewayrecovery::client_id client_id;
        ntgi_nativetradinggatewayrecovery::investment_decision_maker investment_decision_maker;
        ntgi_nativetradinggatewayrecovery::executing_trader executing_trader;
        ntgi_nativetradinggatewayrecovery::mi_fid_flags mi_fid_flags;
        ntgi_nativetradinggatewayrecovery::party_role_qualifiers party_role_qualifiers;
        ntgi_nativetradinggatewayrecovery::reserved_16 reserved_16;
    };

    ntgi_nativetradinggatewayrecovery::message_header header = {start_of_message(2), std::uint16_t(sizeof(ntgi_nativetradinggatewayrecovery::message_header) + sizeof(fields_type) - 3), message_type::enum_type::rfq_quote_message};

    fields_type fields;

    // parse method
    static rfq_quote_message* parse(std::byte* buffer) {
        return reinterpret_cast<rfq_quote_message*>(buffer);
    }

    // parse method const
    static const rfq_quote_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const rfq_quote_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(rfq_quote_message::fields_type, partition_id) == 0, "unexpected offset of rfq_quote_message::fields_type::partition_id");
static_assert(offsetof(rfq_quote_message::fields_type, sequence_number) == 1, "unexpected offset of rfq_quote_message::fields_type::sequence_number");
static_assert(offsetof(rfq_quote_message::fields_type, quote_msg_id) == 5, "unexpected offset of rfq_quote_message::fields_type::quote_msg_id");
static_assert(offsetof(rfq_quote_message::fields_type, rfq_id) == 25, "unexpected offset of rfq_quote_message::fields_type::rfq_id");
static_assert(offsetof(rfq_quote_message::fields_type, instrument_id) == 35, "unexpected offset of rfq_quote_message::fields_type::instrument_id");
static_assert(offsetof(rfq_quote_message::fields_type, bid_price) == 39, "unexpected offset of rfq_quote_message::fields_type::bid_price");
static_assert(offsetof(rfq_quote_message::fields_type, bid_quantity) == 47, "unexpected offset of rfq_quote_message::fields_type::bid_quantity");
static_assert(offsetof(rfq_quote_message::fields_type, offer_price) == 51, "unexpected offset of rfq_quote_message::fields_type::offer_price");
static_assert(offsetof(rfq_quote_message::fields_type, offer_quantity) == 59, "unexpected offset of rfq_quote_message::fields_type::offer_quantity");
static_assert(offsetof(rfq_quote_message::fields_type, auto_cancel) == 63, "unexpected offset of rfq_quote_message::fields_type::auto_cancel");
static_assert(offsetof(rfq_quote_message::fields_type, market_maker) == 64, "unexpected offset of rfq_quote_message::fields_type::market_maker");
static_assert(offsetof(rfq_quote_message::fields_type, market_maker_firm) == 75, "unexpected offset of rfq_quote_message::fields_type::market_maker_firm");
static_assert(offsetof(rfq_quote_message::fields_type, bid_id) == 86, "unexpected offset of rfq_quote_message::fields_type::bid_id");
static_assert(offsetof(rfq_quote_message::fields_type, offer_id) == 98, "unexpected offset of rfq_quote_message::fields_type::offer_id");
static_assert(offsetof(rfq_quote_message::fields_type, capacity) == 110, "unexpected offset of rfq_quote_message::fields_type::capacity");
static_assert(offsetof(rfq_quote_message::fields_type, clearing_account) == 111, "unexpected offset of rfq_quote_message::fields_type::clearing_account");
static_assert(offsetof(rfq_quote_message::fields_type, client_id) == 112, "unexpected offset of rfq_quote_message::fields_type::client_id");
static_assert(offsetof(rfq_quote_message::fields_type, investment_decision_maker) == 116, "unexpected offset of rfq_quote_message::fields_type::investment_decision_maker");
static_assert(offsetof(rfq_quote_message::fields_type, executing_trader) == 120, "unexpected offset of rfq_quote_message::fields_type::executing_trader");
static_assert(offsetof(rfq_quote_message::fields_type, mi_fid_flags) == 124, "unexpected offset of rfq_quote_message::fields_type::mi_fid_flags");
static_assert(offsetof(rfq_quote_message::fields_type, party_role_qualifiers) == 125, "unexpected offset of rfq_quote_message::fields_type::party_role_qualifiers");
static_assert(offsetof(rfq_quote_message::fields_type, reserved_16) == 126, "unexpected offset of rfq_quote_message::fields_type::reserved_16");
static_assert(sizeof(rfq_quote_message::fields_type) == 142, "unexpected sizeof rfq_quote_message::fields_type");
static_assert(sizeof(rfq_quote_message) == sizeof(ntgi_nativetradinggatewayrecovery::message_header) + 142, "unexpected sizeof rfq_quote_message");

#pragma pack(pop)
}
