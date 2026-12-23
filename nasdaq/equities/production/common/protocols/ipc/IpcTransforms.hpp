#pragma once

#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderNoMpidAttributionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderWithMpidAttributionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderDeleteMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderExecutedMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderExecutedWithPriceMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderCancelMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/NonCrossTradeMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderReplaceMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/SystemEventMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/IpoQuotingPeriodUpdate.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/StockTradingActionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OperationalHaltMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/LuldAuctionCollarMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/BrokenTradeMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/MwcbStatusLevelMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/MwcbDeclineLevelMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/StockDirectoryMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/RegShoShortSalePriceTestRestrictedIndicatorMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/MarketParticipantPositionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/CrossTradeMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/NetOrderImbalanceIndicatorMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "protocols/ipc/structs/OrderReducedMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/TradeBrokenMessage.hpp"
#include "protocols/ipc/structs/PriceTestMessage.hpp"
#include "protocols/ipc/structs/CrossCompletedMessage.hpp"
#include "protocols/ipc/structs/ImbalanceIndicatedMessage.hpp"
#include <type_traits>
#include <utility>
#include <chrono>
#include <cstdint>
#include "protocols/ipc/structs/InstrumentMessage.hpp"
#include <map>
#include <string>
#include <vector>
#include "IpcBus.hpp"
#include <algorithm>
#include <string_view>
#include <cstdint>
#include <cstdint>
#include <span>

namespace sim {

namespace ipc_ns = nasdaq::nsmequities::completematchingengine::ipc::v2026;

// What the venue's instrument store said of each instrument, as the engine said it on: each fact a
// transform reads, by the instrument the Ipc names it by. Filled as each Instrument Message arrives,
// before anything about its instrument; one it has not been told of reads as nothing.
class Listed {
public:
    // What an Instrument Message says of its instrument, kept for the transforms.
    void on_instrument(const ipc_ns::instrument_message& m) {
        const std::string instrument(m.symbol.get_trimmed().value());
        if (!facts_.contains(instrument)) { order_.insert(std::find_if(order_.begin(), order_.end(), [&](const auto& told) { return sim::venue_at(told) > sim::venue_at(instrument); }), instrument); }
        auto& fact = facts_[instrument];
        fact.locate = static_cast<std::int64_t>(m.locate.get().value());
        fact.ipoprice = static_cast<std::int64_t>(m.ipo_price.get().value());
        fact.luldreference = static_cast<std::int64_t>(m.luld_reference.get().value());
        fact.luldupper = static_cast<std::int64_t>(m.luld_upper.get().value());
        fact.luldlower = static_cast<std::int64_t>(m.luld_lower.get().value());
        fact.mwcblevel1 = static_cast<std::int64_t>(m.mwcb_level_1.get().value());
        fact.mwcblevel2 = static_cast<std::int64_t>(m.mwcb_level_2.get().value());
        fact.mwcblevel3 = static_cast<std::int64_t>(m.mwcb_level_3.get().value());
        fact.marketcategory = std::string(1, static_cast<char>(m.market_category.get().value()));
        fact.financialstatus = std::string(1, static_cast<char>(m.financial_status.get().value()));
        fact.rulesroundlot = static_cast<std::int64_t>(m.round_lot.get().value());
        fact.roundlotsonly = std::string(1, static_cast<char>(m.round_lots_only.get().value()));
        fact.issueclassification = std::string(1, static_cast<char>(m.issue_classification.get().value()));
        fact.issuesubtype = std::string(m.issue_sub_type.get_trimmed().value());
        fact.authenticity = std::string(1, static_cast<char>(m.authenticity.get().value()));
        fact.shortsalethreshold = std::string(1, static_cast<char>(m.short_sale_threshold.get().value()));
        fact.ipoflag = std::string(1, static_cast<char>(m.ipo_flag.get().value()));
        fact.luldtier = std::string(1, static_cast<char>(m.luld_tier.get().value()));
        fact.etpflag = std::string(1, static_cast<char>(m.etp_flag.get().value()));
        fact.etpleverage = static_cast<std::int64_t>(m.etp_leverage.get().value());
        fact.inverse = std::string(1, static_cast<char>(m.inverse.get().value()));
        fact.regsho = std::string(1, static_cast<char>(m.reg_sho.get().value()));
        fact.memberrole = std::string(m.market_maker.get_trimmed().value());
        fact.memberprimary = std::string(1, static_cast<char>(m.primary_market_maker.get().value()));
        fact.membermode = std::string(1, static_cast<char>(m.market_maker_mode.get().value()));
        fact.memberstate = std::string(1, static_cast<char>(m.market_participant_state.get().value()));
    }

