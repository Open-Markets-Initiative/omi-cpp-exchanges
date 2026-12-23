#pragma once

#include "external/deep-iextp/v1.08/messages/application/TradeReportMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/TradeBreakMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/TradeReportMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/TradeBreakMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/PriceLevelBuyUpdateMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/PriceLevelSellUpdateMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/QuoteUpdateMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/AddOrderMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderExecutedMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/TradeMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/TradeBreakMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderDeleteMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderModifyMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/SystemEventMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/SystemEventMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SystemEventMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/SecurityDirectoryMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/SecurityDirectoryMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SecurityDirectoryMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/ShortSalePriceTestStatusMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/OperationalHaltStatusMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/TradingStatusMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/ShortSalePriceTestStatusMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/OperationalHaltStatusMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/TradingStatusMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/ShortSalePriceTestStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OperationalHaltStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/TradingStatusMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/AuctionInformationMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/AuctionInformationMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/OfficialPriceMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/OfficialPriceMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/SecurityEventMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/SecurityEventMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PriceTestMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ImbalanceIndicatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CrossCompletedMessage.hpp"
#include "../marketdata/tops/book/Book.hpp"
#include "../marketdata/deep/book/Book.hpp"
#include "../marketdata/deepplus/book/Book.hpp"
#include <type_traits>
#include <utility>
#include "internal/matchingengine-ipc/v2026/structs/InstrumentMessage.hpp"
#include <map>
#include <string>
#include <vector>
#include <string_view>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <unordered_map>

namespace sim {

namespace ipc_ns = iex::iexequities::matchingengine::ipc::v2026;

// What the venue's instrument store said of each instrument, as the engine said it on: each fact a
// transform reads, by the instrument the Ipc names it by. Filled as each Instrument Message arrives,
// before anything about its instrument; one it has not been told of reads as nothing.
class Listed {
public:
    // What an Instrument Message says of its instrument, kept for the transforms.
    void on_instrument(const ipc_ns::instrument_message& m) {
        const std::string instrument(m.symbol.get_trimmed().value());
        if (!facts_.contains(instrument)) { order_.push_back(instrument); }
        auto& fact = facts_[instrument];
        fact.flags = static_cast<std::int64_t>(m.flags.get().value_or(255));
        fact.rulesroundlot = static_cast<std::int64_t>(m.round_lot.get().value());
        fact.reference = static_cast<std::int64_t>(m.reference.get().value_or(0));
        fact.luldtier = static_cast<std::int64_t>(m.luld_tier.get().value_or(static_cast<std::remove_cvref_t<decltype(m.luld_tier.get())>::value_type>(255)));
        fact.stateshortsaletest = static_cast<std::int64_t>(m.short_sale_test.get().value());
        fact.stateoperationalhalt = std::string(1, static_cast<char>(m.operational_halt.get().value()));
        fact.statehalted = std::string(1, static_cast<char>(m.halted.get().value()));
        fact.stateretailliquidity = std::string(1, static_cast<char>(m.retail_liquidity.get().value()));
        fact.numberprefix = static_cast<std::int64_t>(m.number_prefix.get().value());
    }

    // The instrument's Flags, as the store said it.
    std::int64_t listing_flags_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->flags} : std::int64_t{};
    }

    // The instrument's Rules/RoundLot, as the store said it.
    std::int64_t listing_rulesroundlot_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->rulesroundlot} : std::int64_t{};
    }

    // The instrument's Reference, as the store said it.
    std::int64_t listing_reference_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->reference} : std::int64_t{};
    }

    // The instrument's LuldTier, as the store said it.
    std::int64_t listing_luldtier_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->luldtier} : std::int64_t{};
    }

    // The instrument's State/ShortSaleTest, as the store said it.
    std::int64_t listing_stateshortsaletest_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->stateshortsaletest} : std::int64_t{};
    }

    // The instrument's State/OperationalHalt, as the store said it.
    std::string_view listing_stateoperationalhalt(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->stateoperationalhalt} : std::string_view{};
    }

    // The instrument's State/Halted, as the store said it.
    std::string_view listing_statehalted(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->statehalted} : std::string_view{};
    }

    // The instrument's State/RetailLiquidity, as the store said it.
    std::string_view listing_stateretailliquidity(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::string_view{fact->stateretailliquidity} : std::string_view{};
    }

    // The instrument's NumberPrefix, as the store said it.
    std::int64_t listing_numberprefix_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->numberprefix} : std::int64_t{};
    }

    // Every instrument it has been told of, in the order the store said them: what the start of the day lists.
    const std::vector<std::string>& instruments() const { return order_; }

private:
    struct Facts {
        std::int64_t flags = 0;
        std::int64_t rulesroundlot = 0;
        std::int64_t reference = 0;
        std::int64_t luldtier = 0;
        std::int64_t stateshortsaletest = 0;
        std::string  stateoperationalhalt;
        std::string  statehalted;
        std::string  stateretailliquidity;
        std::int64_t numberprefix = 0;
    };

    const Facts* find(std::string_view instrument) const {
        const auto at = facts_.find(instrument);
        return at != facts_.end() ? &at->second : nullptr;
    }

    std::map<std::string, Facts, std::less<>> facts_;
    std::vector<std::string> order_;   // every instrument told of, in the order told
};

// A feed's own numbering of orders and fills (its <Numbers>): one count for each instrument, a number drawn from it for
// each order the venue takes and each message drawing one of its own, in the order the Ipc says them, written as the
// instrument's prefix above the count. Each count starts at 1.
class Numbering {
public:
    explicit Numbering(int shift) : shift_(shift) {}

