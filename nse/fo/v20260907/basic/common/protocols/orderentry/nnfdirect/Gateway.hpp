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
#include "protocols/orderentry/nnfdirect/messages/application/OrderEntryRequestMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/OrderModificationRequestMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/OrderCancellationRequestMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/OrderConfirmationMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/OrderModificationConfirmationMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/OrderResponseMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/InvalidMessageLengthResponseMessage.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/OrderCancellationConfirmationOrderEntryBody.hpp"
#include "protocols/orderentry/nnfdirect/messages/application/TradeConfirmationMessage.hpp"
#include "protocols/orderentry/nnfdirect/structs/MessageHeader.hpp"
#include "protocols/orderentry/nnfdirect/structs/MessageHeader.hpp"
#include "NnfSession.hpp"
#include "../../ipc/IpcBus.hpp"
#include "protocols/ipc/structs/NewOrderMessage.hpp"
#include "protocols/ipc/structs/ReplaceOrderMessage.hpp"
#include "protocols/ipc/structs/CancelOrderMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderAcceptedMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"

namespace sim::orderentry::nnfdirect {

namespace protocol = ::nseindia::nsefo::orderentry::nnfdirect::v9_50_basic;
namespace ipc_ns = ::nseindia::nsefo::basicmatchingengine::ipc::v2026_basic;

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
// and the user that owns it - the one the session entering it logged on as, wherever that user logs on next.
struct Order {
    std::uint64_t id = 0;
    std::uint64_t reference = 0;
    std::uint64_t remaining = 0;
    std::string account{};   // the user that owns it, who alone is told of it and acts on it
    protocol::order_entry_request_message::fields_type entered{};   // what the client entered it with, which a response restates
    protocol::order_entry_request_message request{};   // the request that admitted it, answered once the engine has it
    std::uint64_t executed = 0;   // the shares it has executed, which an intended size counts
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

// order_entry_request_message -> new_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_order_entry)
inline ipc_ns::new_order_message to_nnf_order_entry(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'B'; case 2: return 'S'; default: return 'B'; } }(m.fields.order_entry_body.buy_sell_indicator.get().value())));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(m.fields.order_entry_body.volume.get().value()));
    out.price.set(static_cast<long long>(m.fields.order_entry_body.price.get().value()) == 0 ? std::nullopt : std::make_optional<value_of<decltype(out.price)>>(static_cast<value_of<decltype(out.price)>>(m.fields.order_entry_body.price.get().value())));
    out.token.set(m.fields.order_entry_body.token_no.get().value());
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(((m.fields.order_entry_body.st_order_flags.has_ioc()) ? 1 : 0)));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_modification_request_message -> replace_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_order_modification)
inline ipc_ns::replace_order_message to_nnf_order_modification(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.token.set(order.entered.order_entry_body.token_no.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'B'; case 2: return 'S'; default: return 'B'; } }(order.entered.order_entry_body.buy_sell_indicator.get().value())));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(liable(static_cast<std::uint64_t>(m.fields.order_entry_body.volume.get().value()), order)));
    out.price.set(static_cast<long long>(m.fields.order_entry_body.price.get().value()) == 0 ? std::nullopt : std::make_optional<value_of<decltype(out.price)>>(static_cast<value_of<decltype(out.price)>>(m.fields.order_entry_body.price.get().value())));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(((m.fields.order_entry_body.st_order_flags.has_ioc()) ? 1 : 0)));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_cancellation_request_message -> cancel_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_order_cancel)
inline ipc_ns::cancel_order_message to_nnf_order_cancel(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_entry_request_message -> order_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_order_confirmation)
inline protocol::order_confirmation_message to_nnf_order_confirmation(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.id));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.total_volume_remaining.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    out.fields.order_entry_body.st_order_flags.set(m.fields.order_entry_body.st_order_flags.get().value());
    return out;
}

// order_modification_request_message -> order_modification_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_modification_confirmation)
inline protocol::order_modification_confirmation_message to_nnf_modification_confirmation(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_modification_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.id));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    out.fields.order_entry_body.st_order_flags.set(m.fields.order_entry_body.st_order_flags.get().value());
    return out;
}

