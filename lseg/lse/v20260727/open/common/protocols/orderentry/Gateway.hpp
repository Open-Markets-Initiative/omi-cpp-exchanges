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
#include <deque>
#include "protocols/orderentry/messages/application/NewOrderMessage.hpp"
#include "protocols/orderentry/messages/application/OrderCancelRequestMessage.hpp"
#include "protocols/orderentry/messages/application/OrderCancelReplaceRequestMessage.hpp"
#include "protocols/orderentry/messages/session/RejectMessage.hpp"
#include "protocols/orderentry/messages/application/ExecutionReportMessage.hpp"
#include "protocols/orderentry/messages/application/OrderCancelRejectMessage.hpp"
#include "protocols/orderentry/structs/MessageHeader.hpp"
#include "protocols/orderentry/structs/MessageHeader.hpp"
#include "NativeSession.hpp"
#include "../ipc/IpcBus.hpp"
#include "../../restart/Restart.hpp"
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"

namespace sim::orderentry {

namespace protocol = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;
namespace ipc_ns = ::lseg::lse::matchingengine::ipc::v2026;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The bytes a message's fixed part takes: all of it, less the tail a variable-length one reserves.
template <typename Message>
constexpr std::size_t fixed_size() {
    if constexpr (requires { Message::tail_capacity; }) return sizeof(Message) - Message::tail_capacity;
    else return sizeof(Message);
}

// A request naming an order, kept until the engine answers it: its message's code, the reference it was sent under
// and, of a replace, all of it, which its answer restates.
struct Asked {
    char code = 0;
    std::string reference{};
    protocol::order_cancel_replace_request_message replace{};
};

// An order the gateway admitted: its id, the client's reference to it, the shares still open,
// and the user that owns it - the one the session entering it logged on as, wherever that user logs on next.
struct Order {
    std::uint64_t id = 0;
    std::string reference;
    std::uint64_t remaining = 0;
    std::string account{};   // the user that owns it, who alone is told of it and acts on it
    protocol::new_order_message::fields_type entered{};   // what the client entered it with, which a response restates
    std::string requested{};   // the reference the latest request naming it was sent under: its own, until a request acts on it
    std::vector<std::string> former{};   // each reference it was known by before a replace gave it another, which names it still
    protocol::new_order_message request{};   // the request that admitted it, answered once the engine has it
    char side = 0;   // the side the engine was told it is on, as the Ipc says it
    std::uint64_t executed = 0;   // the shares it has executed, which an intended size counts
    char pending = 0;   // the code of the request the engine is answering, which tells its answers apart; 0 for none
    std::deque<Asked> asked{};   // the requests naming it the engine has not answered, oldest first: it answers each, in turn
    bool closed = false;   // has it left the book with requests still to be answered
    std::uint64_t replaced_id = 0;   // the order a replacement replaces, its number; 0 for an order entered
    std::string replaced_reference{};   // and the reference it was known by
    protocol::order_cancel_replace_request_message replace{};   // the replace that gave it, answered once the engine has it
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

// A number in base 62, its digits 0 to 9, then A to Z, then a to z, as wide as its field: zeros ahead of it.
inline std::string base62(std::uint64_t number, std::size_t width) {
    constexpr std::string_view digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    std::string text(width, '0');
    for (std::size_t at = width; at > 0 && number != 0; --at, number /= 62) text[at - 1] = digits[number % 62];
    return text;
}

// new_order_message -> new_order_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_new_order)
inline ipc_ns::new_order_message to_native_new_order(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.instrument_id.set(m.fields.instrument_id.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'B'; case 2: return 'S'; default: return 'N'; } }(m.fields.side.get().value())));
    out.price.set(m.fields.limit_price.get().value());
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(m.fields.order_qty.get().value()));
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'M'; case 2: return 'L'; case 3: return 'S'; case 4: return 'T'; default: return 'M'; } }(m.fields.order_type.get().value())));
    if (static_cast<long long>(m.fields.display_qty.get().value()) < static_cast<long long>(out.quantity.get().value())) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>('I'));
    if (static_cast<long long>(m.fields.display_qty.get().value()) == 0) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>('H'));
    if (static_cast<long long>(m.fields.passive_only_order.get().value()) == 99 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 100 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 1 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 2 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 3) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>([](auto value) { switch (static_cast<long long>(value)) { case 99: return 'A'; case 100: return 'A'; case 1: return 'A'; case 2: return 'A'; case 3: return 'A'; default: return 'A'; } }(m.fields.passive_only_order.get().value())));
    if (static_cast<long long>(m.fields.anonymity.get().value()) == 1) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'N'; default: return 'N'; } }(m.fields.anonymity.get().value())));
    if (static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 5 || static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 51 || static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 55) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>([](auto value) { switch (static_cast<long long>(value)) { case 5: return 'P'; case 51: return 'R'; case 55: return 'O'; default: return 'P'; } }(m.fields.new_order_order_sub_type.get().value())));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(m.fields.tif.get().value()));
    out.expire_time.set(static_cast<value_of<decltype(out.expire_time)>>((static_cast<std::uint64_t>(m.fields.expire_date_time.get().value()) * 1000000000ULL)));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_order_type)
