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
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReducedMessage.hpp"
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
        fact.rulesroundlot = static_cast<std::int64_t>(m.round_lot.get().value());
        fact.numberprefix = static_cast<std::int64_t>(m.number_prefix.get().value());
    }

    // The instrument's Rules/RoundLot, as the store said it.
    std::int64_t listing_rulesroundlot_number(std::string_view instrument) const {
        const auto* fact = find(instrument);
        return fact != nullptr ? std::int64_t{fact->rulesroundlot} : std::int64_t{};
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
        std::int64_t rulesroundlot = 0;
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

}
