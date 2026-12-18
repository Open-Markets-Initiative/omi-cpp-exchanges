#pragma once

#include <cstddef>
#include "../types/Timestamp.hpp"
#include "../types/Sequence.hpp"
#include "../types/Symbol.hpp"
#include "../types/Locate.hpp"
#include "../types/Reference.hpp"
#include "../types/RoundLot.hpp"
#include "../types/RoundLotsOnly.hpp"
#include "../types/MarketCategory.hpp"
#include "../types/FinancialStatus.hpp"
#include "../types/IssueClassification.hpp"
#include "../types/IssueSubType.hpp"
#include "../types/Authenticity.hpp"
#include "../types/ShortSaleThreshold.hpp"
#include "../types/ShortSaleRestricted.hpp"
#include "../types/RegSho.hpp"
#include "../types/IpoFlag.hpp"
#include "../types/IpoPrice.hpp"
#include "../types/LuldTier.hpp"
#include "../types/LuldReference.hpp"
#include "../types/LuldUpper.hpp"
#include "../types/LuldLower.hpp"
#include "../types/EtpFlag.hpp"
#include "../types/EtpLeverage.hpp"
#include "../types/Inverse.hpp"
#include "../types/MarketMaker.hpp"
#include "../types/PrimaryMarketMaker.hpp"
#include "../types/MarketMakerMode.hpp"
#include "../types/MarketParticipantState.hpp"
#include "../types/MwcbLevel1.hpp"
#include "../types/MwcbLevel2.hpp"
#include "../types/MwcbLevel3.hpp"
#include "../types/AverageDailyVolume.hpp"
#include "../types/Listed.hpp"
#include "../types/Engine.hpp"

namespace nasdaq::nsmequities::completeinstrumentsstoreinboundsequencer::ipc::v2026 {

namespace ipc_completeinstrumentsstoreinboundsequencer = ::nasdaq::nsmequities::completeinstrumentsstoreinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct instrument_message {

    ipc_completeinstrumentsstoreinboundsequencer::timestamp timestamp;
    ipc_completeinstrumentsstoreinboundsequencer::sequence sequence;
    ipc_completeinstrumentsstoreinboundsequencer::symbol symbol;
    ipc_completeinstrumentsstoreinboundsequencer::locate locate;
    ipc_completeinstrumentsstoreinboundsequencer::reference reference;
    ipc_completeinstrumentsstoreinboundsequencer::round_lot round_lot;
    ipc_completeinstrumentsstoreinboundsequencer::round_lots_only round_lots_only;
    ipc_completeinstrumentsstoreinboundsequencer::market_category market_category;
    ipc_completeinstrumentsstoreinboundsequencer::financial_status financial_status;
    ipc_completeinstrumentsstoreinboundsequencer::issue_classification issue_classification;
    ipc_completeinstrumentsstoreinboundsequencer::issue_sub_type issue_sub_type;
    ipc_completeinstrumentsstoreinboundsequencer::authenticity authenticity;
    ipc_completeinstrumentsstoreinboundsequencer::short_sale_threshold short_sale_threshold;
    ipc_completeinstrumentsstoreinboundsequencer::short_sale_restricted short_sale_restricted;
    ipc_completeinstrumentsstoreinboundsequencer::reg_sho reg_sho;
    ipc_completeinstrumentsstoreinboundsequencer::ipo_flag ipo_flag;
    ipc_completeinstrumentsstoreinboundsequencer::ipo_price ipo_price;
    ipc_completeinstrumentsstoreinboundsequencer::luld_tier luld_tier;
    ipc_completeinstrumentsstoreinboundsequencer::luld_reference luld_reference;
    ipc_completeinstrumentsstoreinboundsequencer::luld_upper luld_upper;
    ipc_completeinstrumentsstoreinboundsequencer::luld_lower luld_lower;
    ipc_completeinstrumentsstoreinboundsequencer::etp_flag etp_flag;
    ipc_completeinstrumentsstoreinboundsequencer::etp_leverage etp_leverage;
    ipc_completeinstrumentsstoreinboundsequencer::inverse inverse;
    ipc_completeinstrumentsstoreinboundsequencer::market_maker market_maker;
    ipc_completeinstrumentsstoreinboundsequencer::primary_market_maker primary_market_maker;
    ipc_completeinstrumentsstoreinboundsequencer::market_maker_mode market_maker_mode;
    ipc_completeinstrumentsstoreinboundsequencer::market_participant_state market_participant_state;
    ipc_completeinstrumentsstoreinboundsequencer::mwcb_level_1 mwcb_level_1;
    ipc_completeinstrumentsstoreinboundsequencer::mwcb_level_2 mwcb_level_2;
    ipc_completeinstrumentsstoreinboundsequencer::mwcb_level_3 mwcb_level_3;
    ipc_completeinstrumentsstoreinboundsequencer::average_daily_volume average_daily_volume;
    ipc_completeinstrumentsstoreinboundsequencer::listed listed;
    ipc_completeinstrumentsstoreinboundsequencer::engine engine;