    // The number a feed identifies the instrument by, as the store said it.
    std::int64_t locate_of(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->locate} : std::int64_t{};
    }

    // The instrument's IpoPrice, as the store said it.
    std::int64_t listing_ipoprice_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->ipoprice} : std::int64_t{};
    }

    // The instrument's LuldReference, as the store said it.
    std::int64_t listing_luldreference_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->luldreference} : std::int64_t{};
    }

    // The instrument's LuldUpper, as the store said it.
    std::int64_t listing_luldupper_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->luldupper} : std::int64_t{};
    }

    // The instrument's LuldLower, as the store said it.
    std::int64_t listing_luldlower_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->luldlower} : std::int64_t{};
    }

    // The instrument's MwcbLevel1, as the store said it.
    std::int64_t listing_mwcblevel1_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->mwcblevel1} : std::int64_t{};
    }

    // The instrument's MwcbLevel2, as the store said it.
    std::int64_t listing_mwcblevel2_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->mwcblevel2} : std::int64_t{};
    }

    // The instrument's MwcbLevel3, as the store said it.
    std::int64_t listing_mwcblevel3_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->mwcblevel3} : std::int64_t{};
    }

    // The instrument's MarketCategory, as the store said it.
    std::string_view listing_marketcategory(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->marketcategory} : std::string_view{};
    }

    // The instrument's FinancialStatus, as the store said it.
    std::string_view listing_financialstatus(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->financialstatus} : std::string_view{};
    }

    // The instrument's Rules/RoundLot, as the store said it.
    std::int64_t listing_rulesroundlot_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->rulesroundlot} : std::int64_t{};
    }

    // The instrument's RoundLotsOnly, as the store said it.
    std::string_view listing_roundlotsonly(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->roundlotsonly} : std::string_view{};
    }

    // The instrument's IssueClassification, as the store said it.
    std::string_view listing_issueclassification(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->issueclassification} : std::string_view{};
    }

    // The instrument's IssueSubType, as the store said it.
    std::string_view listing_issuesubtype(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->issuesubtype} : std::string_view{};
    }

    // The instrument's Authenticity, as the store said it.
    std::string_view listing_authenticity(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->authenticity} : std::string_view{};
    }

    // The instrument's ShortSaleThreshold, as the store said it.
    std::string_view listing_shortsalethreshold(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->shortsalethreshold} : std::string_view{};
    }

    // The instrument's IpoFlag, as the store said it.
    std::string_view listing_ipoflag(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->ipoflag} : std::string_view{};
    }

    // The instrument's LuldTier, as the store said it.
    std::string_view listing_luldtier(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->luldtier} : std::string_view{};
    }

    // The instrument's EtpFlag, as the store said it.
    std::string_view listing_etpflag(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->etpflag} : std::string_view{};
    }

    // The instrument's EtpLeverage, as the store said it.
    std::int64_t listing_etpleverage_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->etpleverage} : std::int64_t{};
    }

    // The instrument's Inverse, as the store said it.
    std::string_view listing_inverse(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->inverse} : std::string_view{};
    }

    // The instrument's RegSho, as the store said it.
    std::string_view listing_regsho(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->regsho} : std::string_view{};
    }

    // The instrument's Member/Role, as the store said it.
    std::string_view listing_memberrole(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->memberrole} : std::string_view{};
    }

    // The instrument's Member/Primary, as the store said it.
    std::string_view listing_memberprimary(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->memberprimary} : std::string_view{};
    }

    // The instrument's Member/Mode, as the store said it.
    std::string_view listing_membermode(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->membermode} : std::string_view{};
    }

    // The instrument's Member/State, as the store said it.
    std::string_view listing_memberstate(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->memberstate} : std::string_view{};
    }

    // Every instrument it has been told of, in the venue's order, whichever engine told it first: what the start of the day lists.
    const std::vector<std::string>& instruments() const { return order_; }