    // The order an Ipc message names draws the next number of its instrument, kept by its id.
    void order(std::string_view instrument, std::int64_t prefix, std::uint64_t id) { orders_[id] = next(instrument, prefix); }

    // The message draws a number of its own: each fill's.
    void draw(std::string_view instrument, std::int64_t prefix) { drawn_ = next(instrument, prefix); }
    // The message draws a number of its own for the match it carries, kept by the match's number: what a match broken names.
    void draw(std::string_view instrument, std::int64_t prefix, std::uint64_t match) { drawn_ = next(instrument, prefix); matches_[match] = drawn_; }

    // The number the message last drew.
    std::uint64_t drawn() const { return drawn_; }

    // The number an order drew; 0 for one the feed never heard taken.
    std::uint64_t of(std::uint64_t id) const {
        const auto at = orders_.find(id);
        return at == orders_.end() ? 0 : at->second;
    }
    // The number drawn for a match; 0 for one the feed never drew for.
    std::uint64_t of_match(std::uint64_t match) const {
        const auto at = matches_.find(match);
        return at == matches_.end() ? 0 : at->second;
    }

private:
    std::uint64_t next(std::string_view instrument, std::int64_t prefix) {
        return (static_cast<std::uint64_t>(prefix) << shift_) | ++counts_[std::string(instrument)];
    }