inline protocol::reject_message to_native_reject_order_type(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Order Type");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_side)
inline protocol::reject_message to_native_reject_side(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Side");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_order_qty)
inline protocol::reject_message to_native_reject_order_qty(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Order Qty");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_display_qty)
inline protocol::reject_message to_native_reject_display_qty(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("DisplayQty");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_limit_price)
inline protocol::reject_message to_native_reject_limit_price(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Limit Price");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_stop_limit_price)
inline protocol::reject_message to_native_reject_stop_limit_price(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Limit Price");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_order_sub_type)
inline protocol::reject_message to_native_reject_order_sub_type(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Order Sub Type");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_anonymity)
inline protocol::reject_message to_native_reject_anonymity(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Anonymity");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_instrument_id)
inline protocol::reject_message to_native_reject_instrument_id(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Instrument ID");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_auto_cancel)
inline protocol::reject_message to_native_reject_auto_cancel(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Auto Cancel");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_tif)
inline protocol::reject_message to_native_reject_tif(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("TIF");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_passive_only_order)
inline protocol::reject_message to_native_reject_passive_only_order(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9901));
    out.fields.reject_reason.set("Passive Only Order");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// new_order_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_client_order_id)
inline protocol::reject_message to_native_reject_client_order_id(const protocol::new_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9900));
    out.fields.reject_reason.set("Client Order ID");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('D'));
    return out;
}

// order_cancel_request_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_cancel_client_order_id)
inline protocol::reject_message to_native_reject_cancel_client_order_id(const protocol::order_cancel_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9900));
    out.fields.reject_reason.set("Client Order ID");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('F'));
    return out;
}

// order_cancel_replace_request_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_replace_client_order_id)
inline protocol::reject_message to_native_reject_replace_client_order_id(const protocol::order_cancel_replace_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(9900));
    out.fields.reject_reason.set("Client Order ID");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('G'));
    return out;
}

