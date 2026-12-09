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
#include "messages/OrderEntryRequestMessage.hpp"
#include "messages/OrderModificationRequestMessage.hpp"
#include "messages/OrderCancellationRequestMessage.hpp"
#include "messages/OrderConfirmationMessage.hpp"
#include "messages/OrderResponseMessage.hpp"
#include "messages/OrderCancellationConfirmationOrderEntryBody.hpp"
#include "messages/OrderModificationConfirmationMessage.hpp"
#include "messages/TradeConfirmationMessage.hpp"
#include "structs/MessageHeader.hpp"
#include "structs/MessageHeader.hpp"
#include "NnfDirectSession.hpp"
#include "NnfRouterSession.hpp"
#include "../../ipc/IpcBus.hpp"
#include "../../../restart/Restart.hpp"
#include "../../ipc/structs/NewOrderMessage.hpp"
#include "../../ipc/structs/ReplaceOrderMessage.hpp"
#include "../../ipc/structs/CancelOrderMessage.hpp"
#include "../../ipc/structs/OrderCanceledMessage.hpp"
#include "../../ipc/structs/OrderEliminatedMessage.hpp"
#include "../../ipc/structs/OrderRefusedMessage.hpp"
#include "../../ipc/structs/CancelRefusedMessage.hpp"
#include "../../ipc/structs/OrderReplacedMessage.hpp"
#include "../../ipc/structs/OrderTriggeredMessage.hpp"
#include "../../ipc/structs/TradeMessage.hpp"
#include "../../ipc/structs/OrderAcceptedMessage.hpp"

namespace sim::orderentry::nnfdirect {

namespace protocol = ::nse::nsefo::orderentry::nnfdirect::v9_50;
namespace ipc_ns = ::nse::nsefo::matchingengine::ipc::v2026_session;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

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
    protocol::order_entry_request_message::fields_type entered{};   // what the client entered it with, which a response restates
    protocol::order_entry_request_message request{};   // the request that admitted it, answered once the engine has it
    std::uint64_t executed = 0;   // the shares it has executed, which an intended size counts
    std::uint32_t pending = 0;   // the code of the request last acting on it, which tells its answers apart
    std::uint64_t replaced_id = 0;   // the order a replacement replaces, its number; 0 for an order entered
    std::uint64_t replaced_reference{};   // and the reference it was known by
    protocol::order_modification_request_message replace{};   // the replace that gave it, answered once the engine has it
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

// order_entry_request_message -> new_order_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_order_entry)
inline ipc_ns::new_order_message to_nnfdirect_order_entry(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'B'; case 2: return 'S'; default: return 'B'; } }(m.fields.order_entry_body.buy_sell_indicator.get().value())));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(m.fields.order_entry_body.volume.get().value()));
    out.price.set(static_cast<value_of<decltype(out.price)>>(m.fields.order_entry_body.price.get().value()));
    out.token.set(m.fields.order_entry_body.token_no.get().value());
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(((m.fields.order_entry_body.st_order_flags.has_ioc()) ? 1 : 0)));
    out.disclosed_quantity.set(static_cast<value_of<decltype(out.disclosed_quantity)>>(m.fields.order_entry_body.disclosed_volume.get().value()));
    out.trigger_price.set(static_cast<value_of<decltype(out.trigger_price)>>(m.fields.order_entry_body.trigger_price.get().value()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_modification_request_message -> replace_order_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_order_modification)
inline ipc_ns::replace_order_message to_nnfdirect_order_modification(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.token.set(order.entered.order_entry_body.token_no.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'B'; case 2: return 'S'; default: return 'B'; } }(order.entered.order_entry_body.buy_sell_indicator.get().value())));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(liable(static_cast<std::uint64_t>(m.fields.order_entry_body.volume.get().value()), order)));
    out.price.set(static_cast<value_of<decltype(out.price)>>(m.fields.order_entry_body.price.get().value()));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(((m.fields.order_entry_body.st_order_flags.has_ioc()) ? 1 : 0)));
    out.disclosed_quantity.set(static_cast<value_of<decltype(out.disclosed_quantity)>>(m.fields.order_entry_body.disclosed_volume.get().value()));
    out.trigger_price.set(static_cast<value_of<decltype(out.trigger_price)>>(m.fields.order_entry_body.trigger_price.get().value()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_cancellation_request_message -> cancel_order_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_order_cancel)
inline ipc_ns::cancel_order_message to_nnfdirect_order_cancel(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_entry_request_message -> order_confirmation_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_order_confirmation)
inline protocol::order_confirmation_message to_nnfdirect_order_confirmation(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.id));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    out.fields.order_entry_body.disclosed_volume.set(m.fields.order_entry_body.disclosed_volume.get().value());
    out.fields.order_entry_body.disclosed_volume_remaining.set(m.fields.order_entry_body.disclosed_volume.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_freeze_rejection)