    int shift_;
    std::map<std::string, std::uint64_t> counts_;
    std::unordered_map<std::uint64_t, std::uint64_t> orders_;
    std::unordered_map<std::uint64_t, std::uint64_t> matches_;
    std::uint64_t drawn_ = 0;
};

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// trade_message -> deep:trade_report_message  (IexEquities.Ipc.Transforms.xml: deep_trade)
inline iex::iexequities::deep::iextp::v1_08::trade_report_message to_deep_trade(const ipc_ns::trade_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::trade_report_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_message -> deep:trade_report_message  (IexEquities.Ipc.Transforms.xml: deep_cross_trade)
inline iex::iexequities::deep::iextp::v1_08::trade_report_message to_deep_cross_trade(const ipc_ns::trade_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::trade_report_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// trade_broken_message -> deep:trade_break_message  (IexEquities.Ipc.Transforms.xml: deep_trade_break)
inline iex::iexequities::deep::iextp::v1_08::trade_break_message to_deep_trade_break(const ipc_ns::trade_broken_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::trade_break_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_broken_message -> deep:trade_break_message  (IexEquities.Ipc.Transforms.xml: deep_cross_trade_break)
inline iex::iexequities::deep::iextp::v1_08::trade_break_message to_deep_cross_trade_break(const ipc_ns::trade_broken_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::trade_break_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// trade_message -> tops:trade_report_message  (IexEquities.Ipc.Transforms.xml: tops_trade)
inline iex::iexequities::tops::iextp::v1_66::trade_report_message to_tops_trade(const ipc_ns::trade_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::trade_report_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_message -> tops:trade_report_message  (IexEquities.Ipc.Transforms.xml: tops_cross_trade)
inline iex::iexequities::tops::iextp::v1_66::trade_report_message to_tops_cross_trade(const ipc_ns::trade_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::trade_report_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// trade_broken_message -> tops:trade_break_message  (IexEquities.Ipc.Transforms.xml: tops_trade_break)
inline iex::iexequities::tops::iextp::v1_66::trade_break_message to_tops_trade_break(const ipc_ns::trade_broken_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::trade_break_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_broken_message -> tops:trade_break_message  (IexEquities.Ipc.Transforms.xml: tops_cross_trade_break)
inline iex::iexequities::tops::iextp::v1_66::trade_break_message to_tops_cross_trade_break(const ipc_ns::trade_broken_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::trade_break_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// order_rested_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_rested_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_rested_buy(const ipc_ns::order_rested_message& m, const sim::deep::book::OrderAddReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_rested_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_rested_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_rested_sell(const ipc_ns::order_rested_message& m, const sim::deep::book::OrderAddReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// trade_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_traded_resting_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_traded_resting_buy(const ipc_ns::trade_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// trade_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_traded_resting_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_traded_resting_sell(const ipc_ns::trade_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// trade_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_traded_arriving_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_traded_arriving_buy(const ipc_ns::trade_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// trade_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_traded_arriving_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_traded_arriving_sell(const ipc_ns::trade_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_canceled_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_canceled_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_canceled_buy(const ipc_ns::order_canceled_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_canceled_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_canceled_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_canceled_sell(const ipc_ns::order_canceled_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_eliminated_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_eliminated_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_eliminated_buy(const ipc_ns::order_eliminated_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.symbol.set(std::string_view(booked.key.bytes.data(), booked.key.bytes.size()));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// order_eliminated_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_eliminated_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_eliminated_sell(const ipc_ns::order_eliminated_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.symbol.set(std::string_view(booked.key.bytes.data(), booked.key.bytes.size()));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// order_replaced_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_left_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_replaced_left_buy(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderReplaceReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_left_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_replaced_left_sell(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderReplaceReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_rested_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_replaced_rested_buy(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderReplaceReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.size.set(booked.new_level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.new_level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_rested_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_replaced_rested_sell(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderReplaceReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.size.set(booked.new_level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.new_level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_emptied_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_replaced_emptied_buy(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderReplaceReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_emptied_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_replaced_emptied_sell(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderReplaceReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_hidden_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_replaced_hidden_buy(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_hidden_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_replaced_hidden_sell(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_traded_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_replaced_traded_buy(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_replaced_traded_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_replaced_traded_sell(const ipc_ns::order_replaced_message& m, const sim::deep::book::OrderDeleteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_reduced_message -> deep:price_level_buy_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_reduced_buy)
inline iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message to_deep_level_reduced_buy(const ipc_ns::order_reduced_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_buy_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_reduced_message -> deep:price_level_sell_update_message  (IexEquities.Ipc.Transforms.xml: deep_level_reduced_sell)
inline iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message to_deep_level_reduced_sell(const ipc_ns::order_reduced_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexequities::deep::iextp::v1_08::price_level_sell_update_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.size.set(booked.level_qty ? static_cast<value_of<decltype(out.fields.size)>>((*booked.level_qty)) : static_cast<value_of<decltype(out.fields.size)>>(0));
    out.fields.event_flags.set(static_cast<value_of<decltype(out.fields.event_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_rested_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_rested)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_rested(const ipc_ns::order_rested_message& m, const sim::tops::book::OrderAddReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// trade_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_traded)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_traded(const ipc_ns::trade_message& m, const sim::tops::book::TopReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_canceled_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_canceled)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_canceled(const ipc_ns::order_canceled_message& m, const sim::tops::book::OrderDeleteReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_reduced_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_reduced)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_reduced(const ipc_ns::order_reduced_message& m, const sim::tops::book::TopReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_eliminated_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_eliminated)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_eliminated(const ipc_ns::order_eliminated_message& m, const sim::tops::book::OrderDeleteReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.symbol.set(std::string_view(booked.key.bytes.data(), booked.key.bytes.size()));
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// order_replaced_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_replaced)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_replaced(const ipc_ns::order_replaced_message& m, const sim::tops::book::OrderReplaceReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_replaced_hidden)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_replaced_hidden(const ipc_ns::order_replaced_message& m, const sim::tops::book::OrderDeleteReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_quote_replaced_traded)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_quote_replaced_traded(const ipc_ns::order_replaced_message& m, const sim::tops::book::OrderDeleteReport& booked) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.bid_size.set(booked.bid_qty ? static_cast<value_of<decltype(out.fields.bid_size)>>((*booked.bid_qty)) : static_cast<value_of<decltype(out.fields.bid_size)>>(0));
    out.fields.bid_price.set(booked.bid_price ? static_cast<value_of<decltype(out.fields.bid_price)>>((*booked.bid_price)) : static_cast<value_of<decltype(out.fields.bid_price)>>(0));
    out.fields.ask_price.set(booked.ask_price ? static_cast<value_of<decltype(out.fields.ask_price)>>((*booked.ask_price)) : static_cast<value_of<decltype(out.fields.ask_price)>>(0));
    out.fields.ask_size.set(booked.ask_qty ? static_cast<value_of<decltype(out.fields.ask_size)>>((*booked.ask_qty)) : static_cast<value_of<decltype(out.fields.ask_size)>>(0));
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 128LL; case 'X': return 192LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_rested_message -> deepplus:add_order_message  (IexEquities.Ipc.Transforms.xml: deepplus_add_order)
inline iex::iexequities::deepplus::iextp::v1_05::add_order_message to_deepplus_add_order(const ipc_ns::order_rested_message& m, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::add_order_message out{};
    out.fields.order_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.order_id.get().value()))));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](char value) { switch (value) { case 'B': return '8'; case 'S': return '5'; default: return value; } }(static_cast<char>(m.side.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    return out;
}

// trade_message -> deepplus:order_executed_message  (IexEquities.Ipc.Transforms.xml: deepplus_order_executed)
inline iex::iexequities::deepplus::iextp::v1_05::order_executed_message to_deepplus_order_executed(const ipc_ns::trade_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::order_executed_message out{};
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.resting_order_id.get().value()))));
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.drawn()));
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_message -> deepplus:order_executed_message  (IexEquities.Ipc.Transforms.xml: deepplus_cross_executed)
inline iex::iexequities::deepplus::iextp::v1_05::order_executed_message to_deepplus_cross_executed(const ipc_ns::trade_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::order_executed_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.resting_order_id.get().value()))));
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.drawn()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// trade_message -> deepplus:order_executed_message  (IexEquities.Ipc.Transforms.xml: deepplus_cross_aggressor_executed)
inline iex::iexequities::deepplus::iextp::v1_05::order_executed_message to_deepplus_cross_aggressor_executed(const ipc_ns::trade_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::order_executed_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.aggressor_order_id.get().value()))));
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.drawn()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// trade_message -> deepplus:trade_message  (IexEquities.Ipc.Transforms.xml: deepplus_trade)
inline iex::iexequities::deepplus::iextp::v1_05::trade_message to_deepplus_trade(const ipc_ns::trade_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::trade_message out{};
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.drawn()));
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_message -> deepplus:trade_message  (IexEquities.Ipc.Transforms.xml: deepplus_cross_trade)
inline iex::iexequities::deepplus::iextp::v1_05::trade_message to_deepplus_cross_trade(const ipc_ns::trade_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::trade_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.drawn()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// trade_broken_message -> deepplus:trade_break_message  (IexEquities.Ipc.Transforms.xml: deepplus_trade_break)
inline iex::iexequities::deepplus::iextp::v1_05::trade_break_message to_deepplus_trade_break(const ipc_ns::trade_broken_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::trade_break_message out{};
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.of_match(static_cast<std::uint64_t>(m.execution_id.get().value()))));
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'P': return 64LL; case 'R': return 0LL; case 'A': return 64LL; case 'H': return 0LL; case 'X': return 64LL; case 'C': return 64LL; default: return 64LL; } }(m.market_session.get().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'f') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    if (static_cast<char>(m.aggressor_instruction.get().value()) == 'y') {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 128));
    }
    return out;
}

