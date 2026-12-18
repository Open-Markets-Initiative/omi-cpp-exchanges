#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include <chrono>
#include "external/pts-ouch/v2.0/messages/application/EnterOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/CancelOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/ReplaceOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/SystemEventMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderReplacedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderExecutedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderCanceledMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderRejectedMessage.hpp"
#include "external/pts-ouch/v2.0/structs/ServerPacketHeader.hpp"
#include "external/pts-ouch/v2.0/structs/ClientPacketHeader.hpp"
#include "external/pts-ouch/v2.0/messages/session/UnsequencedDataPacket.hpp"
#include "SoupBinSession.hpp"
#include "../ipc/IpcBus.hpp"
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/PhaseAnnouncedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"

namespace sim::orderentry {

namespace protocol = ::odx::odxequities::pts::ouch::v2_0;
namespace ipc_ns = ::odx::odxequities::matchingengine::ipc::v2026;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// Nanoseconds since the Unix epoch as nanoseconds since midnight in a time zone.
inline std::uint64_t nanoseconds_since_midnight(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    const auto local = zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ unix_nanoseconds } });
    return static_cast<std::uint64_t>((local - std::chrono::floor<std::chrono::days>(local)).count());
}

// The Asia/Tokyo time zone a timestamp is counted in.
inline const std::chrono::time_zone* tokyo() {
    static const auto* zone = std::chrono::locate_zone("Asia/Tokyo");
    return zone;
}

// The bytes a message's fixed part takes: all of it, less the tail a variable-length one reserves.
template <typename Message>
constexpr std::size_t fixed_size() {
    if constexpr (requires { Message::tail_capacity; }) return sizeof(Message) - Message::tail_capacity;
    else return sizeof(Message);
}

// An order the gateway admitted: its id, the client's reference to it, the shares still open,
// and the Account that owns it - its port's, whichever connection entered it.
struct Order {
    std::uint64_t id = 0;
    std::uint64_t reference = 0;
    std::uint64_t remaining = 0;
    std::size_t account = 0;
    protocol::enter_order_message::fields_type entered{};   // what the client entered it with, which a response restates
    protocol::enter_order_message request{};   // the request that admitted it, answered once the engine has it
    char side = 0;   // the side the engine was told it is on, as the Ipc says it
    std::uint64_t executed = 0;   // the shares it has executed, which an intended size counts
    std::uint64_t replaced_id = 0;   // the order a replacement replaces, its number; 0 for an order entered
    std::uint64_t replaced_reference{};   // and the reference it was known by
    protocol::replace_order_message replace{};   // the replace that gave it, answered once the engine has it
};

// The size an intended order size leaves open. OUCH 5.0's is "the maximum number of shares
// that can potentially be executed in total", so it counts what the order has executed; what
// it leaves open is that less those, and never more than the order has open now. It is an
// approximation, to be revisited: it counts the executions the gateway has heard of, so one the
// engine makes after the request and before the request reaches it is not counted. Being exact
// needs the engine to count what each order has executed and work this out itself.
inline std::uint64_t intended(std::uint64_t size, const Order& order) {
    const std::uint64_t open = size > order.executed ? size - order.executed : 0;
    return open < order.remaining ? open : order.remaining;
}

// The size a replace leaves open. OUCH 5.0's is the "Total number of shares liable, inclusive
// of previous executions" on the order chain, which its replacement carries on; a replace may
// raise it, so what it leaves open is that less those alone.
inline std::uint64_t liable(std::uint64_t size, const Order& order) {
    return size > order.executed ? size - order.executed : 0;
}

// enter_order_message -> new_order_message  (OdxEquities.Ipc.Transforms.xml: ouch_enter_order)
inline ipc_ns::new_order_message to_ouch_enter_order(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.orderbook.set(m.fields.orderbook_id.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case 'T': return 'S'; case 'E': return 'S'; default: return value; } }(static_cast<char>(m.fields.buy_sell_indicator.get().value()))));
    out.price.set(static_cast<value_of<decltype(out.price)>>(m.fields.price.get().value()));
    out.quantity.set(m.fields.quantity.get().value());
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(m.fields.time_in_force.get().value()));
    out.minimum_quantity.set(m.fields.minimum_quantity.get().value());
    out.posting.set(static_cast<value_of<decltype(out.posting)>>([](char value) { switch (value) { case 'P': return 'P'; default: return 'N'; } }(static_cast<char>(m.fields.display.get().value()))));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// cancel_order_message -> cancel_order_message  (OdxEquities.Ipc.Transforms.xml: ouch_cancel_order)