private:
    struct Facts {
        std::int64_t locate = 0;
        std::int64_t ipoprice = 0;
        std::int64_t luldreference = 0;
        std::int64_t luldupper = 0;
        std::int64_t luldlower = 0;
        std::int64_t mwcblevel1 = 0;
        std::int64_t mwcblevel2 = 0;
        std::int64_t mwcblevel3 = 0;
        std::string  marketcategory;
        std::string  financialstatus;
        std::int64_t rulesroundlot = 0;
        std::string  roundlotsonly;
        std::string  issueclassification;
        std::string  issuesubtype;
        std::string  authenticity;
        std::string  shortsalethreshold;
        std::string  ipoflag;
        std::string  luldtier;
        std::string  etpflag;
        std::int64_t etpleverage = 0;
        std::string  inverse;
        std::string  regsho;
        std::string  memberrole;
        std::string  memberprimary;
        std::string  membermode;
        std::string  memberstate;
    };

    const Facts* find(std::string_view instrument) const {
        const auto at = facts_.find(instrument);
        return at != facts_.end() ? &at->second : nullptr;
    }

    std::map<std::string, Facts, std::less<>> facts_;
    std::vector<std::string> order_;   // every instrument told of, in the venue's order
};

// One tick of a tick table: the table, its size, and the price (or quantity) it starts at.
struct Tick { std::int64_t table; std::int64_t size; std::int64_t start; };


// The instruments the venue lists, in the order it declares them.
inline constexpr std::string_view listed_instruments[] = { "ZVZZT", "ZWZZT", "ZXZZT" };

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// Nanoseconds since the Unix epoch as nanoseconds since midnight in a time zone.
inline std::uint64_t nanoseconds_since_midnight(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    const auto local = zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ unix_nanoseconds } });
    return static_cast<std::uint64_t>((local - std::chrono::floor<std::chrono::days>(local)).count());
}

// The America/New_York time zone a timestamp is counted in.
inline const std::chrono::time_zone* new_york() {
    static const auto* zone = std::chrono::locate_zone("America/New_York");
    return zone;
}

// order_rested_message -> totalview:add_order_no_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_add_order)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_add_order(const ipc_ns::order_rested_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_rested_message -> totalview:add_order_with_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_add_order_attributed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message to_totalview_add_order_attributed(const ipc_ns::order_rested_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.attribution.set(m.attribution.get().value());
    return out;
}

// trade_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_replaced_traded)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_replaced_traded(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replaced_order_id.get().value());
    return out;
}

// trade_message -> totalview:order_executed_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_message to_totalview_order_executed(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.resting_order_id.get().value());
    out.fields.executed_shares.set(m.quantity.get().value());
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> totalview:order_executed_with_price_message  (NsmEquities.Ipc.Transforms.xml: totalview_crossed_resting)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_with_price_message to_totalview_crossed_resting(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_with_price_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.printable.set(static_cast<value_of<decltype(out.fields.printable)>>('N'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.resting_order_id.get().value());
    out.fields.executed_shares.set(m.quantity.get().value());
    out.fields.match_number.set(m.execution_id.get().value());
    out.fields.execution_price.set(static_cast<value_of<decltype(out.fields.execution_price)>>(m.price.get().value()));
    return out;
}

// trade_message -> totalview:order_executed_with_price_message  (NsmEquities.Ipc.Transforms.xml: totalview_crossed_aggressor)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_with_price_message to_totalview_crossed_aggressor(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_with_price_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.printable.set(static_cast<value_of<decltype(out.fields.printable)>>('N'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.aggressor_order_id.get().value());
    out.fields.executed_shares.set(m.quantity.get().value());
    out.fields.match_number.set(m.aggressor_execution_id.get().value());
    out.fields.execution_price.set(static_cast<value_of<decltype(out.fields.execution_price)>>(m.price.get().value()));
    return out;
}

// trade_message -> totalview:order_cancel_message  (NsmEquities.Ipc.Transforms.xml: totalview_discretion_taken)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message to_totalview_discretion_taken(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.aggressor_order_id.get().value());
    out.fields.cancelled_shares.set(m.quantity.get().value());
    return out;
}