// order_cancel_replace_request_message -> reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_reject_replace_order_qty)
inline protocol::reject_message to_native_reject_replace_order_qty(const protocol::order_cancel_replace_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::reject_message out{};
    out.fields.reject_code.set(static_cast<value_of<decltype(out.fields.reject_code)>>(1000));
    out.fields.reject_reason.set("Order Quantity");
    out.fields.rejected_message_type.set(static_cast<value_of<decltype(out.fields.rejected_message_type)>>('G'));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// order_cancel_request_message -> cancel_order_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_cancel)
inline ipc_ns::cancel_order_message to_native_cancel(const protocol::order_cancel_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.instrument_id.set(order.entered.instrument_id.get().value());
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_cancel_replace_request_message -> replace_order_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_replace)
inline ipc_ns::replace_order_message to_native_replace(const protocol::order_cancel_replace_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.instrument_id.set(order.entered.instrument_id.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>(order.side));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(m.fields.order_qty.get().value()));
    out.price.set(m.fields.limit_price.get().value());
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'M'; case 2: return 'L'; case 3: return 'S'; case 4: return 'T'; default: return 'M'; } }(order.entered.order_type.get().value())));
    if (static_cast<long long>(m.fields.display_qty.get().value()) < static_cast<long long>(out.quantity.get().value())) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>('I'));
    if (static_cast<long long>(m.fields.display_qty.get().value()) == 0) out.order_type.set(static_cast<value_of<decltype(out.order_type)>>('H'));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(order.entered.tif.get().value()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// new_order_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_accepted)
inline protocol::execution_report_message to_native_accepted(const protocol::new_order_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('0'));
    out.fields.execution_report_order_status.set(static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(0));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>((static_cast<std::uint64_t>(send_time_nanos()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>((static_cast<std::uint64_t>(send_time_nanos()) % 1000000000ULL)));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    out.fields.leaves_qty.set(m.fields.order_qty.get().value());
    out.fields.display_qty.set(m.fields.order_qty.get().value());
    out.fields.instrument_id.set(m.fields.instrument_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(m.fields.side.get().value()));
    return out;
}

// order_cancel_replace_request_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_replaced)
inline protocol::execution_report_message to_native_replaced(const protocol::order_cancel_replace_request_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('5'));
    out.fields.execution_report_order_status.set((order.remaining == 0 ? static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(2) : order.executed > 0 ? static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(1) : static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(0)));
    out.fields.instrument_id.set(order.entered.instrument_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>((static_cast<std::uint64_t>(send_time_nanos()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>((static_cast<std::uint64_t>(send_time_nanos()) % 1000000000ULL)));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    out.fields.leaves_qty.set(liable(static_cast<std::uint64_t>(m.fields.order_qty.get().value()), order));
    out.fields.display_qty.set(liable(static_cast<std::uint64_t>(m.fields.order_qty.get().value()), order));
    return out;
}

// order_canceled_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_canceled)
inline protocol::execution_report_message to_native_canceled(const ipc_ns::order_canceled_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.client_order_id.set(std::string_view{order.requested});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('4'));
    out.fields.execution_report_order_status.set(static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(4));
    out.fields.leaves_qty.set(static_cast<value_of<decltype(out.fields.leaves_qty)>>(0));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// order_eliminated_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_expired)
inline protocol::execution_report_message to_native_expired(const ipc_ns::order_eliminated_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.client_order_id.set(std::string_view{order.reference});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('C'));
    out.fields.execution_report_order_status.set(static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(6));
    out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(0));
    out.fields.leaves_qty.set(static_cast<value_of<decltype(out.fields.leaves_qty)>>(0));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    if (static_cast<long long>(m.time_in_force.get().value()) == 0) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1550));
    if (static_cast<long long>(order.entered.order_type.get().value()) == 1) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(0));
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// trade_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_trade_resting)
inline protocol::execution_report_message to_native_trade_resting(const ipc_ns::trade_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.client_order_id.set(std::string_view{order.reference});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('F'));
    out.fields.execution_report_order_status.set((order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value()) == 0 ? static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(2) : static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(1)));
    out.fields.leaves_qty.set(static_cast<value_of<decltype(out.fields.leaves_qty)>>(order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value())));
    out.fields.display_qty.set(static_cast<value_of<decltype(out.fields.display_qty)>>(order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value())));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.last_market.set(static_cast<value_of<decltype(out.fields.last_market)>>(21));
    out.fields.executed_price.set(m.price.get().value_or(decltype(m.price)::null_value));
    out.fields.executed_qty.set(static_cast<value_of<decltype(out.fields.executed_qty)>>(m.quantity.get().value()));
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.trade_liquidity_indicator.set(static_cast<value_of<decltype(out.fields.trade_liquidity_indicator)>>([](char value) { switch (value) { case 'N': return 'A'; case 'X': return 'A'; case 'O': return 'C'; case 'C': return 'C'; case 'A': return 'C'; default: return value; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.waiver_flags_post_trade_flags.set(static_cast<value_of<decltype(out.fields.waiver_flags_post_trade_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'N': return 0LL; case 'O': return 0LL; case 'C': return 0LL; case 'X': return 2LL; case 'A': return 0LL; default: return 0LL; } }(m.auction.get().value())));
    out.fields.type_of_trade.set(static_cast<value_of<decltype(out.fields.type_of_trade)>>([](auto value) { switch (static_cast<long long>(value)) { case 'N': return 0; case 'X': return 0; case 'O': return 2; case 'C': return 2; case 'A': return 2; default: return 0; } }(m.auction.get().value())));
    out.fields.trade_match_id.set(m.execution_id.get().value());
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// trade_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_trade_aggressor)
inline protocol::execution_report_message to_native_trade_aggressor(const ipc_ns::trade_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.client_order_id.set(std::string_view{order.reference});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('F'));
    out.fields.execution_report_order_status.set((order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value()) == 0 ? static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(2) : static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(1)));
    out.fields.leaves_qty.set(static_cast<value_of<decltype(out.fields.leaves_qty)>>(order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value())));
    out.fields.display_qty.set(static_cast<value_of<decltype(out.fields.display_qty)>>(order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value())));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.last_market.set(static_cast<value_of<decltype(out.fields.last_market)>>(21));
    out.fields.type_of_trade.set(static_cast<value_of<decltype(out.fields.type_of_trade)>>(2));
    out.fields.executed_price.set(m.price.get().value_or(decltype(m.price)::null_value));
    out.fields.executed_qty.set(static_cast<value_of<decltype(out.fields.executed_qty)>>(m.quantity.get().value()));
    out.fields.instrument_id.set(m.instrument_id.get().value());
    out.fields.trade_liquidity_indicator.set(static_cast<value_of<decltype(out.fields.trade_liquidity_indicator)>>([](char value) { switch (value) { case 'N': return 'R'; case 'X': return 'R'; case 'O': return 'C'; case 'C': return 'C'; case 'A': return 'C'; default: return value; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.waiver_flags_post_trade_flags.set(static_cast<value_of<decltype(out.fields.waiver_flags_post_trade_flags)>>([](auto value) { switch (static_cast<long long>(value)) { case 'N': return 0LL; case 'O': return 0LL; case 'C': return 0LL; case 'X': return 2LL; case 'A': return 0LL; default: return 0LL; } }(m.auction.get().value())));
    out.fields.trade_match_id.set(m.execution_id.get().value());
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// order_refused_message -> execution_report_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_rejected)
inline protocol::execution_report_message to_native_rejected(const ipc_ns::order_refused_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_message out{};
    out.fields.client_order_id.set(std::string_view{order.reference});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.public_order_id.set(base62(order.id, 12));
    out.fields.execution_id.set(base62(report, 12));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(order.entered.capacity.get().value()));
    out.fields.exec_type.set(static_cast<value_of<decltype(out.fields.exec_type)>>('8'));
    out.fields.execution_report_order_status.set(static_cast<value_of<decltype(out.fields.execution_report_order_status)>>(8));
    out.fields.instrument_id.set(order.entered.instrument_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 1515LL; case 'R': return 9011LL; case 'H': return 9002LL; case 'S': return 1900LL; case 'T': return 1105LL; case 'Q': return 1000LL; case 'P': return 1204LL; case 'U': return 9014LL; case 'G': return 2000LL; case 'C': return 111201LL; case 'K': return 1201LL; case 'B': return 1202LL; case 'W': return 1005LL; case 'E': return 1501LL; default: return 1515LL; } }(m.refusal_reason.get().value())));
    if (static_cast<long long>(order.entered.tif.get().value()) == 3 || static_cast<long long>(order.entered.tif.get().value()) == 4) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1506));
    if (static_cast<long long>(order.entered.tif.get().value()) == 5) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1507));
    if (static_cast<long long>(order.entered.tif.get().value()) == 6) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1516));
    if (static_cast<long long>(order.entered.tif.get().value()) == 8) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1502));
    if (static_cast<long long>(order.entered.tif.get().value()) == 10) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1521));
    if (static_cast<long long>(order.entered.tif.get().value()) == 12) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1526));
    if (static_cast<long long>(order.entered.tif.get().value()) == 50) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1511));
    if (static_cast<long long>(order.entered.order_type.get().value()) == 3) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1404));
    if (static_cast<long long>(order.entered.order_type.get().value()) == 4) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(111421));
    if (static_cast<long long>(order.entered.display_qty.get().value()) == 0) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1106));
    if (static_cast<long long>(order.entered.passive_only_order.get().value()) == 99 || static_cast<long long>(order.entered.passive_only_order.get().value()) == 100 || static_cast<long long>(order.entered.passive_only_order.get().value()) == 1 || static_cast<long long>(order.entered.passive_only_order.get().value()) == 2 || static_cast<long long>(order.entered.passive_only_order.get().value()) == 3) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(111906));
    if (static_cast<long long>(order.entered.anonymity.get().value()) == 1) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1907));
    if (static_cast<long long>(order.entered.new_order_order_sub_type.get().value()) == 5) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(140252));
    if (static_cast<long long>(order.entered.new_order_order_sub_type.get().value()) == 51) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1105));
    if (static_cast<long long>(order.entered.new_order_order_sub_type.get().value()) == 55) out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(111529));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'R') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(9011));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'U') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(9014));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'C') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(111201));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'K') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1201));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'B') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1202));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'W') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1005));
    if (static_cast<char>(m.refusal_reason.get().value()) == 'E') out.fields.order_reject_code.set(static_cast<value_of<decltype(out.fields.order_reject_code)>>(1501));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// order_refused_message -> order_cancel_reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_replace_rejected)