    // parse method
    static instrument_message* parse(std::byte* buffer) {
        return reinterpret_cast<instrument_message*>(buffer);
    }

    // parse method const
    static const instrument_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const instrument_message*>(buffer);
    }
};

// layout verification
static_assert(offsetof(instrument_message, timestamp) == 0, "unexpected offset of instrument_message::timestamp");
static_assert(offsetof(instrument_message, sequence) == 8, "unexpected offset of instrument_message::sequence");
static_assert(offsetof(instrument_message, symbol) == 16, "unexpected offset of instrument_message::symbol");
static_assert(offsetof(instrument_message, locate) == 24, "unexpected offset of instrument_message::locate");
static_assert(offsetof(instrument_message, reference) == 26, "unexpected offset of instrument_message::reference");
static_assert(offsetof(instrument_message, round_lot) == 30, "unexpected offset of instrument_message::round_lot");
static_assert(offsetof(instrument_message, round_lots_only) == 34, "unexpected offset of instrument_message::round_lots_only");
static_assert(offsetof(instrument_message, market_category) == 35, "unexpected offset of instrument_message::market_category");
static_assert(offsetof(instrument_message, financial_status) == 36, "unexpected offset of instrument_message::financial_status");
static_assert(offsetof(instrument_message, issue_classification) == 37, "unexpected offset of instrument_message::issue_classification");
static_assert(offsetof(instrument_message, issue_sub_type) == 38, "unexpected offset of instrument_message::issue_sub_type");
static_assert(offsetof(instrument_message, authenticity) == 40, "unexpected offset of instrument_message::authenticity");
static_assert(offsetof(instrument_message, short_sale_threshold) == 41, "unexpected offset of instrument_message::short_sale_threshold");
static_assert(offsetof(instrument_message, short_sale_restricted) == 42, "unexpected offset of instrument_message::short_sale_restricted");
static_assert(offsetof(instrument_message, reg_sho) == 43, "unexpected offset of instrument_message::reg_sho");
static_assert(offsetof(instrument_message, ipo_flag) == 44, "unexpected offset of instrument_message::ipo_flag");
static_assert(offsetof(instrument_message, ipo_price) == 45, "unexpected offset of instrument_message::ipo_price");
static_assert(offsetof(instrument_message, luld_tier) == 49, "unexpected offset of instrument_message::luld_tier");
static_assert(offsetof(instrument_message, luld_reference) == 50, "unexpected offset of instrument_message::luld_reference");
static_assert(offsetof(instrument_message, luld_upper) == 54, "unexpected offset of instrument_message::luld_upper");
static_assert(offsetof(instrument_message, luld_lower) == 58, "unexpected offset of instrument_message::luld_lower");
static_assert(offsetof(instrument_message, etp_flag) == 62, "unexpected offset of instrument_message::etp_flag");
static_assert(offsetof(instrument_message, etp_leverage) == 63, "unexpected offset of instrument_message::etp_leverage");
static_assert(offsetof(instrument_message, inverse) == 67, "unexpected offset of instrument_message::inverse");
static_assert(offsetof(instrument_message, market_maker) == 68, "unexpected offset of instrument_message::market_maker");
static_assert(offsetof(instrument_message, primary_market_maker) == 72, "unexpected offset of instrument_message::primary_market_maker");
static_assert(offsetof(instrument_message, market_maker_mode) == 73, "unexpected offset of instrument_message::market_maker_mode");
static_assert(offsetof(instrument_message, market_participant_state) == 74, "unexpected offset of instrument_message::market_participant_state");
static_assert(offsetof(instrument_message, mwcb_level_1) == 75, "unexpected offset of instrument_message::mwcb_level_1");
static_assert(offsetof(instrument_message, mwcb_level_2) == 83, "unexpected offset of instrument_message::mwcb_level_2");
static_assert(offsetof(instrument_message, mwcb_level_3) == 91, "unexpected offset of instrument_message::mwcb_level_3");
static_assert(offsetof(instrument_message, average_daily_volume) == 99, "unexpected offset of instrument_message::average_daily_volume");
static_assert(offsetof(instrument_message, listed) == 107, "unexpected offset of instrument_message::listed");
static_assert(offsetof(instrument_message, engine) == 111, "unexpected offset of instrument_message::engine");
static_assert(sizeof(instrument_message) == 112, "unexpected sizeof instrument_message");

#pragma pack(pop)
}