// order_cancellation_request_message -> order_response_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_cancel_unknown)
inline protocol::order_response_message to_nnf_cancel_unknown(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16013));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_modification_unknown)
inline protocol::order_response_message to_nnf_modification_unknown(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16013));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_cancellation_request_message -> order_response_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_cancel_not_owned)
inline protocol::order_response_message to_nnf_cancel_not_owned(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16014));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_modification_not_owned)
inline protocol::order_response_message to_nnf_modification_not_owned(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16014));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_modification_side)
inline protocol::order_response_message to_nnf_modification_side(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16405));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_modification_request_message -> order_response_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_modification_contract)
inline protocol::order_response_message to_nnf_modification_contract(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16346));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_canceled_message -> order_cancellation_confirmation_order_entry_body  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_cancel_confirmation)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnf_cancel_confirmation(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    return out;
}

// order_eliminated_message -> order_cancellation_confirmation_order_entry_body  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_eliminated)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnf_eliminated(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.quantity.get().value()));
    return out;
}

// trade_message -> trade_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_trade_resting)
inline protocol::trade_confirmation_message to_nnf_trade_resting(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(0)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// trade_message -> trade_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_trade_aggressor)
inline protocol::trade_confirmation_message to_nnf_trade_aggressor(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(0)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// A request of the wrong length, returned as it came  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnf_wrong_length).
inline protocol::invalid_message_length_response_message to_nnf_wrong_length(std::string_view request) {
    protocol::invalid_message_length_response_message out{};
    std::memcpy(static_cast<void*>(&out), request.data(), std::min(request.size(), sizeof(out)));
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2322));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16573));
    return out;
}

// The order-entry gateway: Nse Nnf clients in, the Ipc to the engine out, and the engine's
// events back to the client each order belongs to. `Emit` is a callable(const char*, std::size_t)
// taking framed Ipc messages to the engine.
template <typename Emit>
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    // One of the venue's gateways, a gateway for each client. Each numbers the orders it admits
    // in an interleave of its own - the k-th of n gateways k, k + n, k + 2n ... - so no two of them
    // give one number, and none has to ask another what it gave. The simulator's own scheme:
    // Nasdaq's feeds show orders numbered by the engine as they arrive, not by any gateway.
    // A gateway on its own - a test's - numbers from one, as the one gateway does.
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1) : emit_(emit), next_id_(first), step_(step) {}

    // A login the gateway accepts; with none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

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
    // connection's: they are the user's it logs on as.
    std::size_t connect(Send send) {
        const auto client = next_client_++;
        clients_.emplace(client, std::make_unique<Client>(*this, client, std::move(send)));
        return client;
    }

    // A client that has gone: its session is over, and what it held is let go. Whatever it
    // left resting stays in the book - a venue does not cancel an order because a line
    // dropped - and stays its user's: answers about it reach whichever connections are
    // logged on as that user, none while none is, and the user logging on again finds it.
    void disconnect(std::size_t client) { clients_.erase(client); }

    void on_bytes(std::size_t client, const char* data, std::size_t length) {
        if (const auto held = clients_.find(client); held != clients_.end()) {
            held->second->session.on_bytes(data, length);
        }
    }

    std::size_t open_orders() const { return orders_.size(); }

    // The engine's order_canceled_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_canceled_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_cancel_confirmation(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_eliminated(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_trade_resting(m, found->second));
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_trade_aggressor(m, found->second));
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        { auto& last = accepted_[(m.order_id.get().value() - kStream) % step_]; last = std::max<std::uint64_t>(last, m.order_id.get().value()); }
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_order_confirmation(found->second.request, found->second));
    }

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_modification_confirmation(found->second.replace, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
    }