inline ipc_ns::cancel_order_message to_ouch_cancel_order(const protocol::cancel_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// replace_order_message -> replace_order_message  (OdxEquities.Ipc.Transforms.xml: ouch_replace_order)
inline ipc_ns::replace_order_message to_ouch_replace_order(const protocol::replace_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.orderbook.set(order.entered.orderbook_id.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>(order.side));
    out.quantity.set(liable(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.price.set(static_cast<value_of<decltype(out.price)>>(m.fields.price.get().value()));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(m.fields.time_in_force.get().value()));
    out.minimum_quantity.set(m.fields.minimum_quantity.get().value());
    out.posting.set(static_cast<value_of<decltype(out.posting)>>([](char value) { switch (value) { case 'P': return 'P'; default: return 'N'; } }(static_cast<char>(m.fields.display.get().value()))));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// phase_announced_message -> system_event_message  (OdxEquities.Ipc.Transforms.xml: ouch_start_of_day)
inline protocol::system_event_message to_ouch_start_of_day(const ipc_ns::phase_announced_message& m) {
    (void)m;
    protocol::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('S'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    return out;
}

// phase_announced_message -> system_event_message  (OdxEquities.Ipc.Transforms.xml: ouch_end_of_day)
inline protocol::system_event_message to_ouch_end_of_day(const ipc_ns::phase_announced_message& m) {
    (void)m;
    protocol::system_event_message out{};
    out.fields.system_event.set(static_cast<value_of<decltype(out.fields.system_event)>>('E'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    return out;
}

// enter_order_message -> order_accepted_message  (OdxEquities.Ipc.Transforms.xml: ouch_order_accepted)
inline protocol::order_accepted_message to_ouch_order_accepted(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_accepted_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.order_number.set(static_cast<value_of<decltype(out.fields.order_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('L'));
    out.fields.order_token.set(m.fields.order_token.get().value());
    out.fields.client_reference.set(m.fields.client_reference.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.fields.buy_sell_indicator.get().value())));
    out.fields.quantity.set(m.fields.quantity.get().value());
    out.fields.orderbook_id.set(m.fields.orderbook_id.get().value());
    out.fields.group.set(m.fields.group.get().value());
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(m.fields.time_in_force.get().value()));
    out.fields.firm_id.set(m.fields.firm_id.get().value());
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(m.fields.capacity.get().value())));
    out.fields.minimum_quantity.set(m.fields.minimum_quantity.get().value());
    out.fields.order_classification.set(static_cast<value_of<decltype(out.fields.order_classification)>>(static_cast<char>(m.fields.order_classification.get().value())));
    out.fields.cash_margin_type.set(static_cast<value_of<decltype(out.fields.cash_margin_type)>>(static_cast<char>(m.fields.cash_margin_type.get().value())));
    return out;
}

// enter_order_message -> order_accepted_message  (OdxEquities.Ipc.Transforms.xml: ouch_order_accepted_dead)
inline protocol::order_accepted_message to_ouch_order_accepted_dead(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_accepted_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.order_number.set(static_cast<value_of<decltype(out.fields.order_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('D'));
    out.fields.order_token.set(m.fields.order_token.get().value());
    out.fields.client_reference.set(m.fields.client_reference.get().value());
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(m.fields.buy_sell_indicator.get().value())));
    out.fields.quantity.set(m.fields.quantity.get().value());
    out.fields.orderbook_id.set(m.fields.orderbook_id.get().value());
    out.fields.group.set(m.fields.group.get().value());
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(m.fields.time_in_force.get().value()));
    out.fields.firm_id.set(m.fields.firm_id.get().value());
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(m.fields.capacity.get().value())));
    out.fields.minimum_quantity.set(m.fields.minimum_quantity.get().value());
    out.fields.order_classification.set(static_cast<value_of<decltype(out.fields.order_classification)>>(static_cast<char>(m.fields.order_classification.get().value())));
    out.fields.cash_margin_type.set(static_cast<value_of<decltype(out.fields.cash_margin_type)>>(static_cast<char>(m.fields.cash_margin_type.get().value())));
    return out;
}

