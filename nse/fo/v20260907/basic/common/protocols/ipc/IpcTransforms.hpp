#pragma once

#include "protocols/marketdata/mtbt/messages/application/NewOrderMessage.hpp"
#include "protocols/marketdata/mtbt/messages/application/OrderModificationMessage.hpp"
#include "protocols/marketdata/mtbt/messages/application/OrderCancellationMessage.hpp"
#include "protocols/marketdata/mtbt/messages/application/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderAcceptedMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include <type_traits>
#include <utility>
#include <chrono>
#include <cstdint>

namespace sim {

namespace ipc_ns = nseindia::nsefo::basicmatchingengine::ipc::v2026_basic;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// Nanoseconds since the Unix epoch as nanoseconds since the Dos epoch, the first of January
// 1980, read on the wall clock of a time zone.
inline std::uint64_t nanoseconds_since_dos_epoch(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    using namespace std::chrono;
    constexpr auto epoch = sys_days{ January / 1 / 1980 }.time_since_epoch();
    const auto instant = sys_time<nanoseconds>{ nanoseconds{ unix_nanoseconds } };
    const auto local = zone->to_local(instant);
    return static_cast<std::uint64_t>((local.time_since_epoch() - duration_cast<nanoseconds>(epoch)).count());
}

// Nanoseconds since the Unix epoch as nanoseconds since midnight in a time zone.
inline std::uint64_t nanoseconds_since_midnight(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    const auto local = zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ unix_nanoseconds } });
    return static_cast<std::uint64_t>((local - std::chrono::floor<std::chrono::days>(local)).count());
}

// The Asia/Kolkata time zone a timestamp is counted in.
inline const std::chrono::time_zone* kolkata() {
    static const auto* zone = std::chrono::locate_zone("Asia/Kolkata");
    return zone;
}

// order_accepted_message -> mtbt:new_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_new_order)
inline nseindia::nsefo::mtbt::tbt::v7_1::new_order_message to_mtbt_new_order(const ipc_ns::order_accepted_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::new_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_replaced_message -> mtbt:order_modification_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_order_modification)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_modification_message to_mtbt_order_modification(const ipc_ns::order_replaced_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_modification_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.replacement_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_replaced_message -> mtbt:order_modification_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_order_modification_market)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_modification_message to_mtbt_order_modification_market(const ipc_ns::order_replaced_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_modification_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.replacement_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_canceled_message -> mtbt:order_cancellation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_order_cancellation)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message to_mtbt_order_cancellation(const ipc_ns::order_canceled_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_eliminated_message -> mtbt:order_cancellation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_order_elimination)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message to_mtbt_order_elimination(const ipc_ns::order_eliminated_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_eliminated_message -> mtbt:order_cancellation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_order_elimination_market)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message to_mtbt_order_elimination_market(const ipc_ns::order_eliminated_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// trade_message -> mtbt:trade_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_trade_buy_aggressor)
inline nseindia::nsefo::mtbt::tbt::v7_1::trade_message to_mtbt_trade_buy_aggressor(const ipc_ns::trade_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::trade_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.buy_order_id.set(static_cast<double>(m.aggressor_order_id.get().value()));
    out.fields.sell_order_id.set(static_cast<double>(m.resting_order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.trade_price.set(static_cast<value_of<decltype(out.fields.trade_price)>>(m.price.get().value()));
    out.fields.trade_quantity.set(static_cast<value_of<decltype(out.fields.trade_quantity)>>(m.quantity.get().value()));
    return out;
}

// trade_message -> mtbt:trade_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: mtbt_trade_sell_aggressor)
inline nseindia::nsefo::mtbt::tbt::v7_1::trade_message to_mtbt_trade_sell_aggressor(const ipc_ns::trade_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::trade_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.buy_order_id.set(static_cast<double>(m.resting_order_id.get().value()));
    out.fields.sell_order_id.set(static_cast<double>(m.aggressor_order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.trade_price.set(static_cast<value_of<decltype(out.fields.trade_price)>>(m.price.get().value()));
    out.fields.trade_quantity.set(static_cast<value_of<decltype(out.fields.trade_quantity)>>(m.quantity.get().value()));
    return out;
}

}