inline protocol::order_cancel_reject_message to_native_replace_rejected(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancel_reject_message out{};
    out.fields.client_order_id.set(std::string_view{order.requested});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.cancel_reject_reason.set(static_cast<value_of<decltype(out.fields.cancel_reject_reason)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 1515LL; case 'R': return 9008LL; case 'H': return 9002LL; case 'S': return 1900LL; case 'T': return 1105LL; case 'Q': return 3000LL; case 'P': return 1204LL; case 'U': return 9014LL; case 'G': return 2000LL; case 'C': return 3905LL; case 'K': return 1201LL; case 'B': return 1202LL; case 'W': return 1005LL; case 'E': return 1501LL; default: return 1515LL; } }(m.refusal_reason.get().value())));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// cancel_refused_message -> order_cancel_reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_cancel_refused)
inline protocol::order_cancel_reject_message to_native_cancel_refused(const ipc_ns::cancel_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancel_reject_message out{};
    out.fields.client_order_id.set(std::string_view{order.requested});
    out.fields.order_id.set(base62(order.id, 12));
    out.fields.cancel_reject_reason.set(static_cast<value_of<decltype(out.fields.cancel_reject_reason)>>(2000));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>(((m.timestamp.get().value()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>(((m.timestamp.get().value()) % 1000000000ULL)));
    return out;
}

// order_cancel_request_message -> order_cancel_reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_cancel_unknown)
inline protocol::order_cancel_reject_message to_native_cancel_unknown(const protocol::order_cancel_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancel_reject_message out{};
    out.fields.order_id.set("NONE");
    out.fields.cancel_reject_reason.set(static_cast<value_of<decltype(out.fields.cancel_reject_reason)>>(2000));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>((static_cast<std::uint64_t>(send_time_nanos()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>((static_cast<std::uint64_t>(send_time_nanos()) % 1000000000ULL)));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// order_cancel_replace_request_message -> order_cancel_reject_message  (Lse.Open.v20260727.Ipc.Transforms.xml: native_replace_unknown)
inline protocol::order_cancel_reject_message to_native_replace_unknown(const protocol::order_cancel_replace_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancel_reject_message out{};
    out.fields.order_id.set("NONE");
    out.fields.cancel_reject_reason.set(static_cast<value_of<decltype(out.fields.cancel_reject_reason)>>(2000));
    out.fields.transact_time.seconds.set(static_cast<value_of<decltype(out.fields.transact_time.seconds)>>((static_cast<std::uint64_t>(send_time_nanos()) / 1000000000ULL)));
    out.fields.transact_time.nanoseconds.set(static_cast<value_of<decltype(out.fields.transact_time.nanoseconds)>>((static_cast<std::uint64_t>(send_time_nanos()) % 1000000000ULL)));
    out.fields.client_order_id.set(m.fields.client_order_id.get().value());
    return out;
}

// What crosses a link between the pool's gateways and their order cache: what it is - a request ('Q'), what the
// cache answers ('A'), and, for the recovery channel, a user's logon ('L') or the end of a session that had logged on
// ('O') - the user it is of, then the bytes of the order entry's message, whole.
inline std::string addressed(char kind, std::string_view user, std::string_view bytes) {
    std::string framed;
    framed.reserve(2 + user.size() + bytes.size());
    framed.push_back(kind);
    framed.push_back(static_cast<char>(static_cast<unsigned char>(user.size())));
    framed.append(user);
    framed.append(bytes);
    return framed;
}

// A message off such a link, read back: false where it is too short to be one.
inline bool unaddressed(std::string_view message, char& kind, std::string_view& user, std::string_view& bytes) {
    if (message.size() < 2) return false;
    const auto named = static_cast<std::size_t>(static_cast<unsigned char>(message[1]));
    if (message.size() < 2 + named) return false;
    kind = message[0];
    user = message.substr(2, named);
    bytes = message.substr(2 + named);
    return true;
}

// The order cache the pool's 2 gateways share, as London Stock Exchange keeps one per partition (MIT203 21.3,
// 8.3.9): every order the pool admitted, its user and the reference the user named it by. Each request a session
// sends is handed to it by the gateway the session is at, under the user it logged on as; it maps the request to the
// engine, hears each event the engine says once, changes the order the event names once, and hands what it
// answers to the pool's gateways under the user it is told to, each telling its own sessions of that user. `Emit` is
// a callable(const char*, std::size_t) taking framed Ipc messages to the engine.
template <typename Emit>
class OrderCache {
public:
    using Tell = std::function<void(std::string_view, const char*, std::size_t)>;

    OrderCache(Emit emit, Tell tell) : emit_(emit), tell_(std::move(tell)) {}

    std::size_t open_orders() const { return orders_.size(); }

    // What the cache tells its order entry's recovery channel, NtgiRecovery (MIT203 21.3, section 6): each user's logon ('L')
    // and the end of each session that had logged on ('O'), as the pool's gateways tell it, and each message the channel
    // keeps ('R'), under the user it was told to, with the partition and the sequence number it carries. Set by the
    // loop; with none set it tells nothing.
    using Recovered = std::function<void(char, std::string_view, std::uint64_t, std::uint64_t, const char*, std::size_t)>;
    void recovered(Recovered tell) { recovered_ = std::move(tell); }

    // An order cache keeping a journal of what it takes in: what it takes is written to `path` as it takes it,
    // and what a journal already there holds is first taken in again - each request a gateway handed it and
    // each engine event, the venue's clock reading the time it was first taken at - so it holds the day's
    // orders as it did. While it does `quiet` is set, and the loop sends nothing: the sequencer's journal holds
    // what the engine was sent, and the gateways' sessions ended with the venue's stop. The recovery channel is
    // told again every message it keeps. `take` is what the loop does with an engine event.
    template <typename Take>
    void journal(const std::string& path, bool& quiet, Take take) {
        inputs_.emplace(path);
        quiet_ = &quiet;
        quiet = true;
        std::size_t again = 0;
        for (auto& input : inputs_->taken()) {
            sim::clock::again_at = input.at;
            ++again;
            if (input.kind == 'Q') on_message(input.bytes);
            if (input.kind == 'E') {
                in_event_ = true;
                take(std::string_view(input.bytes));
                in_event_ = false;
                again_.push_back(std::move(input.bytes));
            }
        }
        sim::clock::again_at = 0;
        quiet = false;
        if (again > 0) std::printf("ORDER CACHE took in again %zu inputs from %s, %zu of them engine events\n", again, path.c_str(), again_.size());
    }

    // An engine event the loop takes. One its journal holds, which the engine has made again as the venue
    // carries its day on, was taken already and is let go, checked against the one taken; any other is
    // written to the journal and taken.
    template <typename Take>
    void take_event(std::string_view message, Take take) {
        if (made_again_ < again_.size()) {
            if (message != again_[made_again_] && !differed_) {
                differed_ = true;
                std::printf("ORDER CACHE ENGINE EVENT %zu MADE AGAIN DIFFERS from the one it took\n", made_again_ + 1);
            }
            if (++made_again_ < again_.size()) return;
            std::printf("ORDER CACHE carried the day on: %zu engine events made again\n", made_again_);
            again_.clear();
            again_.shrink_to_fit();
            made_again_ = 0;
            return;
        }
        const Took as_of(*this, 'E', message);
        in_event_ = true;
        take(message);
        in_event_ = false;
    }

    // A message off a gateway's link to it: a request of a session at that gateway, under the user it logged on as.
    // Or a user's logon, or the end of a session that had logged on, which the recovery channel is told.
    void on_message(std::string_view message) {
        char kind = 0;
        std::string_view user, bytes;
        if (!unaddressed(message, kind, user, bytes)) return;
        if (kind == 'Q') {
            const Took as_of(*this, 'Q', message);
            request(user, bytes);
        }
        else if ((kind == 'L' || kind == 'O') && recovered_) recovered_(kind, user, 0, 0, nullptr, 0);
    }

    // The engine's order_canceled_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_canceled_message& m) {
        asking(m.order_id.get().value(), { static_cast<char>('F') });
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_canceled(m, found->second, ++reports_), m.partition.get().value(), m.partition_sequence.get().value()));
        answered(m.order_id.get().value());
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_expired(m, found->second, ++reports_), m.partition.get().value(), m.partition_sequence.get().value()));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_trade_resting(m, found->second, ++reports_), m.partition.get().value(), m.resting_sequence.get().value()));
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_trade_aggressor(m, found->second, ++reports_), m.partition.get().value(), m.aggressor_sequence.get().value()));
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_refused_message& m) {
        asking(m.order_id.get().value(), { static_cast<char>('D'), static_cast<char>('G') });
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('G')) respond(found->second.account, partitioned(to_native_rejected(m, found->second, ++reports_), m.partition.get().value(), m.partition_sequence.get().value()));
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<char>('G')) respond(found->second.account, partitioned(to_native_replace_rejected(m, found->second), m.partition.get().value(), m.partition_sequence.get().value()));
        // A replace refused: its order stands as it was, and the reference the replace gave names nothing.
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<char>('G')) {
            forget(found->second, found->second.requested);
            answered(m.order_id.get().value());
            return;
        }
        // A new order refused was never taken.
        answered(m.order_id.get().value());
        close(m.order_id.get().value());
    }

    // The engine's cancel_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::cancel_refused_message& m) {
        asking(m.order_id.get().value(), { static_cast<char>('F') });
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_cancel_refused(m, found->second), m.partition.get().value(), m.partition_sequence.get().value()));
        answered(m.order_id.get().value());
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        asking(m.order_id.get().value(), { static_cast<char>('D') });
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_accepted(found->second.request, found->second, ++reports_), m.partition.get().value(), m.partition_sequence.get().value()));
        answered(m.order_id.get().value());
    }

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        asking(m.replacement_id.get().value(), { static_cast<char>('G') });
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending == static_cast<char>('G')) { found->second.former.push_back(found->second.reference); found->second.reference = found->second.requested; }   // known from now by the reference the replace stated
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) respond(found->second.account, partitioned(to_native_replaced(found->second.replace, found->second, ++reports_), m.partition.get().value(), m.partition_sequence.get().value()));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
        answered(m.replacement_id.get().value());
    }