// trade_message -> totalview:non_cross_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_hidden_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message to_totalview_hidden_executed(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(0));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>('B'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> totalview:non_cross_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_extended_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message to_totalview_extended_executed(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(0));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>('B'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> totalview:non_cross_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_extended_life_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message to_totalview_extended_life_executed(const ipc_ns::trade_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(0));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>('B'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// order_canceled_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_delete)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_delete(const ipc_ns::order_canceled_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:order_replace_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replace)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message to_totalview_order_replace(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.original_order_reference_number.set(m.order_id.get().value());
    out.fields.new_order_reference_number.set(m.replacement_id.get().value());
    out.fields.shares.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_rested_message -> totalview:order_replace_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_repriced)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message to_totalview_order_repriced(const ipc_ns::order_rested_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.original_order_reference_number.set(m.refreshed_from.get().value());
    out.fields.new_order_reference_number.set(m.order_id.get().value());
    out.fields.shares.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_replaced_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_away)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_replaced_away(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_moved)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_replaced_moved(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:add_order_no_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_moved_add)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_order_replaced_moved_add(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replacement_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_replaced_message -> totalview:add_order_no_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_added)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_order_replaced_added(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replacement_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_replaced_message -> totalview:add_order_with_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_moved_add_attributed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message to_totalview_order_replaced_moved_add_attributed(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replacement_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.attribution.set(m.attribution.get().value());
    return out;
}

// order_replaced_message -> totalview:add_order_with_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_added_attributed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message to_totalview_order_replaced_added_attributed(const ipc_ns::order_replaced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replacement_id.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.side.get().value())));
    out.fields.shares.set(m.quantity.get().value());
    out.fields.stock.set(m.symbol.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.attribution.set(m.attribution.get().value());
    return out;
}

// order_reduced_message -> totalview:order_cancel_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_cancel)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message to_totalview_order_cancel(const ipc_ns::order_reduced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    out.fields.cancelled_shares.set(m.quantity.get().value());
    return out;
}

// order_eliminated_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_expired)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_expired(const ipc_ns::order_eliminated_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// phase_announced_message -> totalview:system_event_message  (NsmEquities.Ipc.Transforms.xml: totalview_system_event)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message to_totalview_system_event(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>(static_cast<char>(m.announcement.get().value())));
    return out;
}

// phase_announced_message -> totalview:system_event_message  (NsmEquities.Ipc.Transforms.xml: totalview_start_of_messages)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message to_totalview_start_of_messages(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>(static_cast<char>(m.announcement.get().value())));
    return out;
}

// phase_announced_message -> totalview:system_event_message  (NsmEquities.Ipc.Transforms.xml: totalview_end_of_messages)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message to_totalview_end_of_messages(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::system_event_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.event_code.set(static_cast<value_of<decltype(out.fields.event_code)>>(static_cast<char>(m.announcement.get().value())));
    return out;
}

// phase_announced_message -> totalview:ipo_quoting_period_update  (NsmEquities.Ipc.Transforms.xml: totalview_ipo_quoting_period_update)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::ipo_quoting_period_update to_totalview_ipo_quoting_period_update(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::ipo_quoting_period_update out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.ipo_quotation_release_qualifier.set(static_cast<value_of<decltype(out.fields.ipo_quotation_release_qualifier)>>('A'));
    out.fields.ipo_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.ipo_price.get().value())>>(listed.listing_ipoprice_number(m.symbol.get_trimmed().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.ipo_quotation_release_time.set(static_cast<value_of<decltype(out.fields.ipo_quotation_release_time)>>((nanoseconds_since_midnight(m.release.get().value(), new_york()) / 1000000000)));
    return out;
}

// phase_announced_message -> totalview:ipo_quoting_period_update  (NsmEquities.Ipc.Transforms.xml: totalview_ipo_postponed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::ipo_quoting_period_update to_totalview_ipo_postponed(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::ipo_quoting_period_update out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.ipo_quotation_release_time.set(static_cast<value_of<decltype(out.fields.ipo_quotation_release_time)>>(0));
    out.fields.ipo_quotation_release_qualifier.set(static_cast<value_of<decltype(out.fields.ipo_quotation_release_qualifier)>>('C'));
    out.fields.ipo_price.set(static_cast<value_of<decltype(out.fields.ipo_price)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> totalview:ipo_quoting_period_update  (NsmEquities.Ipc.Transforms.xml: totalview_ipo_postponed_release)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::ipo_quoting_period_update to_totalview_ipo_postponed_release(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::ipo_quoting_period_update out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.ipo_quotation_release_qualifier.set(static_cast<value_of<decltype(out.fields.ipo_quotation_release_qualifier)>>('A'));
    out.fields.ipo_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.ipo_price.get().value())>>(listed.listing_ipoprice_number(m.symbol.get_trimmed().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.ipo_quotation_release_time.set(static_cast<value_of<decltype(out.fields.ipo_quotation_release_time)>>((nanoseconds_since_midnight(m.release.get().value(), new_york()) / 1000000000)));
    return out;
}

// phase_announced_message -> totalview:stock_trading_action_message  (NsmEquities.Ipc.Transforms.xml: totalview_ipo_extended)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message to_totalview_ipo_extended(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.trading_state.set(static_cast<value_of<decltype(out.fields.trading_state)>>('Q'));
    out.fields.reserved.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.reason_code.set(static_cast<value_of<decltype(out.fields.reason_code)>>(m.reason.get().value()));
    return out;
}

// phase_announced_message -> totalview:stock_trading_action_message  (NsmEquities.Ipc.Transforms.xml: totalview_stock_trading_action)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message to_totalview_stock_trading_action(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.reserved.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.trading_state.set(static_cast<value_of<decltype(out.fields.trading_state)>>(static_cast<char>(m.announcement.get().value())));
    out.fields.reason_code.set(static_cast<value_of<decltype(out.fields.reason_code)>>(m.reason.get().value()));
    return out;
}

// phase_announced_message -> totalview:operational_halt_message  (NsmEquities.Ipc.Transforms.xml: totalview_operational_halt)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::operational_halt_message to_totalview_operational_halt(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::operational_halt_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.market_code.set(static_cast<value_of<decltype(out.fields.market_code)>>('Q'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.operational_halt_action.set(static_cast<value_of<decltype(out.fields.operational_halt_action)>>(static_cast<char>(m.announcement.get().value())));
    return out;
}