inline protocol::order_response_message to_nnfdirect_freeze_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16606));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_freeze_rejection)
inline protocol::order_response_message to_nnfdirect_modification_freeze_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16606));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_book_rejection)
inline protocol::order_response_message to_nnfdirect_book_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16406));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_book_rejection)
inline protocol::order_response_message to_nnfdirect_modification_book_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16406));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_mit_rejection)
inline protocol::order_response_message to_nnfdirect_mit_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16446));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_mit_rejection)
inline protocol::order_response_message to_nnfdirect_modification_mit_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16446));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_regular_lot_sl_rejection)
inline protocol::order_response_message to_nnfdirect_regular_lot_sl_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_regular_lot_sl_rejection)
inline protocol::order_response_message to_nnfdirect_modification_regular_lot_sl_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_regular_lot_trigger_rejection)
inline protocol::order_response_message to_nnfdirect_regular_lot_trigger_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_regular_lot_trigger_rejection)
inline protocol::order_response_message to_nnfdirect_modification_regular_lot_trigger_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_stop_loss_sl_rejection)
inline protocol::order_response_message to_nnfdirect_stop_loss_sl_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_stop_loss_sl_rejection)
inline protocol::order_response_message to_nnfdirect_modification_stop_loss_sl_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_stop_loss_trigger_rejection)
inline protocol::order_response_message to_nnfdirect_stop_loss_trigger_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_stop_loss_trigger_rejection)
inline protocol::order_response_message to_nnfdirect_modification_stop_loss_trigger_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16415));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_gtc_rejection)
inline protocol::order_response_message to_nnfdirect_gtc_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16667));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_gtc_rejection)
inline protocol::order_response_message to_nnfdirect_modification_gtc_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16667));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_gtd_rejection)
inline protocol::order_response_message to_nnfdirect_gtd_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16667));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_gtd_rejection)
inline protocol::order_response_message to_nnfdirect_modification_gtd_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16667));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_aon_rejection)
inline protocol::order_response_message to_nnfdirect_aon_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16317));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_aon_rejection)
inline protocol::order_response_message to_nnfdirect_modification_aon_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16317));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_mf_rejection)
inline protocol::order_response_message to_nnfdirect_mf_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16318));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_mf_rejection)
inline protocol::order_response_message to_nnfdirect_modification_mf_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16318));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_canceled_message -> order_cancellation_confirmation_order_entry_body  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_cancel_confirmation)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnfdirect_cancel_confirmation(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    return out;
}

// order_eliminated_message -> order_cancellation_confirmation_order_entry_body  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_eliminated)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnfdirect_eliminated(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16388));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    return out;
}

// order_refused_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_order_error)
inline protocol::order_response_message to_nnfdirect_order_error(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(order.entered.order_entry_body.price.get().value());
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 16419; case 'R': return 16000; case 'T': return 16752; case 'H': return 16330; case 'K': return 16283; case 'L': return 16284; case 'D': return 16441; case 'Q': return 16324; case 'S': return 16419; case 'W': return 16315; case 'I': return 16316; case 'P': return 16419; case 'N': return 17181; case 'M': return 16328; case 'U': return 16556; case 'E': return 16325; case 'F': return 16557; case 'C': return 16419; default: return 16419; } }(m.refusal_reason.get().value())));
    return out;
}

// order_refused_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_rejection)
inline protocol::order_response_message to_nnfdirect_modification_rejection(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.replace.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.price.set(order.replace.fields.order_entry_body.price.get().value());
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 16419; case 'R': return 16346; case 'T': return 16752; case 'H': return 16330; case 'K': return 16283; case 'L': return 16284; case 'D': return 16441; case 'Q': return 16324; case 'S': return 16419; case 'W': return 16315; case 'I': return 16316; case 'P': return 16419; case 'N': return 17181; case 'M': return 16328; case 'U': return 16556; case 'E': return 16325; case 'F': return 16557; case 'C': return 16419; default: return 16419; } }(m.refusal_reason.get().value())));
    return out;
}

// cancel_refused_message -> order_response_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_cancel_rejection)
inline protocol::order_response_message to_nnfdirect_cancel_rejection(const ipc_ns::cancel_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16344));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    return out;
}

