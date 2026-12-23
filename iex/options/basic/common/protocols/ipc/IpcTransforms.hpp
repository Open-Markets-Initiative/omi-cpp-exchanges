#pragma once

#include "protocols/marketdata/deep/messages/application/SymbolMappingMessage.hpp"
#include "protocols/marketdata/deep/messages/application/TradingStatusMessage.hpp"
#include "protocols/marketdata/deep/messages/application/AddOrderNonCustomerMessage.hpp"
#include "protocols/marketdata/deep/messages/application/DeleteOrderMessage.hpp"
#include "protocols/marketdata/deep/messages/application/OrderExecutionMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "../marketdata/deep/book/Book.hpp"
#include <type_traits>
#include <utility>
#include <string_view>
#include <cstdint>
#include <span>

namespace sim {

namespace ipc_ns = iex::iexoptions::basicmatchingengine::ipc::v2026;

// Each instrument's TradingRing, as its listing states it.
inline std::int64_t listing_tradingring_number(std::uint32_t instrument) {
    if (instrument == 101) return std::int64_t{11};
    if (instrument == 102) return std::int64_t{11};
    return {};
}

// Each instrument's ClosingOnly, as its listing states it.
inline std::int64_t listing_closingonly_number(std::uint32_t instrument) {
    if (instrument == 101) return std::int64_t{0};
    if (instrument == 102) return std::int64_t{0};
    return {};
}

// Each instrument's UnderlyingId, as its listing states it.
inline std::int64_t listing_underlyingid_number(std::uint32_t instrument) {
    if (instrument == 101) return std::int64_t{1};
    if (instrument == 102) return std::int64_t{1};
    return {};
}

// Each instrument's MaturityDate, as its listing states it.
inline std::string_view listing_maturitydate(std::uint32_t instrument) {
    if (instrument == 101) return "20270115";
    if (instrument == 102) return "20270115";
    return {};
}

// Each instrument's OptionType, as its listing states it.
inline std::int64_t listing_optiontype_number(std::uint32_t instrument) {
    if (instrument == 101) return std::int64_t{1};
    if (instrument == 102) return std::int64_t{0};
    return {};
}

// Each instrument's Option/Strike, as its listing states it.
inline std::int64_t listing_optionstrike_number(std::uint32_t instrument) {
    if (instrument == 101) return std::int64_t{25000000000};
    if (instrument == 102) return std::int64_t{25000000000};
    return {};
}

// Each instrument's OrpEnablement, as its listing states it.
inline std::int64_t listing_orpenablement_number(std::uint32_t instrument) {
    if (instrument == 101) return std::int64_t{1};
    if (instrument == 102) return std::int64_t{1};
    return {};
}

// Each instrument's symbol, by the number the Ipc names it by, as the venue lists it.
inline std::string_view listed_symbol(std::uint32_t instrument) {
    if (instrument == 101) return "AAPL  270115C00250000";
    if (instrument == 102) return "AAPL  270115P00250000";
    return {};
}

// One tick of a tick table: the table, its size, and the price (or quantity) it starts at.
struct Tick { std::int64_t table; std::int64_t size; std::int64_t start; };


// The instruments the venue lists, in the order it declares them.
inline constexpr std::uint32_t listed_instruments[] = { 101, 102 };

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// phase_announced_message -> deep:symbol_mapping_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_symbol_mapping)
inline iex::iexoptions::marketdata::sbe::v1_04::symbol_mapping_message to_deep_symbol_mapping(const ipc_ns::phase_announced_message& m, std::uint32_t instrument) {
    iex::iexoptions::marketdata::sbe::v1_04::symbol_mapping_message out{};
    out.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.instrument_id.get().value())>>(instrument));
    out.fields.osi_symbol.set(listed_symbol(instrument));
    out.fields.trading_ring.set(static_cast<std::remove_cvref_t<decltype(out.fields.trading_ring.get().value())>>(listing_tradingring_number(instrument)));
    out.fields.closing_only_series.set(static_cast<std::remove_cvref_t<decltype(out.fields.closing_only_series.get().value())>>(listing_closingonly_number(instrument)));
    out.fields.underlying_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.underlying_id.get().value())>>(listing_underlyingid_number(instrument)));
    out.fields.maturity_date.set(listing_maturitydate(instrument));
    out.fields.option_type.set(static_cast<std::remove_cvref_t<decltype(out.fields.option_type.get().value())>>(listing_optiontype_number(instrument)));
    out.fields.strike_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.strike_price.get().value())>>(listing_optionstrike_number(instrument)));
    out.fields.orp_enablement.set(static_cast<std::remove_cvref_t<decltype(out.fields.orp_enablement.get().value())>>(listing_orpenablement_number(instrument)));
    out.fields.time.set(m.timestamp.get().value());
    return out;
}

