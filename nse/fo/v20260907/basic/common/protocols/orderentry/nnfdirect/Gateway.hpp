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
#include "messages/OrderModificationConfirmationMessage.hpp"
#include "messages/OrderCancellationConfirmationOrderEntryBody.hpp"
#include "messages/TradeConfirmationMessage.hpp"
#include "structs/MessageHeader.hpp"
#include "structs/MessageHeader.hpp"
#include "NnfSession.hpp"
#include "../../ipc/IpcBus.hpp"
#include "../../ipc/structs/NewOrderMessage.hpp"
#include "../../ipc/structs/ReplaceOrderMessage.hpp"
#include "../../ipc/structs/CancelOrderMessage.hpp"
#include "../../ipc/structs/OrderCanceledMessage.hpp"
#include "../../ipc/structs/OrderEliminatedMessage.hpp"
#include "../../ipc/structs/TradeMessage.hpp"
#include "../../ipc/structs/OrderAcceptedMessage.hpp"
#include "../../ipc/structs/OrderReplacedMessage.hpp"

namespace sim::orderentry::nnfdirect {

namespace protocol = ::nse::nsefo::orderentry::nnfdirect::v9_50_basic;
namespace ipc_ns = ::nse::nsefo::basicmatchingengine::ipc::v2026_basic;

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

// order_entry_request_message -> new_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_order_entry)
inline ipc_ns::new_order_message to_nnfdirect_order_entry(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> replace_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_order_modification)
inline ipc_ns::replace_order_message to_nnfdirect_order_modification(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_cancellation_request_message -> cancel_order_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_order_cancel)
inline ipc_ns::cancel_order_message to_nnfdirect_order_cancel(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_entry_request_message -> order_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_order_confirmation)
inline protocol::order_confirmation_message to_nnfdirect_order_confirmation(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_modification_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_modification_confirmation)
inline protocol::order_modification_confirmation_message to_nnfdirect_modification_confirmation(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_canceled_message -> order_cancellation_confirmation_order_entry_body  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_cancel_confirmation)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnfdirect_cancel_confirmation(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    return out;
}

// order_eliminated_message -> order_cancellation_confirmation_order_entry_body  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_eliminated)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnfdirect_eliminated(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.quantity.get().value()));
    return out;
}

// trade_message -> trade_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_trade_resting)
inline protocol::trade_confirmation_message to_nnfdirect_trade_resting(const ipc_ns::trade_message& m, const Order& order) {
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

// trade_message -> trade_confirmation_message  (NseFo.Basic.v20260907.Ipc.Transforms.xml: nnfdirect_trade_aggressor)
inline protocol::trade_confirmation_message to_nnfdirect_trade_aggressor(const ipc_ns::trade_message& m, const Order& order) {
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
    // Its place in that interleave is its port's too, and so names the Account the port is bound to.
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1) : emit_(emit), account_(first), next_id_(first), step_(step) {}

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

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) respond(to_nnfdirect_modification_confirmation(found->second.replace, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
    }

private:
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        nnf::Session<Send, Client> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session(send, *this) {}

        std::optional<nnf::status> login(auto username, auto password) {
            return gateway.login(username, password);
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        std::optional<nnf::status> registration(auto box_id) { return gateway.registration(box_id, session); }
        std::optional<nnf::status> box(auto box_id, auto broker_id, auto session_key) const { return gateway.box(box_id, broker_id, session_key); }
        void logout() {}   // its trader signed off: its box stays signed on, and its connection open
        void ended() {}   // its box's session is over: signed off for a message failing its check
    };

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
        (void)client;   // every connection on the port is the one Account
        if (packet.size() <= sizeof(protocol::message_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::message_header::parse(bytes + 6)->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2000): {
                if (packet.size() < fixed_size<protocol::order_entry_request_message>()) return;
                const auto& m = *protocol::order_entry_request_message::parse(bytes);
                Order order{ numbered(), static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account_ };
                order.reference = static_cast<decltype(order.reference)>(order.id);   // the number the venue gave it, which its client names it by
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
                const auto key = static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value());
                const auto found = references_.find(key);
                if (found == references_.end()) return;
                const Order& replaced = orders_.at(found->second);
                Order order = replaced;
                order.replaced_id = replaced.id;
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                auto ipc = to_nnfdirect_order_modification(m, order);
                order.remaining = ipc.quantity.get().value();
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
                const Order& order = orders_.at(found->second);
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
};

}