// order_replaced_message -> order_modification_confirmation_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modified_by_exchange)
inline protocol::order_modification_confirmation_message to_nnfdirect_modified_by_exchange(const ipc_ns::order_replaced_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_modification_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.order_entry_body.modified_cancelled_by.set(static_cast<value_of<decltype(out.fields.order_entry_body.modified_cancelled_by)>>('C'));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    out.fields.order_entry_body.price.set(static_cast<value_of<decltype(out.fields.order_entry_body.price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    return out;
}

// order_replaced_message -> order_modification_confirmation_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_modification_confirmation)
inline protocol::order_modification_confirmation_message to_nnfdirect_modification_confirmation(const ipc_ns::order_replaced_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_modification_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.replace.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(order.replace.fields.order_entry_body.price.get().value());
    out.fields.order_entry_body.disclosed_volume.set(order.replace.fields.order_entry_body.disclosed_volume.get().value());
    out.fields.order_entry_body.modified_cancelled_by.set(static_cast<value_of<decltype(out.fields.order_entry_body.modified_cancelled_by)>>('T'));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    out.fields.order_entry_body.disclosed_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.disclosed_volume_remaining)>>(m.quantity.get().value()));
    return out;
}

// order_triggered_message -> trade_confirmation_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_stop_triggered)
inline protocol::trade_confirmation_message to_nnfdirect_stop_triggered(const ipc_ns::order_triggered_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2212));
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.remaining_volume.set(static_cast<value_of<decltype(out.fields.remaining_volume)>>(order.remaining));
    out.fields.token.set(m.token.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    return out;
}

// trade_message -> trade_confirmation_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_trade_resting)
inline protocol::trade_confirmation_message to_nnfdirect_trade_resting(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// trade_message -> trade_confirmation_message  (NseFo.Complete.v20260907.Ipc.Transforms.xml: nnfdirect_trade_aggressor)
inline protocol::trade_confirmation_message to_nnfdirect_trade_aggressor(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// The order-entry gateway: Nse Nnf Direct clients in, the Ipc to the engine out, and the engine's
// events back to the client each order belongs to. `Emit` is a callable(const char*, std::size_t)
// taking framed Ipc messages to the engine.
template <typename Emit>
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    // One of the venue's gateways, a gateway for each trader. Each numbers the orders it admits
    // in an interleave of its own - the k-th of n gateways k, k + n, k + 2n ... - so no two of them
    // give one number, and none has to ask another what it gave. The simulator's own scheme:
    // Nasdaq's feeds show orders numbered by the engine as they arrive, not by any gateway.
    // A gateway on its own - a test's - numbers from one, as the one gateway does.
    // Its place in that interleave is its port's too, and so names the Account the port is bound to.
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1) : emit_(emit), account_(first), next_id_(first), step_(step) {}

    // A login the gateway accepts; with none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A served venue's gateway: numbers the orders it admits from those kept at `path`, so one
    // started again never gives an order a number an order in the book already has.
    void keep(const std::string& path) { kept_.emplace(path); }

    // A box the gateway admits, as the gateway router handed it out: what it signs on with, and the keys
    // its connection is sealed with - the key, the fixed part of each message's vector and what each
    // message authenticates without encrypting, in hexadecimal, and the counter each direction steps from.
    // A box it does not admit is refused its registration; with none admitted, every box is.
    void allow_box(std::uint64_t id, std::string broker, std::string session_key, std::string_view key, std::string_view vector, std::int64_t counter, std::string_view additional) {
        boxes_[id] = Box{std::move(broker), std::move(session_key), bytes(key), bytes(vector), counter, bytes(additional)};
    }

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

    // The gateway router's answer to a box asking where it connects: the session key it signs on with and the keys its
    // connection is sealed with, where the venue declares the box under the broker it names; refused as its sign on
    // would be otherwise. Where it connects - this gateway - its router adds.
    nnfrouter::RoutingAnswer route(auto box_id, auto broker_id) const {
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        nnfrouter::RoutingAnswer answer;
        const auto found = boxes_.find(static_cast<std::uint64_t>(box_id));
        if (found == boxes_.end() || found->second.broker != named(broker_id)) {
            answer.refused = static_cast<nnfrouter::status>(16006);
            return answer;
        }
        const Box& box = found->second;
        answer.session_key = box.session_key;
        answer.cipher_key = box.key;
        answer.cipher_vector = box.vector;
        answer.cipher_counter = box.counter;
        answer.cipher_additional_data = box.additional;
        return answer;
    }

    // The engine's order_canceled_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_canceled_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_cancel_confirmation(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_eliminated(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<std::uint32_t>(2040)) respond(to_nnfdirect_order_error(m, found->second));
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2040)) respond(to_nnfdirect_modification_rejection(m, found->second));
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2040)) found->second.pending = 0;   // a replace refused: its order stands as it was
        else close(m.order_id.get().value());
    }

    // The engine's cancel_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::cancel_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_cancel_rejection(m, found->second));
    }

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.open_quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending != static_cast<std::uint32_t>(2040)) respond(to_nnfdirect_modified_by_exchange(m, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2040)) respond(to_nnfdirect_modification_confirmation(m, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2040)) found->second.pending = 0;   // the replace is answered: what the engine says of the order next is its own
    }

    // The engine's order_triggered_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_triggered_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_stop_triggered(m, found->second));
    }

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_trade_resting(m, found->second));
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_trade_aggressor(m, found->second));
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_nnfdirect_order_confirmation(found->second.request, found->second));
    }

