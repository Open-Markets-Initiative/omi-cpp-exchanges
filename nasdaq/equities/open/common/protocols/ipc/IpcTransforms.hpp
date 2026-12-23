#pragma once

#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderNoMpidAttributionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderWithMpidAttributionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderDeleteMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderExecutedMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderCancelMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/NonCrossTradeMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderReplaceMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/BrokenTradeMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "protocols/ipc/structs/OrderReducedMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/TradeBrokenMessage.hpp"
#include <type_traits>
#include <utility>
#include <chrono>
#include <cstdint>

namespace sim {

namespace ipc_ns = nasdaq::nsmequities::openmatchingengine::ipc::v2026;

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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_add_order(const ipc_ns::order_rested_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message to_totalview_add_order_attributed(const ipc_ns::order_rested_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_replaced_traded(const ipc_ns::trade_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.replaced_order_id.get().value());
    return out;
}

// trade_message -> totalview:order_executed_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_message to_totalview_order_executed(const ipc_ns::trade_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_executed_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.resting_order_id.get().value());
    out.fields.executed_shares.set(m.quantity.get().value());
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> totalview:order_cancel_message  (NsmEquities.Ipc.Transforms.xml: totalview_discretion_taken)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message to_totalview_discretion_taken(const ipc_ns::trade_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.aggressor_order_id.get().value());
    out.fields.cancelled_shares.set(m.quantity.get().value());
    return out;
}

// trade_message -> totalview:non_cross_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_hidden_executed)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message to_totalview_hidden_executed(const ipc_ns::trade_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::non_cross_trade_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_delete(const ipc_ns::order_canceled_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:order_replace_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replace)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message to_totalview_order_replace(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.original_order_reference_number.set(m.order_id.get().value());
    out.fields.new_order_reference_number.set(m.replacement_id.get().value());
    out.fields.shares.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_rested_message -> totalview:order_replace_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_repriced)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message to_totalview_order_repriced(const ipc_ns::order_rested_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_replace_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.original_order_reference_number.set(m.refreshed_from.get().value());
    out.fields.new_order_reference_number.set(m.order_id.get().value());
    out.fields.shares.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value()));
    return out;
}

// order_replaced_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_away)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_replaced_away(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_moved)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_replaced_moved(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// order_replaced_message -> totalview:add_order_no_mpid_attribution_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_replaced_moved_add)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_order_replaced_moved_add(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message to_totalview_order_replaced_added(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_no_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message to_totalview_order_replaced_moved_add_attributed(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message to_totalview_order_replaced_added_attributed(const ipc_ns::order_replaced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::add_order_with_mpid_attribution_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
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
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message to_totalview_order_cancel(const ipc_ns::order_reduced_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_cancel_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    out.fields.cancelled_shares.set(m.quantity.get().value());
    return out;
}

// order_eliminated_message -> totalview:order_delete_message  (NsmEquities.Ipc.Transforms.xml: totalview_order_expired)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message to_totalview_order_expired(const ipc_ns::order_eliminated_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::order_delete_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// trade_broken_message -> totalview:broken_trade_message  (NsmEquities.Ipc.Transforms.xml: totalview_broken_trade)
inline nasdaq::nsmequities::totalview::itch::v5_0_2026::broken_trade_message to_totalview_broken_trade(const ipc_ns::trade_broken_message& m) {
    nasdaq::nsmequities::totalview::itch::v5_0_2026::broken_trade_message out{};
    out.fields.stock_locate.set(static_cast<value_of<decltype(out.fields.stock_locate)>>(13167));
    out.fields.tracking_number.set(static_cast<value_of<decltype(out.fields.tracking_number)>>(0));
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(m.timestamp.get().value(), new_york())));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

}