// trade_broken_message -> deepplus:trade_break_message  (IexEquities.Ipc.Transforms.xml: deepplus_cross_trade_break)
inline iex::iexequities::deepplus::iextp::v1_05::trade_break_message to_deepplus_cross_trade_break(const ipc_ns::trade_broken_message& m, const Listed& listed, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::trade_break_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(24));
    out.fields.trade_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.trade_id.get().value())>>(numbered.of_match(static_cast<std::uint64_t>(m.execution_id.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.size.set(m.quantity.get().value());
    if (static_cast<std::int64_t>(m.quantity.get().value()) < listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())) {
        out.fields.sale_condition_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.sale_condition_flags.get().value())>>(out.fields.sale_condition_flags.get().value() | 32));
    }
    return out;
}

// order_canceled_message -> deepplus:order_delete_message  (IexEquities.Ipc.Transforms.xml: deepplus_order_delete)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_order_delete(const ipc_ns::order_canceled_message& m, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.order_id.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_reduced_message -> deepplus:order_modify_message  (IexEquities.Ipc.Transforms.xml: deepplus_order_reduced)
inline iex::iexequities::deepplus::iextp::v1_05::order_modify_message to_deepplus_order_reduced(const ipc_ns::order_reduced_message& m, const Numbering& numbered, const sim::deepplus::book::OrderExecuteReport& booked) {
    iex::iexequities::deepplus::iextp::v1_05::order_modify_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(booked.order_price));
    out.fields.modify_flags.set(static_cast<value_of<decltype(out.fields.modify_flags)>>(1));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.order_id.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.size.set(m.remaining.get().value());
    return out;
}

// order_eliminated_message -> deepplus:order_delete_message  (IexEquities.Ipc.Transforms.xml: deepplus_order_eliminated)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_order_eliminated(const ipc_ns::order_eliminated_message& m, const Numbering& numbered, const sim::deepplus::book::OrderDeleteReport& booked) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.symbol.set(std::string_view(booked.key.bytes.data(), booked.key.bytes.size()));
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.order_id.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// trade_message -> deepplus:order_delete_message  (IexEquities.Ipc.Transforms.xml: deepplus_replaced_traded)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_replaced_traded(const ipc_ns::trade_message& m, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.replaced_order_id.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deepplus:order_delete_message  (IexEquities.Ipc.Transforms.xml: deepplus_replaced_delete)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_replaced_delete(const ipc_ns::order_replaced_message& m, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.order_id_reference.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id_reference.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.order_id.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// order_replaced_message -> deepplus:add_order_message  (IexEquities.Ipc.Transforms.xml: deepplus_replaced_add)
inline iex::iexequities::deepplus::iextp::v1_05::add_order_message to_deepplus_replaced_add(const ipc_ns::order_replaced_message& m, const Numbering& numbered) {
    iex::iexequities::deepplus::iextp::v1_05::add_order_message out{};
    out.fields.order_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.order_id.get().value())>>(numbered.of(static_cast<std::uint64_t>(m.replacement_id.get().value()))));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](char value) { switch (value) { case 'B': return '8'; case 'S': return '5'; default: return value; } }(static_cast<char>(m.side.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    return out;
}

// phase_announced_message -> tops:system_event_message  (IexEquities.Ipc.Transforms.xml: tops_system_event)
inline iex::iexequities::tops::iextp::v1_66::system_event_message to_tops_system_event(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::system_event_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>([](char value) { switch (value) { case 'Q': return 'R'; default: return value; } }(static_cast<char>(m.announcement.get().value()))));
    return out;
}