// replace_order_message -> order_replaced_message  (OdxEquities.Ipc.Transforms.xml: ouch_order_replaced)
inline protocol::order_replaced_message to_ouch_order_replaced(const protocol::replace_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_replaced_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(order.entered.buy_sell_indicator.get().value())));
    out.fields.orderbook_id.set(order.entered.orderbook_id.get().value());
    out.fields.group.set(order.entered.group.get().value());
    out.fields.order_number.set(static_cast<value_of<decltype(out.fields.order_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('L'));
    out.fields.replacement_order_token.set(m.fields.replacement_order_token.get().value());
    out.fields.quantity.set(liable(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(m.fields.time_in_force.get().value()));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.minimum_quantity.set(m.fields.minimum_quantity.get().value());
    out.fields.previous_order_token.set(m.fields.existing_order_token.get().value());
    return out;
}

// replace_order_message -> order_replaced_message  (OdxEquities.Ipc.Transforms.xml: ouch_order_replaced_dead)
inline protocol::order_replaced_message to_ouch_order_replaced_dead(const protocol::replace_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_replaced_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(order.entered.buy_sell_indicator.get().value())));
    out.fields.orderbook_id.set(order.entered.orderbook_id.get().value());
    out.fields.group.set(order.entered.group.get().value());
    out.fields.order_number.set(static_cast<value_of<decltype(out.fields.order_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('D'));
    out.fields.replacement_order_token.set(m.fields.replacement_order_token.get().value());
    out.fields.quantity.set(liable(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(m.fields.time_in_force.get().value()));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.minimum_quantity.set(m.fields.minimum_quantity.get().value());
    out.fields.previous_order_token.set(m.fields.existing_order_token.get().value());
    return out;
}

// trade_message -> order_executed_message  (OdxEquities.Ipc.Transforms.xml: ouch_executed_resting)
inline protocol::order_executed_message to_ouch_executed_resting(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(order.reference));
    out.fields.liquidity_indicator.set(static_cast<value_of<decltype(out.fields.liquidity_indicator)>>('A'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    out.fields.executed_quantity.set(m.quantity.get().value());
    out.fields.execution_price.set(static_cast<value_of<decltype(out.fields.execution_price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (OdxEquities.Ipc.Transforms.xml: ouch_executed_aggressor)
inline protocol::order_executed_message to_ouch_executed_aggressor(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(order.reference));
    out.fields.liquidity_indicator.set(static_cast<value_of<decltype(out.fields.liquidity_indicator)>>('R'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    out.fields.executed_quantity.set(m.quantity.get().value());
    out.fields.execution_price.set(static_cast<value_of<decltype(out.fields.execution_price)>>(m.price.get().value()));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// order_canceled_message -> order_canceled_message  (OdxEquities.Ipc.Transforms.xml: ouch_canceled)
inline protocol::order_canceled_message to_ouch_canceled(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_canceled_message out{};
    out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(order.reference));
    out.fields.decrement_quantity.set(static_cast<value_of<decltype(out.fields.decrement_quantity)>>(order.remaining));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    out.fields.order_canceled_reason.set(static_cast<value_of<decltype(out.fields.order_canceled_reason)>>(static_cast<char>(m.cancel_reason.get().value())));
    return out;
}

// order_eliminated_message -> order_canceled_message  (OdxEquities.Ipc.Transforms.xml: ouch_eliminated)
inline protocol::order_canceled_message to_ouch_eliminated(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_canceled_message out{};
    out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(order.reference));
    out.fields.order_canceled_reason.set(static_cast<value_of<decltype(out.fields.order_canceled_reason)>>('I'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    out.fields.decrement_quantity.set(m.quantity.get().value());
    return out;
}

// order_refused_message -> order_rejected_message  (OdxEquities.Ipc.Transforms.xml: ouch_rejected)
inline protocol::order_rejected_message to_ouch_rejected(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_rejected_message out{};
    out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), tokyo()));
    out.fields.order_rejected_reason.set(static_cast<value_of<decltype(out.fields.order_rejected_reason)>>(static_cast<char>(m.refusal_reason.get().value())));
    return out;
}

// enter_order_message -> order_rejected_message  (OdxEquities.Ipc.Transforms.xml: ouch_rejected_orderbook)
inline protocol::order_rejected_message to_ouch_rejected_orderbook(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_rejected_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.order_rejected_reason.set(static_cast<value_of<decltype(out.fields.order_rejected_reason)>>('S'));
    out.fields.order_token.set(m.fields.order_token.get().value());
    return out;
}

// enter_order_message -> order_rejected_message  (OdxEquities.Ipc.Transforms.xml: ouch_rejected_minimum)
inline protocol::order_rejected_message to_ouch_rejected_minimum(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_rejected_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.order_rejected_reason.set(static_cast<value_of<decltype(out.fields.order_rejected_reason)>>('N'));
    out.fields.order_token.set(m.fields.order_token.get().value());
    return out;
}

// enter_order_message -> order_rejected_message  (OdxEquities.Ipc.Transforms.xml: ouch_rejected_quantity)
inline protocol::order_rejected_message to_ouch_rejected_quantity(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_rejected_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.order_rejected_reason.set(static_cast<value_of<decltype(out.fields.order_rejected_reason)>>('Z'));
    out.fields.order_token.set(m.fields.order_token.get().value());
    return out;
}

// enter_order_message -> order_rejected_message  (OdxEquities.Ipc.Transforms.xml: ouch_rejected_price)
inline protocol::order_rejected_message to_ouch_rejected_price(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_rejected_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), tokyo())));
    out.fields.order_rejected_reason.set(static_cast<value_of<decltype(out.fields.order_rejected_reason)>>('X'));
    out.fields.order_token.set(m.fields.order_token.get().value());
    return out;
}

