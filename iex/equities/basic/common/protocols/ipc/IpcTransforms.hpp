#pragma once

#include "protocols/marketdata/deepplus/messages/application/SystemEventMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/SecurityDirectoryMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/ShortSalePriceTestStatusMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/OperationalHaltStatusMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/TradingStatusMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/RetailLiquidityIndicatorMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/AddOrderMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/OrderDeleteMessage.hpp"
#include "protocols/marketdata/deepplus/messages/application/OrderExecutedMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include <type_traits>
#include <utility>
#include <string_view>
#include <cstdint>
#include <span>

namespace sim {

namespace ipc_ns = iex::iexequities::basicmatchingengine::ipc::v2026;

// Each instrument's Flags, as its listing states it.
inline std::int64_t listing_flags_number(std::string_view instrument) {
    if (instrument == "ZIEXT") return std::int64_t{128};
    return {};
}

// Each instrument's Rules/RoundLot, as its listing states it.
inline std::int64_t listing_rulesroundlot_number(std::string_view instrument) {
    if (instrument == "ZIEXT") return std::int64_t{100};
    return {};
}

// Each instrument's reference price, as the venue declares it.
inline std::int64_t listing_reference_number(std::string_view instrument) {
    if (instrument == "ZIEXT") return std::int64_t{10000};
    return {};
}

// Each instrument's LuldTier, as its listing states it.
inline std::int64_t listing_luldtier_number(std::string_view instrument) {
    if (instrument == "ZIEXT") return std::int64_t{2};
    return {};
}

// One tick of a tick table: the table, its size, and the price (or quantity) it starts at.
struct Tick { std::int64_t table; std::int64_t size; std::int64_t start; };


// The instruments the venue lists, in the order it declares them.
inline constexpr std::string_view listed_instruments[] = { "ZIEXT" };

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// phase_announced_message -> deepplus:system_event_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_start_of_messages)
inline iex::iexequities::deepplus::iextp::v1_05::system_event_message to_deepplus_start_of_messages(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('O'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:security_directory_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_security_directory)
inline iex::iexequities::deepplus::iextp::v1_05::security_directory_message to_deepplus_security_directory(const ipc_ns::phase_announced_message& m, std::string_view instrument) {
    iex::iexequities::deepplus::iextp::v1_05::security_directory_message out{};
    out.fields.security_directory_flags.set(static_cast<std::remove_cvref_t<decltype(out.fields.security_directory_flags.get().value())>>(listing_flags_number(instrument)));
    out.fields.symbol.set(instrument);
    out.fields.round_lot_size.set(static_cast<std::remove_cvref_t<decltype(out.fields.round_lot_size.get().value())>>(listing_rulesroundlot_number(instrument)));
    out.fields.adjusted_poc_price.set(static_cast<std::remove_cvref_t<decltype(out.fields.adjusted_poc_price.get().value())>>(listing_reference_number(instrument)));
    out.fields.luld_tier.set(static_cast<std::remove_cvref_t<decltype(out.fields.luld_tier.get().value())>>(listing_luldtier_number(instrument)));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:short_sale_price_test_status_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_short_sale_price_test_spin)
inline iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message to_deepplus_short_sale_price_test_spin(const ipc_ns::phase_announced_message& m, std::string_view instrument) {
    iex::iexequities::deepplus::iextp::v1_05::short_sale_price_test_status_message out{};
    out.fields.short_sale_price_test_status.set(static_cast<value_of<decltype(out.fields.short_sale_price_test_status)>>(0));
    out.fields.symbol.set(instrument);
    out.fields.detail.set(static_cast<value_of<decltype(out.fields.detail)>>(' '));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:operational_halt_status_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_operational_halt_spin)
inline iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message to_deepplus_operational_halt_spin(const ipc_ns::phase_announced_message& m, std::string_view instrument) {
    iex::iexequities::deepplus::iextp::v1_05::operational_halt_status_message out{};
    out.fields.operational_halt_status.set(static_cast<value_of<decltype(out.fields.operational_halt_status)>>('N'));
    out.fields.symbol.set(instrument);
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:trading_status_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_trading_status)
inline iex::iexequities::deepplus::iextp::v1_05::trading_status_message to_deepplus_trading_status(const ipc_ns::phase_announced_message& m, std::string_view instrument) {
    iex::iexequities::deepplus::iextp::v1_05::trading_status_message out{};
    out.fields.trading_status.set(static_cast<value_of<decltype(out.fields.trading_status)>>('T'));
    out.fields.symbol.set(instrument);
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:retail_liquidity_indicator_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_retail_liquidity_spin)
inline iex::iexequities::deepplus::iextp::v1_05::retail_liquidity_indicator_message to_deepplus_retail_liquidity_spin(const ipc_ns::phase_announced_message& m, std::string_view instrument) {
    iex::iexequities::deepplus::iextp::v1_05::retail_liquidity_indicator_message out{};
    out.fields.retail_liquidity_indicator.set(static_cast<value_of<decltype(out.fields.retail_liquidity_indicator)>>(' '));
    out.fields.symbol.set(instrument);
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:system_event_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_start_of_system_hours)
inline iex::iexequities::deepplus::iextp::v1_05::system_event_message to_deepplus_start_of_system_hours(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('S'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// phase_announced_message -> deepplus:system_event_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_start_of_market_hours)
inline iex::iexequities::deepplus::iextp::v1_05::system_event_message to_deepplus_start_of_market_hours(const ipc_ns::phase_announced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('R'));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    return out;
}

// order_rested_message -> deepplus:add_order_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_add_order)
inline iex::iexequities::deepplus::iextp::v1_05::add_order_message to_deepplus_add_order(const ipc_ns::order_rested_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::add_order_message out{};
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](char value) { switch (value) { case 'B': return '8'; case 'S': return '5'; default: return value; } }(static_cast<char>(m.side.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(m.order_id.get().value()));
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    return out;
}

// trade_message -> deepplus:order_delete_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_replaced_traded)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_replaced_traded(const ipc_ns::trade_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.order_id_reference.set(static_cast<value_of<decltype(out.fields.order_id_reference)>>(m.replaced_order_id.get().value()));
    return out;
}

// trade_message -> deepplus:order_executed_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_order_executed)
inline iex::iexequities::deepplus::iextp::v1_05::order_executed_message to_deepplus_order_executed(const ipc_ns::trade_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::order_executed_message out{};
    out.fields.sale_condition_flags.set(static_cast<value_of<decltype(out.fields.sale_condition_flags)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.order_id_reference.set(static_cast<value_of<decltype(out.fields.order_id_reference)>>(m.resting_order_id.get().value()));
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    out.fields.trade_id.set(m.execution_id.get().value());
    return out;
}

// order_canceled_message -> deepplus:order_delete_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_order_delete)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_order_delete(const ipc_ns::order_canceled_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.order_id_reference.set(static_cast<value_of<decltype(out.fields.order_id_reference)>>(m.order_id.get().value()));
    return out;
}

// order_replaced_message -> deepplus:order_delete_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_replaced_delete)
inline iex::iexequities::deepplus::iextp::v1_05::order_delete_message to_deepplus_replaced_delete(const ipc_ns::order_replaced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::order_delete_message out{};
    out.fields.reserved_1.set(std::span<const std::uint8_t>(std::array<std::uint8_t, 1>{ 0x20 }));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.order_id_reference.set(static_cast<value_of<decltype(out.fields.order_id_reference)>>(m.order_id.get().value()));
    return out;
}

// order_replaced_message -> deepplus:add_order_message  (IexEquities.Basic.Ipc.Transforms.xml: deepplus_replaced_add)
inline iex::iexequities::deepplus::iextp::v1_05::add_order_message to_deepplus_replaced_add(const ipc_ns::order_replaced_message& m) {
    iex::iexequities::deepplus::iextp::v1_05::add_order_message out{};
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](char value) { switch (value) { case 'B': return '8'; case 'S': return '5'; default: return value; } }(static_cast<char>(m.side.get().value()))));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(m.timestamp.get().value()));
    out.fields.symbol.set(m.symbol.get().value());
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(m.replacement_id.get().value()));
    out.fields.size.set(m.quantity.get().value());
    out.fields.price.set(m.price.get().value());
    return out;
}

}