// phase_announced_message -> tops:system_event_message  (IexEquities.Ipc.Transforms.xml: tops_start_of_system_hours)
inline iex::iexequities::tops::iextp::v1_66::system_event_message to_tops_start_of_system_hours(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('S'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> tops:system_event_message  (IexEquities.Ipc.Transforms.xml: tops_end_of_messages)
inline iex::iexequities::tops::iextp::v1_66::system_event_message to_tops_end_of_messages(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deep:system_event_message  (IexEquities.Ipc.Transforms.xml: deep_system_event)
inline iex::iexequities::deep::iextp::v1_08::system_event_message to_deep_system_event(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::system_event_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>([](char value) { switch (value) { case 'Q': return 'R'; default: return value; } }(static_cast<char>(m.announcement.get().value()))));
    return out;
}

// phase_announced_message -> deep:system_event_message  (IexEquities.Ipc.Transforms.xml: deep_start_of_system_hours)
inline iex::iexequities::deep::iextp::v1_08::system_event_message to_deep_start_of_system_hours(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('S'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deep:system_event_message  (IexEquities.Ipc.Transforms.xml: deep_end_of_messages)
inline iex::iexequities::deep::iextp::v1_08::system_event_message to_deep_end_of_messages(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:system_event_message  (IexEquities.Ipc.Transforms.xml: deepplus_system_event)
inline iex::iexequities::deepplus::iextp::v1_05::system_event_message to_deepplus_system_event(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::system_event_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>([](char value) { switch (value) { case 'Q': return 'R'; default: return value; } }(static_cast<char>(m.announcement.get().value()))));
    return out;
}

// phase_announced_message -> deepplus:system_event_message  (IexEquities.Ipc.Transforms.xml: deepplus_start_of_system_hours)
inline iex::iexequities::deepplus::iextp::v1_05::system_event_message to_deepplus_start_of_system_hours(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('S'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:system_event_message  (IexEquities.Ipc.Transforms.xml: deepplus_end_of_messages)
inline iex::iexequities::deepplus::iextp::v1_05::system_event_message to_deepplus_end_of_messages(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> tops:security_directory_message  (IexEquities.Ipc.Transforms.xml: tops_security_directory)
inline iex::iexequities::tops::iextp::v1_66::security_directory_message to_tops_security_directory(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::security_directory_message out{};
    out.fields.security_directory_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.security_directory_flags.get().value())>>(listed.listing_flags_number(m.symbol.get_trimmed().value())));
    out.fields.round_lot_size.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lot_size.get().value())>>(listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())));
    out.fields.adjusted_poc_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.adjusted_poc_price.get().value())>>(listed.listing_reference_number(m.symbol.get_trimmed().value())));
    out.fields.luld_tier.set(static_cast<std::remove_cvref_t<decltype(out.fields.luld_tier.get().value())>>(listed.listing_luldtier_number(m.symbol.get_trimmed().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:security_directory_message  (IexEquities.Ipc.Transforms.xml: deep_security_directory)
inline iex::iexequities::deep::iextp::v1_08::security_directory_message to_deep_security_directory(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::security_directory_message out{};
    out.fields.security_directory_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.security_directory_flags.get().value())>>(listed.listing_flags_number(m.symbol.get_trimmed().value())));
    out.fields.round_lot_size.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lot_size.get().value())>>(listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())));
    out.fields.adjusted_poc_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.adjusted_poc_price.get().value())>>(listed.listing_reference_number(m.symbol.get_trimmed().value())));
    out.fields.luld_tier.set(static_cast<std::remove_cvref_t<decltype(out.fields.luld_tier.get().value())>>(listed.listing_luldtier_number(m.symbol.get_trimmed().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:security_directory_message  (IexEquities.Ipc.Transforms.xml: deepplus_security_directory)
inline iex::iexequities::deepplus::iextp::v1_05::security_directory_message to_deepplus_security_directory(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deepplus::iextp::v1_05::security_directory_message out{};
    out.fields.security_directory_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.security_directory_flags.get().value())>>(listed.listing_flags_number(m.symbol.get_trimmed().value())));
    out.fields.round_lot_size.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lot_size.get().value())>>(listed.listing_rulesroundlot_number(m.symbol.get_trimmed().value())));
    out.fields.adjusted_poc_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.adjusted_poc_price.get().value())>>(listed.listing_reference_number(m.symbol.get_trimmed().value())));
    out.fields.luld_tier.set(static_cast<std::remove_cvref_t<decltype(out.fields.luld_tier.get().value())>>(listed.listing_luldtier_number(m.symbol.get_trimmed().value())));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: tops_short_sale_price_test_spin)