private:
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        std::string user{};   // the user it logged on as, who owns what it enters and is told of it: none until it does
        nnf::Session<Send, Client> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session(send, *this) {}

        std::optional<nnf::status> login(auto username, auto password) {
            const auto refused = gateway.login(username, password);
            if (!refused && gateway.logged_on(Gateway::named(username)) >= 1) return static_cast<nnf::status>(16004);   // its user holds the most sessions here the gateway allows one user
            if (!refused) user = Gateway::named(username);   // the user it logged on as, who owns what it enters
            return refused;
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        std::optional<nnf::status> registration(auto box_id) { return gateway.registration(box_id, session); }
        std::optional<nnf::status> box(auto box_id, auto broker_id, auto session_key) const { return gateway.box(box_id, broker_id, session_key); }
        void logout() {}   // its trader signed off: its box stays signed on, and its connection open
        void ended() {}   // its box's session is over: signed off for a message failing its check
    };

    // A user as text, whatever the protocol presents it as: the owner its orders are kept under.
    static std::string named(auto value) {
        if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
        else return std::string(value);
    }

    // A login is refused with the reason the exchange states, or the first the model gives.
    std::optional<nnf::status> login(auto username, auto password) const {
        if (credentials_.empty()) return std::nullopt;
        // Credentials are configured as text, whatever the protocol presents them as.
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = credentials_.find(named(username));
        if (found != credentials_.end() && found->second == named(password)) return std::nullopt;
        return static_cast<nnf::status>(16006);
    }

    // The sessions at this gateway logged on as a user: what its limit on one user's logins counts.
    std::size_t logged_on(std::string_view user) const {
        std::size_t sessions = 0;
        for (const auto& held : clients_) if (held.second->user == user) ++sessions;
        return sessions;
    }

    // A box's registration, in the clear: admitted where the venue declares the box, which keys its connection with
    // the box's keys - everything after the registration's answer is sealed with them - and refused otherwise.
    std::optional<nnf::status> registration(auto box_id, auto& session) const {
        const auto found = boxes_.find(static_cast<std::uint64_t>(box_id));
        if (found == boxes_.end()) return static_cast<nnf::status>(16006);
        const Box& box = found->second;
        if (!session.key(box.key, box.vector, box.counter, box.additional)) return static_cast<nnf::status>(16006);   // keys the library refuses: nothing goes out unsealed
        return std::nullopt;
    }

    // A box's sign on, sealed: admitted where it names a box the venue declares, with the broker and session key
    // the box is declared with.
    std::optional<nnf::status> box(auto box_id, auto broker_id, auto session_key) const {
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = boxes_.find(static_cast<std::uint64_t>(box_id));
        if (found != boxes_.end() && found->second.broker == named(broker_id) && found->second.session_key == named(session_key)) return std::nullopt;
        return static_cast<nnf::status>(16006);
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
        const std::string account = clients_.at(client)->user;   // the user its session logged on as: what it names and enters is that user's
        if (packet.size() <= sizeof(protocol::message_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::message_header::parse(bytes + 6)->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2000): {
                if (packet.size() != fixed_size<protocol::order_entry_request_message>()) {
                    if (packet.size() <= sizeof(protocol::invalid_message_length_response_message)) { respond(account, to_nnf_wrong_length(packet)); }   // one longer than the venue's longest message is returned by nothing
                    return;
                }
                const auto& m = *protocol::order_entry_request_message::parse(bytes);
                Order order{ numbered(), static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account };
                order.reference = static_cast<decltype(order.reference)>(order.id);   // the number the venue gave it, which its client names it by
                auto ipc = to_nnf_order_entry(m, order);
                order.remaining = ipc.quantity.get().value();
                order.entered = m.fields;
                std::memcpy(&order.request, packet.data(), std::min(packet.size(), sizeof order.request));   // as much of it as arrived
                orders_[order.id] = order;
                references_[Named{ order.account, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'N', ipc);
                return;
            }
            case static_cast<decltype(selector)>(2040): {
                if (packet.size() != fixed_size<protocol::order_modification_request_message>()) {
                    if (packet.size() <= sizeof(protocol::invalid_message_length_response_message)) { respond(account, to_nnf_wrong_length(packet)); }   // one longer than the venue's longest message is returned by nothing
                    return;
                }
                const auto& m = *protocol::order_modification_request_message::parse(bytes);
                const auto key = static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value());
                const auto found = references_.find(Named{ account, key });
                if (found == references_.end()) {
                    if (anothers(key, account)) { respond(account, to_nnf_modification_not_owned(m, Order{ 0, key, 0, account })); return; }   // another user's order
                    respond(account, to_nnf_modification_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                const Order& replaced = orders_.at(found->second);
                Order order = replaced;
                if (m.fields.order_entry_body.buy_sell_indicator.get().value() != order.entered.order_entry_body.buy_sell_indicator.get().value()) { respond(account, to_nnf_modification_side(m, order)); return; }   // it may not be changed: the order stands
                if (m.fields.order_entry_body.token_no.get().value() != order.entered.order_entry_body.token_no.get().value()) { respond(account, to_nnf_modification_contract(m, order)); return; }   // it may not be changed: the order stands
                order.replaced_id = replaced.id;
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                auto ipc = to_nnf_order_modification(m, order);
                order.remaining = ipc.quantity.get().value();
                orders_[order.id] = order;
                references_[Named{ order.account, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'M', ipc);
                return;
            }
            case static_cast<decltype(selector)>(2070): {
                if (packet.size() != fixed_size<protocol::order_cancellation_request_message>()) {
                    if (packet.size() <= sizeof(protocol::invalid_message_length_response_message)) { respond(account, to_nnf_wrong_length(packet)); }   // one longer than the venue's longest message is returned by nothing
                    return;
                }
                const auto& m = *protocol::order_cancellation_request_message::parse(bytes);
                const auto key = static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value());
                const auto found = references_.find(Named{ account, key });
                if (found == references_.end()) {
                    if (anothers(key, account)) { respond(account, to_nnf_cancel_not_owned(m, Order{ 0, key, 0, account })); return; }   // another user's order
                    respond(account, to_nnf_cancel_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                const Order& order = orders_.at(found->second);
                auto ipc = to_nnf_order_cancel(m, order);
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

    // A response about an order, told to every connection logged on as the user that owns it, and to no other.
    template <typename Response>
    void respond(const std::string& owner, const Response& response) {
        const auto* bytes = reinterpret_cast<const char*>(&response);
        for (const auto& held : clients_) if (held.second->user == owner) held.second->session.message(bytes, response.header.message_length.get().value());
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
        orders_.erase(found);
    }

    // The number of the next order admitted, and the gateway's next after it.
    std::uint64_t numbered() {
        const std::uint64_t id = next_id_;
        next_id_ += step_;
        return kStream + id;
    }

    // Is a number another user's: one of an order held here for another user, or one another gateway gave - of another turn
    // of the interleave, up to the last the engine accepted an order of that turn under? Past it, no order has it yet. Whose
    // order another gateway's is, this one does not know.
    bool anothers(std::uint64_t number, const std::string& account) const {
        if (const auto held = orders_.find(number); held != orders_.end()) { return held->second.account != account; }
        if (number <= kStream) { return false; }
        const auto turn = (number - kStream) % step_;
        const auto last = accepted_.find(turn);
        return turn != next_id_ % step_ && last != accepted_.end() && number <= last->second;
    }

    Emit emit_;
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
    struct Box { std::string broker, session_key, key, vector; std::int64_t counter; std::string additional; };   // a box as the venue declares it, its keys as bytes
    std::map<std::uint64_t, Box> boxes_;   // the boxes it admits, by Box Id
    // The states both ways reach, one writing: each kept by the one thread that owns this gateway and runs both ways, so none needs a lock or a fence.
    // Orders: in by Store, FindOrder, MarkOrder; out by Respond; read In and Out, written In and Out.
    std::map<std::uint64_t, Order> orders_;
    using Named = std::pair<std::string, std::uint64_t>;   // what names an order: the user that owns it, and its reference among that user's
    std::map<Named, std::uint64_t> references_;   // each open order, by its user and the reference the user entered it under
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn
    static constexpr std::uint64_t kStream = 100000000000000u;   // stream 1, ahead of the 14 digits of an order's sequence number
    std::map<std::uint64_t, std::uint64_t> accepted_;   // the last number the engine accepted of each gateway's, by its turn of the interleave
};

}
