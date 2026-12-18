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

namespace nasdaq::nsmequities::openinstrumentsstoreinboundsequencer::ipc::v2026 {

namespace ipc_openinstrumentsstoreinboundsequencer = ::nasdaq::nsmequities::openinstrumentsstoreinboundsequencer::ipc::v2026;

#pragma pack(push, 1)

struct instrument_message {

    ipc_openinstrumentsstoreinboundsequencer::timestamp timestamp;
    ipc_openinstrumentsstoreinboundsequencer::sequence sequence;
    ipc_openinstrumentsstoreinboundsequencer::symbol symbol;
    ipc_openinstrumentsstoreinboundsequencer::locate locate;
    ipc_openinstrumentsstoreinboundsequencer::reference reference;
    ipc_openinstrumentsstoreinboundsequencer::round_lot round_lot;
    ipc_openinstrumentsstoreinboundsequencer::round_lots_only round_lots_only;
    ipc_openinstrumentsstoreinboundsequencer::market_category market_category;
    ipc_openinstrumentsstoreinboundsequencer::financial_status financial_status;
    ipc_openinstrumentsstoreinboundsequencer::issue_classification issue_classification;
    ipc_openinstrumentsstoreinboundsequencer::issue_sub_type issue_sub_type;
    ipc_openinstrumentsstoreinboundsequencer::authenticity authenticity;
    ipc_openinstrumentsstoreinboundsequencer::short_sale_threshold short_sale_threshold;
    ipc_openinstrumentsstoreinboundsequencer::short_sale_restricted short_sale_restricted;
    ipc_openinstrumentsstoreinboundsequencer::reg_sho reg_sho;
    ipc_openinstrumentsstoreinboundsequencer::ipo_flag ipo_flag;
    ipc_openinstrumentsstoreinboundsequencer::ipo_price ipo_price;
    ipc_openinstrumentsstoreinboundsequencer::luld_tier luld_tier;
    ipc_openinstrumentsstoreinboundsequencer::luld_reference luld_reference;
    ipc_openinstrumentsstoreinboundsequencer::luld_upper luld_upper;
    ipc_openinstrumentsstoreinboundsequencer::luld_lower luld_lower;
    ipc_openinstrumentsstoreinboundsequencer::etp_flag etp_flag;
    ipc_openinstrumentsstoreinboundsequencer::etp_leverage etp_leverage;
    ipc_openinstrumentsstoreinboundsequencer::inverse inverse;
    ipc_openinstrumentsstoreinboundsequencer::market_maker market_maker;
    ipc_openinstrumentsstoreinboundsequencer::primary_market_maker primary_market_maker;
    ipc_openinstrumentsstoreinboundsequencer::market_maker_mode market_maker_mode;
    ipc_openinstrumentsstoreinboundsequencer::market_participant_state market_participant_state;
    ipc_openinstrumentsstoreinboundsequencer::mwcb_level_1 mwcb_level_1;
    ipc_openinstrumentsstoreinboundsequencer::mwcb_level_2 mwcb_level_2;
    ipc_openinstrumentsstoreinboundsequencer::mwcb_level_3 mwcb_level_3;
    ipc_openinstrumentsstoreinboundsequencer::average_daily_volume average_daily_volume;
    ipc_openinstrumentsstoreinboundsequencer::listed listed;
    ipc_openinstrumentsstoreinboundsequencer::engine engine;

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