// The order-entry gateway: SoupBin Tcp clients in, the Ipc to the engine out, and the engine's
// events back to the client each order belongs to. `Emit` is a callable(const char*, std::size_t)
// taking framed Ipc messages to the engine.
template <typename Emit>
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    // One of the venue's gateways, each named by the venue. Each numbers the orders it admits
    // in an interleave of its own - the k-th of n gateways k, k + n, k + 2n ... - so no two of them
    // give one number, and none has to ask another what it gave. The simulator's own scheme:
    // Nasdaq's feeds show orders numbered by the engine as they arrive, not by any gateway.
    // A gateway on its own - a test's - numbers from one, as the one gateway does.
    // Its place in that interleave is its port's too, and so names the Account the port is bound to.
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1) : emit_(emit), account_(first), next_id_(first), step_(step) {}

    // A login the gateway accepts; with none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A new client connection, writing through `send`; returns the session's own number.
    // 
    // Numbered once and never again: the loop knows a connection by it, and a number handed out
    // twice would close one client's connection for another's. Its orders are not the
    // connection's: every connection on the port is the port's one Account.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        clients_.emplace(client, std::make_unique<Client>(*this, client, std::move(send)));
        return client;
    }

    // A client that has gone: its session is over, and what it held is let go. Whatever it
    // left resting stays in the book - a venue does not cancel an order because a line
    // dropped - and stays the Account's: answers about it reach whichever connections are
    // logged in on the port, none while none is, and a client that logs in again finds it.
    void disconnect(std::size_t client) { clients_.erase(client); }

    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        if (const auto held = clients_.find(client); held != clients_.end()) {
            held->second->session.on_bytes(data, length);
        }
    }

    std::size_t open_orders() const { return orders_.size(); }

    // The time: every session fires what is due by it - its heartbeats, and the end of a client
    // gone silent. The loop calls it.
    void tick() { for (auto& held : clients_) held.second->session.tick(); }

    // Has a client's session ended - gone silent past what the session allows? Its connection is
    // then the loop's to close, or, for a link that stays, to open afresh.
    bool ended(std::size_t client) const {
        const auto held = clients_.find(client);
        return held == clients_.end() || held->second->lost;
    }

    // The engine's phase_announced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::phase_announced_message& m) {
        if (static_cast<char>(m.announcement.get().value()) == 'S') respond(to_ouch_start_of_day(m));
        if (static_cast<char>(m.announcement.get().value()) == 'E') respond(to_ouch_end_of_day(m));
    }

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_resting(m, found->second));
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_aggressor(m, found->second));
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_canceled_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_canceled_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_canceled(m, found->second));
        close(m.order_id.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (static_cast<long long>(m.time_in_force.get().value()) == 0) if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_eliminated(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_rejected(m, found->second));
        close(m.order_id.get().value());
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        if (static_cast<char>(m.order_state.get().value()) == 'L') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_order_accepted(found->second.request, found->second));
        if (static_cast<char>(m.order_state.get().value()) == 'D') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) { respond(to_ouch_order_accepted_dead(found->second.request, found->second)); close(m.order_id.get().value()); }
    }

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        if (static_cast<char>(m.order_state.get().value()) == 'L') if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) respond(to_ouch_order_replaced(found->second.replace, found->second));
        if (static_cast<char>(m.order_state.get().value()) == 'D') if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) { respond(to_ouch_order_replaced_dead(found->second.replace, found->second)); close(m.replacement_id.get().value()); }
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
    }