// phase_announced_message -> deep:trading_status_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_trading_status)
inline iex::iexoptions::marketdata::sbe::v1_04::trading_status_message to_deep_trading_status(const ipc_ns::phase_announced_message& m, std::uint32_t instrument) {
    iex::iexoptions::marketdata::sbe::v1_04::trading_status_message out{};
    out.fields.instrument_id.set(static_cast<std::remove_cvref_t<decltype(out.fields.instrument_id.get().value())>>(instrument));
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>(3));
    out.fields.time.set(m.timestamp.get().value());
    return out;
}

// order_rested_message -> deep:add_order_non_customer_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_add_order)
inline iex::iexoptions::marketdata::sbe::v1_04::add_order_non_customer_message to_deep_add_order(const ipc_ns::order_rested_message& m) {
    iex::iexoptions::marketdata::sbe::v1_04::add_order_non_customer_message out{};
    out.fields.time.set(m.timestamp.get().value());
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 'B': return 1; case 'S': return 2; default: return 1; } }(m.side.get().value())));
    out.fields.price.set(m.price.get().value());
    out.fields.contracts.set(m.quantity.get().value());
    return out;
}

// trade_message -> deep:delete_order_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_replaced_traded)
inline iex::iexoptions::marketdata::sbe::v1_04::delete_order_message to_deep_replaced_traded(const ipc_ns::trade_message& m) {
    iex::iexoptions::marketdata::sbe::v1_04::delete_order_message out{};
    out.fields.time.set(m.timestamp.get().value());
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.order_id.set(m.replaced_order_id.get().value());
    return out;
}

// trade_message -> deep:order_execution_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_order_execution)
inline iex::iexoptions::marketdata::sbe::v1_04::order_execution_message to_deep_order_execution(const ipc_ns::trade_message& m, const sim::deep::book::OrderExecuteReport& booked) {
    iex::iexoptions::marketdata::sbe::v1_04::order_execution_message out{};
    out.fields.remaining_contracts.set(static_cast<value_of<decltype(out.fields.remaining_contracts)>>(booked.order_remaining));
    out.fields.time.set(m.timestamp.get().value());
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.order_id.set(m.resting_order_id.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.executed_contracts.set(m.quantity.get().value());
    return out;
}

// order_canceled_message -> deep:delete_order_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_delete_order)
inline iex::iexoptions::marketdata::sbe::v1_04::delete_order_message to_deep_delete_order(const ipc_ns::order_canceled_message& m) {
    iex::iexoptions::marketdata::sbe::v1_04::delete_order_message out{};
    out.fields.time.set(m.timestamp.get().value());
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> deep:delete_order_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_replaced_delete)
inline iex::iexoptions::marketdata::sbe::v1_04::delete_order_message to_deep_replaced_delete(const ipc_ns::order_replaced_message& m) {
    iex::iexoptions::marketdata::sbe::v1_04::delete_order_message out{};
    out.fields.time.set(m.timestamp.get().value());
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.order_id.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> deep:add_order_non_customer_message  (IexOptions.Basic.Ipc.Transforms.xml: deep_replaced_add)
inline iex::iexoptions::marketdata::sbe::v1_04::add_order_non_customer_message to_deep_replaced_add(const ipc_ns::order_replaced_message& m) {
    iex::iexoptions::marketdata::sbe::v1_04::add_order_non_customer_message out{};
    out.fields.time.set(m.timestamp.get().value());
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.order_id.set(m.replacement_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 'B': return 1; case 'S': return 2; default: return 1; } }(m.side.get().value())));
    out.fields.price.set(m.price.get().value());
    out.fields.contracts.set(m.quantity.get().value());
    return out;
}

}