// phase_announced_message -> totalview:stock_trading_action_message  (NsmEquities.Ipc.Transforms.xml: totalview_luld_pause)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message to_totalview_luld_pause(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.trading_state.set(static_cast<value_of<decltype(out.fields.trading_state)>>('P'));
    out.fields.reserved.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.reason_code.set(static_cast<value_of<decltype(out.fields.reason_code)>>(m.reason.get().value()));
    return out;
}

// phase_announced_message -> totalview:stock_trading_action_message  (NsmEquities.Ipc.Transforms.xml: totalview_quotation)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message to_totalview_quotation(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.trading_state.set(static_cast<value_of<decltype(out.fields.trading_state)>>('Q'));
    out.fields.reserved.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.reason_code.set(static_cast<value_of<decltype(out.fields.reason_code)>>(m.reason.get().value()));
    return out;
}

// phase_announced_message -> totalview:luld_auction_collar_message  (NsmEquities.Ipc.Transforms.xml: totalview_quotation_collar)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::luld_auction_collar_message to_totalview_quotation_collar(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::luld_auction_collar_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.auction_collar_reference_price.set(static_cast<value_of<decltype(out.fields.auction_collar_reference_price)>>(m.collar_reference.get().value()));
    out.fields.upper_auction_collar_price.set(static_cast<value_of<decltype(out.fields.upper_auction_collar_price)>>(m.collar_upper.get().value()));
    out.fields.lower_auction_collar_price.set(static_cast<value_of<decltype(out.fields.lower_auction_collar_price)>>(m.collar_lower.get().value()));
    out.fields.auction_collar_extension.set(m.collar_extension.get().value());
    return out;
}

// phase_announced_message -> totalview:luld_auction_collar_message  (NsmEquities.Ipc.Transforms.xml: totalview_luld_collar)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::luld_auction_collar_message to_totalview_luld_collar(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::luld_auction_collar_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.auction_collar_reference_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.auction_collar_reference_price.get().value())>>(listed.listing_luldreference_number(m.symbol.get_trimmed().value())));
    out.fields.upper_auction_collar_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.upper_auction_collar_price.get().value())>>(listed.listing_luldupper_number(m.symbol.get_trimmed().value())));
    out.fields.lower_auction_collar_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.lower_auction_collar_price.get().value())>>(listed.listing_luldlower_number(m.symbol.get_trimmed().value())));
    out.fields.auction_collar_extension.set(static_cast<value_of<decltype(out.fields.auction_collar_extension)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    return out;
}