private:
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        nnfdirect::Session<Send, Client> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session(send, *this) {}

        std::optional<nnfdirect::status> login(auto username, auto password) {
            return gateway.login(username, password);
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        std::optional<nnfdirect::status> registration(auto box_id) { return gateway.registration(box_id, session); }
        std::optional<nnfdirect::status> box(auto box_id, auto broker_id, auto session_key) const { return gateway.box(box_id, broker_id, session_key); }
        void logout() {}   // its trader signed off: its box stays signed on, and its connection open
        void ended() { lost = true; }   // its box's session is over: signed off for a message failing its check
        void silent() { lost = true; }   // heard nothing for longer than the session allows
        bool lost = false;
    };

    // A login is refused with the reason the exchange states, or the first the model gives.
    std::optional<nnfdirect::status> login(auto username, auto password) const {
        if (credentials_.empty()) return std::nullopt;
        // Credentials are configured as text, whatever the protocol presents them as.
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = credentials_.find(named(username));
        if (found != credentials_.end() && found->second == named(password)) return std::nullopt;
        return static_cast<nnfdirect::status>(16006);
    }

    // A box's registration, in the clear: admitted where the venue declares the box, which keys its connection with
    // the box's keys - everything after the registration's answer is sealed with them - and refused otherwise.
    std::optional<nnfdirect::status> registration(auto box_id, auto& session) const {
        const auto found = boxes_.find(static_cast<std::uint64_t>(box_id));
        if (found == boxes_.end()) return static_cast<nnfdirect::status>(16006);
        const Box& box = found->second;
        if (!session.key(box.key, box.vector, box.counter, box.additional)) return static_cast<nnfdirect::status>(16006);   // keys the library refuses: nothing goes out unsealed
        return std::nullopt;
    }

    // A box's sign on, sealed: admitted where it names a box the venue declares, with the broker and session key
    // the box is declared with.
    std::optional<nnfdirect::status> box(auto box_id, auto broker_id, auto session_key) const {
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = boxes_.find(static_cast<std::uint64_t>(box_id));
        if (found != boxes_.end() && found->second.broker == named(broker_id) && found->second.session_key == named(session_key)) return std::nullopt;
        return static_cast<nnfdirect::status>(16006);
    }

    // Hexadecimal as the bytes it spells: a box's keys as the venue declares them.
    static std::string bytes(std::string_view hex) {
        const auto nibble = [](char c) { return c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10; };
        std::string spelled;
        spelled.reserve(hex.size() / 2);
        for (std::size_t at = 0; at + 1 < hex.size(); at += 2) spelled.push_back(static_cast<char>(nibble(hex[at]) << 4 | nibble(hex[at + 1])));
        return spelled;
    }

    // One unsequenced data packet from a client, dispatched by its message's code.
    void message(std::size_t client, std::string_view packet) {
        (void)client;   // every connection on the port is the one Account
        if (packet.size() <= sizeof(protocol::message_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::message_header::parse(bytes)->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2000): {
                if (packet.size() < fixed_size<protocol::order_entry_request_message>()) return;
                const auto& m = *protocol::order_entry_request_message::parse(bytes);
                if (!((static_cast<long long>(m.fields.order_entry_body.volume.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.volume.get().value()) <= 600))) { respond(to_nnfdirect_freeze_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!(static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 0 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3)) { respond(to_nnfdirect_book_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) <= 0))) { respond(to_nnfdirect_mit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 0))) { respond(to_nnfdirect_regular_lot_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 0))) { respond(to_nnfdirect_regular_lot_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 1 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 1))) { respond(to_nnfdirect_stop_loss_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 2147483647))) { respond(to_nnfdirect_stop_loss_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) <= 0))) { respond(to_nnfdirect_gtc_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.good_till_date.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.good_till_date.get().value()) <= 0))) { respond(to_nnfdirect_gtd_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) <= 0))) { respond(to_nnfdirect_aon_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) <= 0))) { respond(to_nnfdirect_mf_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                Order order{ numbered(), static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ };
                auto ipc = to_nnfdirect_order_entry(m, order);
                order.remaining = ipc.quantity.get().value();
                order.entered = m.fields;
                std::memcpy(&order.request, packet.data(), std::min(packet.size(), sizeof order.request));   // as much of it as arrived
                orders_[order.id] = order;
                references_[order.reference] = order.id;
                detail_ipc::emit_framed(emit_, 'N', ipc);
                return;
            }
            case static_cast<decltype(selector)>(2040): {
                if (packet.size() < fixed_size<protocol::order_modification_request_message>()) return;
                const auto& m = *protocol::order_modification_request_message::parse(bytes);
                if (!((static_cast<long long>(m.fields.order_entry_body.volume.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.volume.get().value()) <= 600))) { respond(to_nnfdirect_modification_freeze_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!(static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 0 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3)) { respond(to_nnfdirect_modification_book_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) <= 0))) { respond(to_nnfdirect_modification_mit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 0))) { respond(to_nnfdirect_modification_regular_lot_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 0))) { respond(to_nnfdirect_modification_regular_lot_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 1 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 1))) { respond(to_nnfdirect_modification_stop_loss_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 2147483647))) { respond(to_nnfdirect_modification_stop_loss_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) <= 0))) { respond(to_nnfdirect_modification_gtc_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.good_till_date.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.good_till_date.get().value()) <= 0))) { respond(to_nnfdirect_modification_gtd_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) <= 0))) { respond(to_nnfdirect_modification_aon_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) <= 0))) { respond(to_nnfdirect_modification_mf_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ })); return; }
                const auto key = static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value());
                const auto found = references_.find(key);
                if (found == references_.end()) return;
                const Order& replaced = orders_.at(found->second);
                Order order = replaced;
                order.replaced_id = replaced.id;
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                order.pending = static_cast<std::uint32_t>(2040);
                auto ipc = to_nnfdirect_order_modification(m, order);
                orders_[order.id] = order;
                references_[order.reference] = order.id;
                detail_ipc::emit_framed(emit_, 'M', ipc);
                return;
            }
            case static_cast<decltype(selector)>(2070): {
                if (packet.size() < fixed_size<protocol::order_cancellation_request_message>()) return;
                const auto& m = *protocol::order_cancellation_request_message::parse(bytes);
                const auto key = static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value());
                const auto found = references_.find(key);
                if (found == references_.end()) return;
                Order& order = orders_.at(found->second);
                order.pending = static_cast<std::uint32_t>(2070);
                auto ipc = to_nnfdirect_order_cancel(m, order);
                detail_ipc::emit_framed(emit_, 'C', ipc);
                return;
            }
            default:
                return;   // a message the order entry does not map
        }
    }

    // A response to the port's Account, whole: each session publishes it as it stands.
    // Every connection logged in on the port is told it, mirroring the Account (OUCH 5.0, 1.3); one
    // that has gone is not, and what the venue tells the Account while none is logged in goes nowhere.
    template <typename Response>
    void respond(const Response& response) {
        const auto* bytes = reinterpret_cast<const char*>(&response);
        for (const auto& held : clients_) held.second->session.message(bytes, response.header.message_length.get().value());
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
        // Served, its turns are counted from those it keeps, and next_id_ stays its first: the k-th
        // turn kept is k - 1 steps past it, so one started again never gives a number twice.
        if (kept_) return next_id_ + (kept_->next() - 1) * step_;
        const std::uint64_t id = next_id_;
        next_id_ += step_;
        return id;
    }

    Emit emit_;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
    struct Box { std::string broker, session_key, key, vector; std::int64_t counter; std::string additional; };   // a box as the venue declares it, its keys as bytes
    std::map<std::uint64_t, Box> boxes_;   // the boxes it admits, by Box Id
    std::size_t account_;   // the Account its port is bound to: the gateway's place among the venue's gateways
    std::map<std::uint64_t, Order> orders_;
    std::map<std::uint64_t, std::uint64_t> references_;   // each open order, by the reference the Account entered it under
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn
    std::optional<sim::restart::Numbers> kept_;   // where a served venue's gateway keeps the numbers it gives
};

}