private:
    // One request of a session at one of the pool's gateways, handed on under the user the session logged on as, and
    // dispatched by its message's code.
    void request(std::string_view user, std::string_view packet) {
        const std::string account(user);   // the user its session logged on as: what it names and enters is that user's
        if (packet.size() <= sizeof(protocol::message_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::message_header::parse(bytes)->message_type.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>('D'): {
                if (packet.size() < fixed_size<protocol::new_order_message>()) return;
                const auto& m = *protocol::new_order_message::parse(bytes);
                if (!(static_cast<long long>(m.fields.order_type.get().value()) == 1 || static_cast<long long>(m.fields.order_type.get().value()) == 2 || static_cast<long long>(m.fields.order_type.get().value()) == 3 || static_cast<long long>(m.fields.order_type.get().value()) == 4)) { respond(account, to_native_reject_order_type(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.side.get().value()) == 1 || static_cast<long long>(m.fields.side.get().value()) == 2)) { respond(account, to_native_reject_side(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_qty.get().value()) >= 1 && static_cast<long long>(m.fields.order_qty.get().value()) <= 2147483647))) { respond(account, to_native_reject_order_qty(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.display_qty.get().value()) >= 0 && static_cast<long long>(m.fields.display_qty.get().value()) <= 2147483647))) { respond(account, to_native_reject_display_qty(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_type.get().value()) == 2 && static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) != 55 && !((static_cast<long long>(m.fields.limit_price.get().value()) >= 1 && static_cast<long long>(m.fields.limit_price.get().value()) <= 9223372036854775807))) { respond(account, to_native_reject_limit_price(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_type.get().value()) == 4 && !((static_cast<long long>(m.fields.limit_price.get().value()) >= 1 && static_cast<long long>(m.fields.limit_price.get().value()) <= 9223372036854775807))) { respond(account, to_native_reject_stop_limit_price(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 0 || static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 5 || static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 51 || static_cast<long long>(m.fields.new_order_order_sub_type.get().value()) == 55)) { respond(account, to_native_reject_order_sub_type(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.anonymity.get().value()) == 0 || static_cast<long long>(m.fields.anonymity.get().value()) == 1)) { respond(account, to_native_reject_anonymity(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.instrument_id.get().value()) >= 1 && static_cast<long long>(m.fields.instrument_id.get().value()) <= 2147483647))) { respond(account, to_native_reject_instrument_id(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.auto_cancel.get().value()) == 0 || static_cast<long long>(m.fields.auto_cancel.get().value()) == 1)) { respond(account, to_native_reject_auto_cancel(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.tif.get().value()) == 0 || static_cast<long long>(m.fields.tif.get().value()) == 3 || static_cast<long long>(m.fields.tif.get().value()) == 4 || static_cast<long long>(m.fields.tif.get().value()) == 5 || static_cast<long long>(m.fields.tif.get().value()) == 6 || static_cast<long long>(m.fields.tif.get().value()) == 8 || static_cast<long long>(m.fields.tif.get().value()) == 10 || static_cast<long long>(m.fields.tif.get().value()) == 12 || static_cast<long long>(m.fields.tif.get().value()) == 50 || static_cast<long long>(m.fields.tif.get().value()) == 51 || static_cast<long long>(m.fields.tif.get().value()) == 52 || static_cast<long long>(m.fields.tif.get().value()) == 54 || static_cast<long long>(m.fields.tif.get().value()) == 55)) { respond(account, to_native_reject_tif(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.passive_only_order.get().value()) == 0 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 99 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 100 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 1 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 2 || static_cast<long long>(m.fields.passive_only_order.get().value()) == 3)) { respond(account, to_native_reject_passive_only_order(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!(!stated_text(m.fields.client_order_id.get().value()).empty())) { respond(account, to_native_reject_client_order_id(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                Order order{ ++next_id_, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account };
                order.requested = order.reference;
                auto ipc = to_native_new_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.side = static_cast<char>(ipc.side.get().value());   // the side the engine was told
                order.entered = m.fields;
                std::memcpy(&order.request, packet.data(), std::min(packet.size(), sizeof order.request));   // as much of it as arrived
                order.asked.push_back(Asked{ static_cast<char>('D'), order.reference });   // answered first of all that names it
                orders_[order.id] = order;
                references_[Named{ order.account, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'N', ipc);
                return;
            }
            case static_cast<decltype(selector)>('F'): {
                if (packet.size() < fixed_size<protocol::order_cancel_request_message>()) return;
                const auto& m = *protocol::order_cancel_request_message::parse(bytes);
                if (!(!stated_text(m.fields.client_order_id.get().value()).empty())) { respond(account, to_native_reject_cancel_client_order_id(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                const auto key = std::string(m.fields.original_client_order_id.get_trimmed().value());
                const auto found = references_.find(Named{ account, key });
                if (found == references_.end()) {
                    respond(account, to_native_cancel_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                Order& order = orders_.at(found->second);
                order.asked.push_back(Asked{ static_cast<char>('F'), std::string(m.fields.client_order_id.get_trimmed().value()) });   // its own reference, which its answer is told under, in its turn
                auto ipc = to_native_cancel(m, order);
                detail_ipc::emit_framed(emit_, 'C', ipc);
                return;
            }
            case static_cast<decltype(selector)>('G'): {
                if (packet.size() < fixed_size<protocol::order_cancel_replace_request_message>()) return;
                const auto& m = *protocol::order_cancel_replace_request_message::parse(bytes);
                if (!(!stated_text(m.fields.client_order_id.get().value()).empty())) { respond(account, to_native_reject_replace_client_order_id(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_qty.get().value()) >= 1 && static_cast<long long>(m.fields.order_qty.get().value()) <= 2147483647))) { respond(account, to_native_reject_replace_order_qty(m, Order{ 0, std::string(m.fields.client_order_id.get_trimmed().value()), 0, account })); return; }
                const auto key = std::string(m.fields.original_client_order_id.get_trimmed().value());
                const auto found = references_.find(Named{ account, key });
                if (found == references_.end()) {
                    respond(account, to_native_replace_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                const Order& replaced = orders_.at(found->second);
                Order order = replaced;
                order.reference = std::string(m.fields.client_order_id.get_trimmed().value());
                order.requested = std::string(m.fields.client_order_id.get_trimmed().value());
                order.replaced_id = replaced.id;
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                order.pending = static_cast<char>('G');
                auto ipc = to_native_replace(m, order);
                orders_.at(order.id).asked.push_back(Asked{ order.pending, order.requested, order.replace });   // answered in its turn; its order stands as it is until then
                references_[Named{ order.account, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'M', ipc);
                return;
            }
            default:
                return;   // a message the order entry does not map
        }
    }


    // A response about an order, handed to the pool's gateways under the user that owns it: each tells its own sessions
    // logged on as that user, and no other.
    template <typename Response>
    void respond(const std::string& owner, const Response& response) {
        const auto* bytes = reinterpret_cast<const char*>(&response);
        tell_(owner, bytes, response.header.message_length.get().value() + 3);
        if constexpr (std::is_same_v<Response, protocol::execution_report_message>) {
            if (recovered_ && response.fields.sequence_no.get().value() != 0) recovered_('R', owner, static_cast<std::uint64_t>(response.fields.app_id.get().value()), static_cast<std::uint64_t>(response.fields.sequence_no.get().value()), bytes, response.header.message_length.get().value() + 3);
        }
    }

    // A response to an Ipc event, stamped with the partition of the venue's matching system that made the event and
    // the number that partition gave it, in the one sequence it keeps across every client (MIT203 21.3, 5.2.1).
    template <typename Response, typename Partition, typename Sequence>
    static Response partitioned(Response response, Partition partition, Sequence sequence) {
        response.fields.app_id.set(static_cast<value_of<decltype(response.fields.app_id)>>(partition));
        response.fields.sequence_no.set(static_cast<value_of<decltype(response.fields.sequence_no)>>(sequence));
        return response;
    }

    // The request an event of the engine answers: the oldest not yet answered, since the engine takes an order's requests
    // in the order they were sent and answers each. An event no request asked for finds none of its kind waiting first.
    void asking(std::uint64_t id, std::initializer_list<char> codes) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        Order& order = found->second;
        order.pending = 0;
        order.requested = order.reference;
        if (order.asked.empty() || std::find(codes.begin(), codes.end(), order.asked.front().code) == codes.end()) return;
        order.pending = order.asked.front().code;
        order.requested = order.asked.front().reference;
        order.replace = order.asked.front().replace;
    }

    // That request is answered, and acts on the order no longer. An order that left the book with requests waiting is let
    // go with the last of them.
    void answered(std::uint64_t id) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        Order& order = found->second;
        if (order.pending != 0) order.asked.pop_front();
        order.pending = 0;
        order.requested = order.reference;
        if (order.closed && order.asked.empty()) orders_.erase(found);
    }

    // A reference a replace gave an order names it no longer - unless the order has been known by it, or another has it now.
    void forget(const Order& order, const decltype(Order::reference)& reference) {
        if (order.reference == reference || std::find(order.former.begin(), order.former.end(), reference) != order.former.end()) return;
        if (const auto named = references_.find(Named{ order.account, reference }); named != references_.end() && named->second == order.id) references_.erase(named);
    }

    // A text as a request states it, without the spaces that fill it: empty where the request states none.
    static std::string_view stated_text(std::string_view text) {
        while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.remove_suffix(1);
        return text;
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
        references_.erase(Named{ found->second.account, found->second.reference });
        for (const auto& before : found->second.former) if (const auto named = references_.find(Named{ found->second.account, before }); named != references_.end() && named->second == id) references_.erase(named);
        // Its requests still with the engine are answered yet, under what each was sent as; no request names it any more.
        for (const auto& waiting : found->second.asked) if (const auto named = references_.find(Named{ found->second.account, waiting.reference }); named != references_.end() && named->second == id) references_.erase(named);
        if (!found->second.asked.empty()) { found->second.closed = true; return; }
        orders_.erase(found);
    }

    // An input it takes: written to its journal, and the venue's clock held at the time written until it is
    // answered, so each message it makes carries the same time when its journal is taken in again. Not while
    // it takes its journal in again, whose clock reads each input's time already. An input reaches the system
    // before anything it sends the sequencer, so no order the sequencer holds is missing from it (JUDGEMENT:
    // one written and not sent, the cache stopped between, is held as sent and never answered).
    struct Took {
        Took(OrderCache& cache, char kind, std::string_view message) : before(sim::clock::again_at) {
            if (!cache.inputs_ || *cache.quiet_ || cache.in_event_) return;
            const auto at = sim::clock::now_nanos();
            cache.inputs_->write(kind, at, 0, message.data(), message.size());
            cache.inputs_->flush();
            sim::clock::again_at = at;
        }
        ~Took() { sim::clock::again_at = before; }
        Took(const Took&) = delete;
        Took& operator=(const Took&) = delete;

        std::int64_t before;
    };

    Emit emit_;
    Tell tell_;   // the pool's gateways, handed what it says under the user it is said to
    Recovered recovered_;   // the recovery channel, told what it keeps; none until the loop sets it
    // The states both ways reach, one writing: each kept by the one thread that owns this gateway and runs both ways, so none needs a lock or a fence.
    // Orders: in by Store, FindOrder, MarkOrder; out by Respond; read In and Out, written In and Out.
    std::map<std::uint64_t, Order> orders_;
    using Named = std::pair<std::string, std::string>;   // what names an order: the user that owns it, and its reference among that user's
    std::map<Named, std::uint64_t> references_;   // each open order, by its user and the reference the user entered it under
    std::uint64_t next_id_ = 0;
    std::optional<sim::restart::Inputs> inputs_;   // the journal of what it takes in, where it keeps one
    bool* quiet_ = nullptr;   // the loop's: set while it takes its journal in again
    bool in_event_ = false;   // taking an engine event
    std::vector<std::string> again_;   // the engine events its journal held, until the engine has made each again
    std::size_t made_again_ = 0;   // how many of them it has made again
    bool differed_ = false;   // has one made again differed from the one it took
    std::uint64_t reports_ = 0;   // the reports sent, each numbered as it goes: none shares a number
};

// One of the pool's gateways: Lseg Native clients in at its own port, each session's requests handed to
// the order cache under the user it logged on as, and what the cache answers told to its own sessions of the user it
// is told to. `Forward` is a callable(char, std::string_view, std::string_view) taking what it hands the cache: what
// it is (addressed), the user, and the bytes.
template <typename Forward>
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    explicit Gateway(Forward forward) : forward_(forward) {}

    // A login the gateway accepts; with none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A new client connection, writing through `send`; returns the session's own number.
    // 
    // Numbered once and never again: the loop knows a connection by it, and a number handed out
    // twice would close one client's connection for another's. Its orders are not the
    // connection's, nor the gateway's: they are the user's it logs on as, held in the order cache.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        clients_.emplace(client, std::make_unique<Client>(*this, client, std::move(send)));
        return client;
    }

    // A client that has gone: its session is over, and what it held is let go. Whatever it left resting stays in the
    // book and stays its user's: answers about it reach whichever sessions are logged on as that user, at this gateway
    // or another of the pool's, none while none is, and the user logging on again finds it.
    // A session gone that had logged on: its order entry's recovery channel is told, through the order cache, its user
    // has one session fewer.
    void disconnect(std::size_t client) {
        if (const auto held = clients_.find(client); held != clients_.end() && !held->second->user.empty()) forward_('O', held->second->user, std::string_view{});
        clients_.erase(client);
    }

    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        if (const auto held = clients_.find(client); held != clients_.end()) held->second->session.on_bytes(data, length);
    }

    std::size_t sessions() const { return clients_.size(); }

    // The time: every session fires what is due by it - its heartbeats, and the end of a client
    // gone silent. The loop calls it.
    void tick() { for (auto& held : clients_) held.second->session.tick(); }

    // Has a client's session ended - gone silent past what the session allows? Its connection is
    // then the loop's to close, or, for a link that stays, to open afresh.
    bool ended(std::size_t client) const {
        const auto held = clients_.find(client);
        return held == clients_.end() || held->second->lost;
    }

    // What the order cache answers, told to every session here logged on as the user it is told to, and to no other.
    void deliver(std::string_view owner, const char* bytes, std::size_t length) {
        for (const auto& held : clients_) if (held.second->user == owner) held.second->session.message(bytes, length);
    }

    // A message off the order cache's link to it: what the cache answers, under the user it is told to.
    void on_message(std::string_view message) {
        char kind = 0;
        std::string_view user, bytes;
        if (unaddressed(message, kind, user, bytes) && kind == 'A') deliver(user, bytes.data(), bytes.size());
    }

private:
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        std::string user{};   // the user it logged on as, who owns what it enters and is told of it: none until it does
        native::Session<Send, Client, sim::clock::Nanos> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session(send, *this) {}

        std::optional<native::status> login(auto username, auto password) {
            const auto refused = gateway.login(username, password);
            if (!refused && gateway.logged_on(Gateway::named(username)) >= 1) return static_cast<native::status>(9903);   // its user holds the most sessions here the gateway allows one user
            if (!refused) {
                user = Gateway::named(username);   // the user it logged on as, who owns what it enters
                gateway.forward_('L', user, std::string_view{});   // its recovery channel now admits the user, told through the order cache
            }
            return refused;
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        void logout() { lost = true; }   // the session is over: logged out, or its login refused
        void silent() { lost = true; }   // heard nothing for longer than the session allows
        bool lost = false;
    };

    // A user as text, whatever the protocol presents it as: the owner its orders are kept under.
    static std::string named(auto value) {
        if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
        else return std::string(value);
    }

    // A login is refused with the reason the exchange states, or the first the model gives.
    std::optional<native::status> login(auto username, auto password) const {
        if (credentials_.empty()) return std::nullopt;
        // Credentials are configured as text, whatever the protocol presents them as.
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = credentials_.find(named(username));
        if (found != credentials_.end() && found->second == named(password)) return std::nullopt;
        return static_cast<native::status>(1);
    }

    // The sessions at this gateway logged on as a user: what its limit on one user's logins counts.
    std::size_t logged_on(std::string_view user) const {
        std::size_t sessions = 0;
        for (const auto& held : clients_) if (held.second->user == user) ++sessions;
        return sessions;
    }

    // A request of one of its sessions, handed to the order cache under the user the session logged on as.
    void message(std::size_t client, std::string_view packet) { forward_('Q', clients_.at(client)->user, packet); }

    Forward forward_;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
};

}