// trade_broken_message -> totalview:broken_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_broken_trade)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::broken_trade_message to_totalview_broken_trade(const ipc_ns::trade_broken_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::broken_trade_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// phase_announced_message -> totalview:luld_auction_collar_message  (NsmEquities.Ipc.Transforms.xml: totalview_luld_collar_extended)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::luld_auction_collar_message to_totalview_luld_collar_extended(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::luld_auction_collar_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.auction_collar_reference_price.set(static_cast<value_of<decltype(out.fields.auction_collar_reference_price)>>(m.collar_reference.get().value()));
    out.fields.upper_auction_collar_price.set(static_cast<value_of<decltype(out.fields.upper_auction_collar_price)>>(m.collar_upper.get().value()));
    out.fields.lower_auction_collar_price.set(static_cast<value_of<decltype(out.fields.lower_auction_collar_price)>>(m.collar_lower.get().value()));
    out.fields.auction_collar_extension.set(m.collar_extension.get().value());
    return out;
}

// phase_announced_message -> totalview:mwcb_status_level_message  (NsmEquities.Ipc.Transforms.xml: totalview_mwcb_status_1)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_status_level_message to_totalview_mwcb_status_1(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_status_level_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.breached_level.set(static_cast<value_of<decltype(out.fields.breached_level)>>('1'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:mwcb_status_level_message  (NsmEquities.Ipc.Transforms.xml: totalview_mwcb_status_2)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_status_level_message to_totalview_mwcb_status_2(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_status_level_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.breached_level.set(static_cast<value_of<decltype(out.fields.breached_level)>>('2'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:mwcb_status_level_message  (NsmEquities.Ipc.Transforms.xml: totalview_mwcb_status_3)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_status_level_message to_totalview_mwcb_status_3(const ipc_ns::phase_announced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_status_level_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.breached_level.set(static_cast<value_of<decltype(out.fields.breached_level)>>('3'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:mwcb_decline_level_message  (NsmEquities.Ipc.Transforms.xml: totalview_mwcb_decline_level)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_decline_level_message to_totalview_mwcb_decline_level(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::mwcb_decline_level_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(0));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.level_1.set(static_cast<std::remove_cvref_t<decltype(out.fields.level_1.get().value())>>(listed.listing_mwcblevel1_number(m.symbol.get_trimmed().value())));
    out.fields.level_2.set(static_cast<std::remove_cvref_t<decltype(out.fields.level_2.get().value())>>(listed.listing_mwcblevel2_number(m.symbol.get_trimmed().value())));
    out.fields.level_3.set(static_cast<std::remove_cvref_t<decltype(out.fields.level_3.get().value())>>(listed.listing_mwcblevel3_number(m.symbol.get_trimmed().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:stock_directory_message  (NsmEquities.Ipc.Transforms.xml: totalview_stock_directory)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_directory_message to_totalview_stock_directory(const ipc_ns::phase_announced_message& m, std::string_view instrument, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_directory_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(instrument)));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.stock.set(instrument);
    out.fields.market_category.set(static_cast<std::remove_cvref_t<decltype(out.fields.market_category.get().value())>>(listed.listing_marketcategory(instrument).empty() ? ' ' : listed.listing_marketcategory(instrument).front()));
    out.fields.financial_status_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.financial_status_indicator.get().value())>>(listed.listing_financialstatus(instrument).empty() ? ' ' : listed.listing_financialstatus(instrument).front()));
    out.fields.round_lot_size.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lot_size.get().value())>>(listed.listing_rulesroundlot_number(instrument)));
    out.fields.round_lots_only.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lots_only.get().value())>>(listed.listing_roundlotsonly(instrument).empty() ? ' ' : listed.listing_roundlotsonly(instrument).front()));
    out.fields.issue_classification.set(static_cast<std::remove_cvref_t<decltype(out.fields.issue_classification.get().value())>>(listed.listing_issueclassification(instrument).empty() ? ' ' : listed.listing_issueclassification(instrument).front()));
    out.fields.issue_sub_type.set(listed.listing_issuesubtype(instrument));
    out.fields.authenticity.set(static_cast<std::remove_cvref_t<decltype(out.fields.authenticity.get().value())>>(listed.listing_authenticity(instrument).empty() ? ' ' : listed.listing_authenticity(instrument).front()));
    out.fields.short_sale_threshold_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.short_sale_threshold_indicator.get().value())>>(listed.listing_shortsalethreshold(instrument).empty() ? ' ' : listed.listing_shortsalethreshold(instrument).front()));
    out.fields.ipo_flag.set(static_cast<std::remove_cvref_t<decltype(out.fields.ipo_flag.get().value())>>(listed.listing_ipoflag(instrument).empty() ? ' ' : listed.listing_ipoflag(instrument).front()));
    out.fields.luld_reference_price_tier.set(static_cast<std::remove_cvref_t<decltype(out.fields.luld_reference_price_tier.get().value())>>(listed.listing_luldtier(instrument).empty() ? ' ' : listed.listing_luldtier(instrument).front()));
    out.fields.etp_flag.set(static_cast<std::remove_cvref_t<decltype(out.fields.etp_flag.get().value())>>(listed.listing_etpflag(instrument).empty() ? ' ' : listed.listing_etpflag(instrument).front()));
    out.fields.etp_leverage_factor.set(static_cast<std::remove_cvref_t<decltype(out.fields.etp_leverage_factor.get().value())>>(listed.listing_etpleverage_number(instrument)));
    out.fields.inverse_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.inverse_indicator.get().value())>>(listed.listing_inverse(instrument).empty() ? ' ' : listed.listing_inverse(instrument).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:stock_trading_action_message  (NsmEquities.Ipc.Transforms.xml: totalview_trading_action_spin)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message to_totalview_trading_action_spin(const ipc_ns::phase_announced_message& m, std::string_view instrument, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::stock_trading_action_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(instrument)));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.stock.set(instrument);
    out.fields.trading_state.set(static_cast<value_of<decltype(out.fields.trading_state)>>('T'));
    out.fields.reserved.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.reason_code.set(static_cast<value_of<decltype(out.fields.reason_code)>>(" "));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// phase_announced_message -> totalview:reg_sho_short_sale_price_test_restricted_indicator_message  (NsmEquities.Ipc.Transforms.xml: totalview_reg_sho_spin)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::reg_sho_short_sale_price_test_restricted_indicator_message to_totalview_reg_sho_spin(const ipc_ns::phase_announced_message& m, std::string_view instrument, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::reg_sho_short_sale_price_test_restricted_indicator_message out{};
    out.fields.locate_code.set(static_cast<std::remove_cvref_t<decltype(out.fields.locate_code.get().value())>>(listed.locate_of(instrument)));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.stock.set(instrument);
    out.fields.reg_sho_action.set(static_cast<std::remove_cvref_t<decltype(out.fields.reg_sho_action.get().value())>>(listed.listing_regsho(instrument).empty() ? ' ' : listed.listing_regsho(instrument).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// price_test_message -> totalview:reg_sho_short_sale_price_test_restricted_indicator_message  (NsmEquities.Ipc.Transforms.xml: totalview_reg_sho_triggered)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::reg_sho_short_sale_price_test_restricted_indicator_message to_totalview_reg_sho_triggered(const ipc_ns::price_test_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::reg_sho_short_sale_price_test_restricted_indicator_message out{};
    out.fields.locate_code.set(static_cast<std::remove_cvref_t<decltype(out.fields.locate_code.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.reg_sho_action.set(static_cast<value_of<decltype(out.fields.reg_sho_action)>>('1'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    return out;
}

// price_test_message -> totalview:reg_sho_short_sale_price_test_restricted_indicator_message  (NsmEquities.Ipc.Transforms.xml: totalview_reg_sho_continued)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::reg_sho_short_sale_price_test_restricted_indicator_message to_totalview_reg_sho_continued(const ipc_ns::price_test_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::reg_sho_short_sale_price_test_restricted_indicator_message out{};
    out.fields.locate_code.set(static_cast<std::remove_cvref_t<decltype(out.fields.locate_code.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.reg_sho_action.set(static_cast<value_of<decltype(out.fields.reg_sho_action)>>('2'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.stock.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> totalview:market_participant_position_message  (NsmEquities.Ipc.Transforms.xml: totalview_market_participant_spin)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::market_participant_position_message to_totalview_market_participant_spin(const ipc_ns::phase_announced_message& m, std::string_view instrument, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::market_participant_position_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(instrument)));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.mpid.set(listed.listing_memberrole(instrument));
    out.fields.stock.set(instrument);
    out.fields.primary_market_maker.set(static_cast<std::remove_cvref_t<decltype(out.fields.primary_market_maker.get().value())>>(listed.listing_memberprimary(instrument).empty() ? ' ' : listed.listing_memberprimary(instrument).front()));
    out.fields.market_maker_mode.set(static_cast<std::remove_cvref_t<decltype(out.fields.market_maker_mode.get().value())>>(listed.listing_membermode(instrument).empty() ? ' ' : listed.listing_membermode(instrument).front()));
    out.fields.market_participant_state.set(static_cast<std::remove_cvref_t<decltype(out.fields.market_participant_state.get().value())>>(listed.listing_memberstate(instrument).empty() ? ' ' : listed.listing_memberstate(instrument).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    return out;
}

// cross_completed_message -> totalview:cross_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_cross_trade)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::cross_trade_message to_totalview_cross_trade(const ipc_ns::cross_completed_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::cross_trade_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.cross_shares.set(static_cast<value_of<decltype(out.fields.cross_shares)>>(m.quantity.get().value()));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.cross_price.set(static_cast<value_of<decltype(out.fields.cross_price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(m.cross.get().value())));
    return out;
}

// cross_completed_message -> totalview:cross_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_halt_cross_trade)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::cross_trade_message to_totalview_halt_cross_trade(const ipc_ns::cross_completed_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::cross_trade_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.cross_shares.set(static_cast<value_of<decltype(out.fields.cross_shares)>>(m.quantity.get().value()));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.cross_price.set(static_cast<value_of<decltype(out.fields.cross_price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>([](char value) { switch (value) { case 'I': return 'H'; default: return value; } }(static_cast<char>(m.cross.get().value()))));
    return out;
}

// imbalance_indicated_message -> totalview:net_order_imbalance_indicator_message  (NsmEquities.Ipc.Transforms.xml: totalview_noii)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::net_order_imbalance_indicator_message to_totalview_noii(const ipc_ns::imbalance_indicated_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::net_order_imbalance_indicator_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.paired_shares.set(m.paired_quantity.get().value());
    out.fields.imbalance_shares.set(m.imbalance_quantity.get().value());
    out.fields.imbalance_direction.set(static_cast<value_of<decltype(out.fields.imbalance_direction)>>(static_cast<char>(m.imbalance_direction.get().value())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.far_price.set(static_cast<value_of<decltype(out.fields.far_price)>>(m.far_price.get().value()));
    out.fields.near_price.set(static_cast<value_of<decltype(out.fields.near_price)>>(m.near_price.get().value()));
    out.fields.current_reference_price.set(static_cast<value_of<decltype(out.fields.current_reference_price)>>(m.reference_price.get().value()));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>([](char value) { switch (value) { case 'I': return 'H'; default: return value; } }(static_cast<char>(m.cross.get().value()))));
    out.fields.price_variation_indicator.set(static_cast<value_of<decltype(out.fields.price_variation_indicator)>>(static_cast<char>(m.price_variation.get().value())));
    return out;
}

// imbalance_indicated_message -> totalview:net_order_imbalance_indicator_message  (NsmEquities.Ipc.Transforms.xml: totalview_noii_insufficient)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::net_order_imbalance_indicator_message to_totalview_noii_insufficient(const ipc_ns::imbalance_indicated_message& m, const Listed& listed) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::net_order_imbalance_indicator_message out{};
    out.fields.stock_locate.set(static_cast<std::remove_cvref_t<decltype(out.fields.stock_locate.get().value())>>(listed.locate_of(m.symbol.get_trimmed().value())));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.paired_shares.set(m.paired_quantity.get().value());
    out.fields.imbalance_shares.set(m.imbalance_quantity.get().value());
    out.fields.imbalance_direction.set(static_cast<value_of<decltype(out.fields.imbalance_direction)>>(static_cast<char>(m.imbalance_direction.get().value())));
    out.fields.stock.set(m.symbol.get().value());
    out.fields.far_price.set(static_cast<value_of<decltype(out.fields.far_price)>>(m.far_price.get().value()));
    out.fields.near_price.set(static_cast<value_of<decltype(out.fields.near_price)>>(m.near_price.get().value()));
    out.fields.current_reference_price.set(static_cast<value_of<decltype(out.fields.current_reference_price)>>(m.reference_price.get().value()));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>([](char value) { switch (value) { case 'I': return 'H'; default: return value; } }(static_cast<char>(m.cross.get().value()))));
    out.fields.price_variation_indicator.set(static_cast<value_of<decltype(out.fields.price_variation_indicator)>>(static_cast<char>(m.price_variation.get().value())));
    return out;
}

}