inline iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message to_tops_short_sale_price_test_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.short_sale_price_test_status.get().value())>>(listed.listing_stateshortsaletest_number(m.symbol.get_trimmed().value())));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>(' '));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: tops_operational_halt_spin)
inline iex::iexequities::tops::iextp::v1_66::operational_halt_status_message to_tops_operational_halt_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.operational_halt_status.get().value())>>(listed.listing_stateoperationalhalt(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_stateoperationalhalt(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:trading_status_message  (IexEquities.Ipc.Transforms.xml: tops_trading_status_spin)
inline iex::iexequities::tops::iextp::v1_66::trading_status_message to_tops_trading_status_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::trading_status_message out{};
    out.fields.trading_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.trading_status.get().value())>>(listed.listing_statehalted(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_statehalted(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:quote_update_message  (IexEquities.Ipc.Transforms.xml: tops_zero_quote)
inline iex::iexequities::tops::iextp::v1_66::quote_update_message to_tops_zero_quote(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::quote_update_message out{};
    out.fields.quote_update_flags.set(static_cast<value_of<decltype(out.fields.quote_update_flags)>>(64));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:retail_liquidity_indicator_message  (IexEquities.Ipc.Transforms.xml: tops_retail_liquidity_spin)
inline iex::iexequities::tops::iextp::v1_66::retail_liquidity_indicator_message to_tops_retail_liquidity_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::tops::iextp::v1_66::retail_liquidity_indicator_message out{};
    out.fields.retail_liquidity_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.retail_liquidity_indicator.get().value())>>(listed.listing_stateretailliquidity(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_stateretailliquidity(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: deep_short_sale_price_test_spin)
inline iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message to_deep_short_sale_price_test_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.short_sale_price_test_status.get().value())>>(listed.listing_stateshortsaletest_number(m.symbol.get_trimmed().value())));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>(' '));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: deep_operational_halt_spin)
inline iex::iexequities::deep::iextp::v1_08::operational_halt_status_message to_deep_operational_halt_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.operational_halt_status.get().value())>>(listed.listing_stateoperationalhalt(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_stateoperationalhalt(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:trading_status_message  (IexEquities.Ipc.Transforms.xml: deep_trading_status_spin)
inline iex::iexequities::deep::iextp::v1_08::trading_status_message to_deep_trading_status_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::trading_status_message out{};
    out.fields.trading_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.trading_status.get().value())>>(listed.listing_statehalted(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_statehalted(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:retail_liquidity_indicator_message  (IexEquities.Ipc.Transforms.xml: deep_retail_liquidity_spin)
inline iex::iexequities::deep::iextp::v1_08::retail_liquidity_indicator_message to_deep_retail_liquidity_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deep::iextp::v1_08::retail_liquidity_indicator_message out{};
    out.fields.retail_liquidity_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.retail_liquidity_indicator.get().value())>>(listed.listing_stateretailliquidity(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_stateretailliquidity(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_short_sale_price_test_spin)
inline iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message to_deepplus_short_sale_price_test_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.short_sale_price_test_status.get().value())>>(listed.listing_stateshortsaletest_number(m.symbol.get_trimmed().value())));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>(' '));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// price_test_message -> tops:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: tops_short_sale_price_test_triggered)
inline iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message to_tops_short_sale_price_test_triggered(const ipc_ns::price_test_message& m) {
    iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(1));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>('A'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// price_test_message -> tops:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: tops_short_sale_price_test_continued)
inline iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message to_tops_short_sale_price_test_continued(const ipc_ns::price_test_message& m) {
    iex::iexequities::tops::iextp::v1_66::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(1));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// price_test_message -> deep:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: deep_short_sale_price_test_triggered)
inline iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message to_deep_short_sale_price_test_triggered(const ipc_ns::price_test_message& m) {
    iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(1));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>('A'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// price_test_message -> deep:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: deep_short_sale_price_test_continued)
inline iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message to_deep_short_sale_price_test_continued(const ipc_ns::price_test_message& m) {
    iex::iexequities::deep::iextp::v1_08::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(1));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// price_test_message -> deepplus:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_short_sale_price_test_triggered)
inline iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message to_deepplus_short_sale_price_test_triggered(const ipc_ns::price_test_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(1));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>('A'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// price_test_message -> deepplus:short_sale_price_test_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_short_sale_price_test_continued)
inline iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message to_deepplus_short_sale_price_test_continued(const ipc_ns::price_test_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(1));
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_operational_halt_spin)
inline iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message to_deepplus_operational_halt_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.operational_halt_status.get().value())>>(listed.listing_stateoperationalhalt(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_stateoperationalhalt(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:trading_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_trading_status_spin)
inline iex::iexequities::deepplus::iextp::v1_05::trading_status_message to_deepplus_trading_status_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deepplus::iextp::v1_05::trading_status_message out{};
    out.fields.trading_status.set(static_cast<std::remove_cvref_t<decltype(out.fields.trading_status.get().value())>>(listed.listing_statehalted(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_statehalted(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:retail_liquidity_indicator_message  (IexEquities.Ipc.Transforms.xml: deepplus_retail_liquidity_spin)
inline iex::iexequities::deepplus::iextp::v1_05::retail_liquidity_indicator_message to_deepplus_retail_liquidity_spin(const ipc_ns::phase_announced_message& m, const Listed& listed) {
    iex::iexequities::deepplus::iextp::v1_05::retail_liquidity_indicator_message out{};
    out.fields.retail_liquidity_indicator.set(static_cast<std::remove_cvref_t<decltype(out.fields.retail_liquidity_indicator.get().value())>>(listed.listing_stateretailliquidity(m.symbol.get_trimmed().value()).empty() ? ' ' : listed.listing_stateretailliquidity(m.symbol.get_trimmed().value()).front()));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:trading_status_message  (IexEquities.Ipc.Transforms.xml: tops_trading_status)
inline iex::iexequities::tops::iextp::v1_66::trading_status_message to_tops_trading_status(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::trading_status_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>(static_cast<char>(m.announcement.get().value())));
    out.fields.reason.set(m.reason.get().value());
    return out;
}

// phase_announced_message -> deep:trading_status_message  (IexEquities.Ipc.Transforms.xml: deep_trading_status)
inline iex::iexequities::deep::iextp::v1_08::trading_status_message to_deep_trading_status(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::trading_status_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>(static_cast<char>(m.announcement.get().value())));
    out.fields.reason.set(m.reason.get().value());
    return out;
}

// phase_announced_message -> deepplus:trading_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_trading_status)
inline iex::iexequities::deepplus::iextp::v1_05::trading_status_message to_deepplus_trading_status(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::trading_status_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>(static_cast<char>(m.announcement.get().value())));
    out.fields.reason.set(m.reason.get().value());
    return out;
}

// phase_announced_message -> tops:trading_status_message  (IexEquities.Ipc.Transforms.xml: tops_trading_status_accepting)
inline iex::iexequities::tops::iextp::v1_66::trading_status_message to_tops_trading_status_accepting(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::trading_status_message out{};
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.reason.set(m.reason.get().value());
    return out;
}

// phase_announced_message -> deep:trading_status_message  (IexEquities.Ipc.Transforms.xml: deep_trading_status_accepting)
inline iex::iexequities::deep::iextp::v1_08::trading_status_message to_deep_trading_status_accepting(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::trading_status_message out{};
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.reason.set(m.reason.get().value());
    return out;
}

// phase_announced_message -> deepplus:trading_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_trading_status_accepting)
inline iex::iexequities::deepplus::iextp::v1_05::trading_status_message to_deepplus_trading_status_accepting(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::trading_status_message out{};
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.reason.set(m.reason.get().value());
    return out;
}

// phase_announced_message -> tops:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: tops_operational_halt)
inline iex::iexequities::tops::iextp::v1_66::operational_halt_status_message to_tops_operational_halt(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> tops:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: tops_operational_halt_lifted)
inline iex::iexequities::tops::iextp::v1_66::operational_halt_status_message to_tops_operational_halt_lifted(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::tops::iextp::v1_66::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('N'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: deep_operational_halt)
inline iex::iexequities::deep::iextp::v1_08::operational_halt_status_message to_deep_operational_halt(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deep:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: deep_operational_halt_lifted)
inline iex::iexequities::deep::iextp::v1_08::operational_halt_status_message to_deep_operational_halt_lifted(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deep::iextp::v1_08::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('N'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_operational_halt)
inline iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message to_deepplus_operational_halt(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// phase_announced_message -> deepplus:operational_halt_status_message  (IexEquities.Ipc.Transforms.xml: deepplus_operational_halt_lifted)
inline iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message to_deepplus_operational_halt_lifted(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('N'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// imbalance_indicated_message -> tops:auction_information_message  (IexEquities.Ipc.Transforms.xml: tops_auction_information)
inline iex::iexequities::tops::iextp::v1_66::auction_information_message to_tops_auction_information(const ipc_ns::imbalance_indicated_message& m) {
    iex::iexequities::tops::iextp::v1_66::auction_information_message out{};
    out.fields.extension_number.set(static_cast<value_of<decltype(out.fields.extension_number)>>(0));
    out.fields.scheduled_auction_time.set(static_cast<value_of<decltype(out.fields.scheduled_auction_time)>>(0));
    out.fields.collar_reference_price.set(static_cast<value_of<decltype(out.fields.collar_reference_price)>>(0));
    out.fields.lower_auction_collar.set(static_cast<value_of<decltype(out.fields.lower_auction_collar)>>(0));
    out.fields.upper_auction_collar.set(static_cast<value_of<decltype(out.fields.upper_auction_collar)>>(0));
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>([](char value) { switch (value) { case 'I': return 'H'; default: return value; } }(static_cast<char>(m.cross.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.paired_shares.set(static_cast<value_of<decltype(out.fields.paired_shares)>>(m.paired_quantity.get().value()));
    out.fields.reference_price.set(m.price.get().value());
    out.fields.indicative_clearing_price.set(m.price.get().value());
    out.fields.imbalance_shares.set(static_cast<value_of<decltype(out.fields.imbalance_shares)>>(m.imbalance_quantity.get().value()));
    out.fields.imbalance_side.set(static_cast<value_of<decltype(out.fields.imbalance_side)>>([](char value) { switch (value) { case 'O': return 'N'; default: return value; } }(static_cast<char>(m.imbalance_direction.get().value()))));
    out.fields.auction_book_clearing_price.set(m.price.get().value());
    return out;
}

// imbalance_indicated_message -> tops:auction_information_message  (IexEquities.Ipc.Transforms.xml: tops_volatility_auction_information)
inline iex::iexequities::tops::iextp::v1_66::auction_information_message to_tops_volatility_auction_information(const ipc_ns::imbalance_indicated_message& m) {
    iex::iexequities::tops::iextp::v1_66::auction_information_message out{};
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>('V'));
    out.fields.scheduled_auction_time.set(static_cast<value_of<decltype(out.fields.scheduled_auction_time)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.paired_shares.set(static_cast<value_of<decltype(out.fields.paired_shares)>>(m.paired_quantity.get().value()));
    out.fields.reference_price.set(m.price.get().value());
    out.fields.indicative_clearing_price.set(m.price.get().value());
    out.fields.imbalance_shares.set(static_cast<value_of<decltype(out.fields.imbalance_shares)>>(m.imbalance_quantity.get().value()));
    out.fields.imbalance_side.set(static_cast<value_of<decltype(out.fields.imbalance_side)>>([](char value) { switch (value) { case 'O': return 'N'; default: return value; } }(static_cast<char>(m.imbalance_direction.get().value()))));
    out.fields.extension_number.set(static_cast<value_of<decltype(out.fields.extension_number)>>(m.collar_extension.get().value()));
    out.fields.auction_book_clearing_price.set(m.price.get().value());
    out.fields.collar_reference_price.set(m.collar_reference.get().value());
    out.fields.lower_auction_collar.set(m.collar_lower.get().value());
    out.fields.upper_auction_collar.set(m.collar_upper.get().value());
    return out;
}

// imbalance_indicated_message -> deep:auction_information_message  (IexEquities.Ipc.Transforms.xml: deep_auction_information)
inline iex::iexequities::deep::iextp::v1_08::auction_information_message to_deep_auction_information(const ipc_ns::imbalance_indicated_message& m) {
    iex::iexequities::deep::iextp::v1_08::auction_information_message out{};
    out.fields.extension_number.set(static_cast<value_of<decltype(out.fields.extension_number)>>(0));
    out.fields.scheduled_auction_time.set(static_cast<value_of<decltype(out.fields.scheduled_auction_time)>>(0));
    out.fields.collar_reference_price.set(static_cast<value_of<decltype(out.fields.collar_reference_price)>>(0));
    out.fields.lower_auction_collar.set(static_cast<value_of<decltype(out.fields.lower_auction_collar)>>(0));
    out.fields.upper_auction_collar.set(static_cast<value_of<decltype(out.fields.upper_auction_collar)>>(0));
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>([](char value) { switch (value) { case 'I': return 'H'; default: return value; } }(static_cast<char>(m.cross.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.paired_shares.set(static_cast<value_of<decltype(out.fields.paired_shares)>>(m.paired_quantity.get().value()));
    out.fields.reference_price.set(m.price.get().value());
    out.fields.indicative_clearing_price.set(m.price.get().value());
    out.fields.imbalance_shares.set(static_cast<value_of<decltype(out.fields.imbalance_shares)>>(m.imbalance_quantity.get().value()));
    out.fields.imbalance_side.set(static_cast<value_of<decltype(out.fields.imbalance_side)>>([](char value) { switch (value) { case 'O': return 'N'; default: return value; } }(static_cast<char>(m.imbalance_direction.get().value()))));
    out.fields.auction_book_clearing_price.set(m.price.get().value());
    return out;
}

// imbalance_indicated_message -> deep:auction_information_message  (IexEquities.Ipc.Transforms.xml: deep_volatility_auction_information)
inline iex::iexequities::deep::iextp::v1_08::auction_information_message to_deep_volatility_auction_information(const ipc_ns::imbalance_indicated_message& m) {
    iex::iexequities::deep::iextp::v1_08::auction_information_message out{};
    out.fields.auction_type.set(static_cast<value_of<decltype(out.fields.auction_type)>>('V'));
    out.fields.scheduled_auction_time.set(static_cast<value_of<decltype(out.fields.scheduled_auction_time)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.paired_shares.set(static_cast<value_of<decltype(out.fields.paired_shares)>>(m.paired_quantity.get().value()));
    out.fields.reference_price.set(m.price.get().value());
    out.fields.indicative_clearing_price.set(m.price.get().value());
    out.fields.imbalance_shares.set(static_cast<value_of<decltype(out.fields.imbalance_shares)>>(m.imbalance_quantity.get().value()));
    out.fields.imbalance_side.set(static_cast<value_of<decltype(out.fields.imbalance_side)>>([](char value) { switch (value) { case 'O': return 'N'; default: return value; } }(static_cast<char>(m.imbalance_direction.get().value()))));
    out.fields.extension_number.set(static_cast<value_of<decltype(out.fields.extension_number)>>(m.collar_extension.get().value()));
    out.fields.auction_book_clearing_price.set(m.price.get().value());
    out.fields.collar_reference_price.set(m.collar_reference.get().value());
    out.fields.lower_auction_collar.set(m.collar_lower.get().value());
    out.fields.upper_auction_collar.set(m.collar_upper.get().value());
    return out;
}

// cross_completed_message -> tops:official_price_message  (IexEquities.Ipc.Transforms.xml: tops_official_opening_price)
inline iex::iexequities::tops::iextp::v1_66::official_price_message to_tops_official_opening_price(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::tops::iextp::v1_66::official_price_message out{};
    out.fields.price_type.set(static_cast<value_of<decltype(out.fields.price_type)>>('Q'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.official_price.set(m.price.get().value());
    return out;
}

// cross_completed_message -> tops:official_price_message  (IexEquities.Ipc.Transforms.xml: tops_official_closing_price)
inline iex::iexequities::tops::iextp::v1_66::official_price_message to_tops_official_closing_price(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::tops::iextp::v1_66::official_price_message out{};
    out.fields.price_type.set(static_cast<value_of<decltype(out.fields.price_type)>>('M'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.official_price.set(m.price.get().value());
    return out;
}

// cross_completed_message -> deep:official_price_message  (IexEquities.Ipc.Transforms.xml: deep_official_opening_price)
inline iex::iexequities::deep::iextp::v1_08::official_price_message to_deep_official_opening_price(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::deep::iextp::v1_08::official_price_message out{};
    out.fields.price_type.set(static_cast<value_of<decltype(out.fields.price_type)>>('Q'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.official_price.set(m.price.get().value());
    return out;
}

// cross_completed_message -> deep:official_price_message  (IexEquities.Ipc.Transforms.xml: deep_official_closing_price)
inline iex::iexequities::deep::iextp::v1_08::official_price_message to_deep_official_closing_price(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::deep::iextp::v1_08::official_price_message out{};
    out.fields.price_type.set(static_cast<value_of<decltype(out.fields.price_type)>>('M'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.official_price.set(m.price.get().value());
    return out;
}

// cross_completed_message -> deep:security_event_message  (IexEquities.Ipc.Transforms.xml: deep_opening_process_complete)
inline iex::iexequities::deep::iextp::v1_08::security_event_message to_deep_opening_process_complete(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::deep::iextp::v1_08::security_event_message out{};
    out.fields.security_event.set(static_cast<value_of<decltype(out.fields.security_event)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// cross_completed_message -> deep:security_event_message  (IexEquities.Ipc.Transforms.xml: deep_closing_process_complete)
inline iex::iexequities::deep::iextp::v1_08::security_event_message to_deep_closing_process_complete(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::deep::iextp::v1_08::security_event_message out{};
    out.fields.security_event.set(static_cast<value_of<decltype(out.fields.security_event)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// cross_completed_message -> deepplus:security_event_message  (IexEquities.Ipc.Transforms.xml: deepplus_opening_process_complete)
inline iex::iexequities::deepplus::iextp::v1_05::security_event_message to_deepplus_opening_process_complete(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::security_event_message out{};
    out.fields.security_event.set(static_cast<value_of<decltype(out.fields.security_event)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

// cross_completed_message -> deepplus:security_event_message  (IexEquities.Ipc.Transforms.xml: deepplus_closing_process_complete)
inline iex::iexequities::deepplus::iextp::v1_05::security_event_message to_deepplus_closing_process_complete(const ipc_ns::cross_completed_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::security_event_message out{};
    out.fields.security_event.set(static_cast<value_of<decltype(out.fields.security_event)>>('C'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    return out;
}

}