private:
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        soupbin::Session<Send, Client, sim::clock::Nanos> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session("ODXOUCHS01", send, *this) {}

        std::optional<soupbin::status> login(auto username, auto password, auto requested, auto) {
            session.resume_from(gateway.told_.size() + 1);   // numbered from where the Account's stream is; a number asked for is resumed from by the session
            return gateway.login(username, password);
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        // What the port's Account was told today, from a number on: what its session sends a client resuming there again.
        // False for a number it was never told up to, which its login refuses before it is asked.
        bool sent(std::uint64_t from, auto each) const {
            if (from == 0 || from > gateway.told_.size() + 1) return false;
            for (std::size_t at = from - 1; at < gateway.told_.size(); ++at) each(gateway.told_[at].data(), gateway.told_[at].size());
            return true;
        }
        void logout() { lost = true; }   // the session is over: logged out, or its login refused
        void silent() { lost = true; }   // heard nothing for longer than the session allows
        bool lost = false;
    };

    // A login is refused with the reason the exchange states, or the first the model gives.
    std::optional<soupbin::status> login(auto username, auto password) const {
        if (credentials_.empty()) return std::nullopt;
        // Credentials are configured as text, whatever the protocol presents them as.
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = credentials_.find(named(username));
        if (found != credentials_.end() && found->second == named(password)) return std::nullopt;
        return static_cast<soupbin::status>('A');
    }

    // One unsequenced data packet from a client, dispatched by its message's code.
    void message(std::size_t client, std::string_view packet) {
        (void)client;   // every connection on the port is the one Account
        if (packet.size() <= sizeof(protocol::client_packet_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::unsequenced_data_packet::parse(bytes)->fields.unsequenced_message_type.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>('O'): {
                if (packet.size() < fixed_size<protocol::enter_order_message>()) return;
                const auto& m = *protocol::enter_order_message::parse(bytes);
                if (!([](std::string_view named) { while (!named.empty() && named.back() == ' ') named.remove_suffix(1); return named == "9999"; }(m.fields.orderbook_id.get().value()))) { respond(to_ouch_rejected_orderbook(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_token.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.time_in_force.get().value()) == 99999 && !((static_cast<long long>(m.fields.minimum_quantity.get().value()) >= 0 && static_cast<long long>(m.fields.minimum_quantity.get().value()) <= 0))) { respond(to_ouch_rejected_minimum(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_token.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.quantity.get().value()) >= 1 && static_cast<long long>(m.fields.quantity.get().value()) <= 2147483647))) { respond(to_ouch_rejected_quantity(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_token.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.price.get().value()) >= 1 && static_cast<long long>(m.fields.price.get().value()) <= 2147483646))) { respond(to_ouch_rejected_price(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_token.get().value()), 0, account_ })); return; }
                Order order{ numbered(), static_cast<std::uint64_t>(m.fields.order_token.get().value()), 0, account_ };
                auto ipc = to_ouch_enter_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.side = static_cast<char>(ipc.side.get().value());   // the side the engine was told
                order.entered = m.fields;
                std::memcpy(&order.request, packet.data(), std::min(packet.size(), sizeof order.request));   // as much of it as arrived
                orders_[order.id] = order;
                references_[order.reference] = order.id;
                detail_ipc::emit_framed(emit_, 'N', ipc);
                return;
            }
            case static_cast<decltype(selector)>('X'): {
                if (packet.size() < fixed_size<protocol::cancel_order_message>()) return;
                const auto& m = *protocol::cancel_order_message::parse(bytes);
                const auto key = static_cast<std::uint64_t>(m.fields.order_token.get().value());
                const auto found = references_.find(key);
                if (found == references_.end()) return;
                const Order& order = orders_.at(found->second);
                auto ipc = to_ouch_cancel_order(m, order);
                detail_ipc::emit_framed(emit_, 'C', ipc);
                return;
            }
            case static_cast<decltype(selector)>('U'): {
                if (packet.size() < fixed_size<protocol::replace_order_message>()) return;
                const auto& m = *protocol::replace_order_message::parse(bytes);
                const auto key = static_cast<std::uint64_t>(m.fields.existing_order_token.get().value());
                const auto found = references_.find(key);
                if (found == references_.end()) return;
                const Order& replaced = orders_.at(found->second);
                Order order = replaced;
                order.id = numbered();
                order.reference = static_cast<std::uint64_t>(m.fields.replacement_order_token.get().value());
                order.replaced_id = replaced.id;
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                auto ipc = to_ouch_replace_order(m, order);
                order.remaining = ipc.quantity.get().value();
                orders_[order.id] = order;
                references_[order.reference] = order.id;
                detail_ipc::emit_framed(emit_, 'M', ipc);
                return;
            }
            default:
                return;   // a message the order entry does not map
        }
    }

    // A response to the port's Account, as the body of the message each session publishes.
    // Every connection logged in on the port is told it, mirroring the Account (OUCH 5.0, 1.3); one
    // that has gone is not, and what the venue tells the Account while none is logged in goes nowhere.
    template <typename Response>
    void respond(const Response& response) {
        const auto* bytes = reinterpret_cast<const char*>(&response) + sizeof(protocol::server_packet_header);
        const std::size_t length = response.header.packet_length.get().value() + 2 - sizeof(protocol::server_packet_header);
        told_.emplace_back(bytes, length);   // the Account's stream: a client resuming at a number is sent it again from there
        for (const auto& held : clients_) held.second->session.sequenced(bytes, length);
    }

    // Shares executed on an order; a filled order is no longer open.
    void fill(std::uint64_t id, std::uint64_t shares) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        found->second.remaining -= std::min(shares, found->second.remaining);
        if (found->second.remaining == 0) close(id);
    }

    void close(std::uint64_t id) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        references_.erase(found->second.reference);
        orders_.erase(found);
    }

    // The number of the next order admitted, and the gateway's next after it.
    std::uint64_t numbered() {
        const std::uint64_t id = next_id_;
        next_id_ += step_;
        return id;
    }

    Emit emit_;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::vector<std::string> told_;   // what the port's Account was told today, in order: its session's stream, numbered from 1
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
    std::size_t account_;   // the Account its port is bound to: the gateway's place among the venue's gateways
    // The states both ways reach, one writing: each kept by the one thread that owns this gateway and runs both ways, so none needs a lock or a fence.
    // Orders: in by Store, FindOrder, MarkOrder; out by Respond; read In and Out, written In and Out.
    std::map<std::uint64_t, Order> orders_;
    std::map<std::uint64_t, std::uint64_t> references_;   // each open order, by the reference the Account entered it under
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn
};

}
