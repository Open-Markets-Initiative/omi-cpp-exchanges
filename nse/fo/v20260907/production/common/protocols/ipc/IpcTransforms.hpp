#pragma once

#include "external/mtbt-tbt/v7.1/messages/application/NewOrderMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/OrderCancellationMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/OrderModificationMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/TradeMessage.hpp"
#include "external/mtbt-tbt/v7.1/messages/application/TradeCancelMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderPublishedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeBrokenMessage.hpp"
#include <type_traits>
#include <utility>
#include <chrono>
#include <cstdint>

namespace sim {

namespace ipc_ns = nseindia::nsefo::matchingengine::ipc::v2026_session;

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

// order_published_message -> mtbt:new_order_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_new_order)
inline nseindia::nsefo::mtbt::tbt::v7_1::new_order_message to_mtbt_new_order(const ipc_ns::order_published_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::new_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_canceled_message -> mtbt:order_cancellation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_cancellation)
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

// order_canceled_message -> mtbt:order_cancellation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_cancellation_market)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message to_mtbt_order_cancellation_market(const ipc_ns::order_canceled_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(m.quantity.get().value()));
    return out;
}

// order_eliminated_message -> mtbt:order_cancellation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_elimination)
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

// order_eliminated_message -> mtbt:order_cancellation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_elimination_market)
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

// order_replaced_message -> mtbt:order_modification_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_modification)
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

// order_replaced_message -> mtbt:order_modification_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_modification_market)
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

// order_replaced_message -> mtbt:order_cancellation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_order_withheld)
inline nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message to_mtbt_order_withheld(const ipc_ns::order_replaced_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::order_cancellation_message out{};
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(0));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.order_id.set(static_cast<double>(m.replacement_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>(static_cast<char>(m.side.get().value())));
    return out;
}

// trade_message -> mtbt:trade_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_trade_buy_aggressor)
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

// trade_message -> mtbt:trade_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_trade_sell_aggressor)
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

// trade_message -> mtbt:trade_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_trade_pre_open)
inline nseindia::nsefo::mtbt::tbt::v7_1::trade_message to_mtbt_trade_pre_open(const ipc_ns::trade_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::trade_message out{};
    out.fields.buy_order_id.set(static_cast<value_of<decltype(out.fields.buy_order_id)>>(0));
    out.fields.sell_order_id.set(static_cast<value_of<decltype(out.fields.sell_order_id)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.token.set(m.token.get().value());
    out.fields.trade_price.set(static_cast<value_of<decltype(out.fields.trade_price)>>(m.price.get().value()));
    out.fields.trade_quantity.set(static_cast<value_of<decltype(out.fields.trade_quantity)>>(m.quantity.get().value()));
    return out;
}

// trade_broken_message -> mtbt:trade_cancel_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_trade_cancel_buy_aggressor)
inline nseindia::nsefo::mtbt::tbt::v7_1::trade_cancel_message to_mtbt_trade_cancel_buy_aggressor(const ipc_ns::trade_broken_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::trade_cancel_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.buy_order_id.set(static_cast<double>(m.aggressor_order_id.get().value()));
    out.fields.sell_order_id.set(static_cast<double>(m.resting_order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.trade_price.set(static_cast<value_of<decltype(out.fields.trade_price)>>(m.price.get().value()));
    out.fields.trade_quantity.set(static_cast<value_of<decltype(out.fields.trade_quantity)>>(m.quantity.get().value()));
    return out;
}

// trade_broken_message -> mtbt:trade_cancel_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_trade_cancel_sell_aggressor)
inline nseindia::nsefo::mtbt::tbt::v7_1::trade_cancel_message to_mtbt_trade_cancel_sell_aggressor(const ipc_ns::trade_broken_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::trade_cancel_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.buy_order_id.set(static_cast<double>(m.resting_order_id.get().value()));
    out.fields.sell_order_id.set(static_cast<double>(m.aggressor_order_id.get().value()));
    out.fields.token.set(m.token.get().value());
    out.fields.trade_price.set(static_cast<value_of<decltype(out.fields.trade_price)>>(m.price.get().value()));
    out.fields.trade_quantity.set(static_cast<value_of<decltype(out.fields.trade_quantity)>>(m.quantity.get().value()));
    return out;
}

// trade_broken_message -> mtbt:trade_cancel_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: mtbt_trade_cancel_pre_open)
inline nseindia::nsefo::mtbt::tbt::v7_1::trade_cancel_message to_mtbt_trade_cancel_pre_open(const ipc_ns::trade_broken_message& m) {
    nseindia::nsefo::mtbt::tbt::v7_1::trade_cancel_message out{};
    out.fields.buy_order_id.set(static_cast<value_of<decltype(out.fields.buy_order_id)>>(0));
    out.fields.sell_order_id.set(static_cast<value_of<decltype(out.fields.sell_order_id)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_dos_epoch(m.timestamp.get().value(), kolkata())));
    out.fields.token.set(m.token.get().value());
    out.fields.trade_price.set(static_cast<value_of<decltype(out.fields.trade_price)>>(m.price.get().value()));
    out.fields.trade_quantity.set(static_cast<value_of<decltype(out.fields.trade_quantity)>>(m.quantity.get().value()));
    return out;
}

}
