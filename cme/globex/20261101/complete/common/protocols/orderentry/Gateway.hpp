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
#include "external/ilink3-sbe/v8.9/messages/application/NewOrderSingle.hpp"
#include "external/ilink3-sbe/v8.9/messages/application/OrderCancelRequest.hpp"
#include "external/ilink3-sbe/v8.9/messages/application/ExecutionReportNew.hpp"
#include "external/ilink3-sbe/v8.9/messages/application/ExecutionReportCancel.hpp"
#include "external/ilink3-sbe/v8.9/messages/application/ExecutionReportElimination.hpp"
#include "external/ilink3-sbe/v8.9/messages/application/ExecutionReportReject.hpp"
#include "external/ilink3-sbe/v8.9/messages/application/ExecutionReportTradeOutright.hpp"
#include "external/ilink3-sbe/v8.9/structs/SimpleOpenFramingHeader.hpp"
#include "external/ilink3-sbe/v8.9/structs/SimpleOpenFramingHeader.hpp"
#include "ILink3Session.hpp"
#include "../ipc/IpcBus.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v1.0/structs/OrderAcceptedMessage.hpp"

namespace sim::orderentry {

namespace protocol = ::cme::ilink3::v9;
namespace ipc_ns = ::cme::matchingengine::v0;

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
    std::string reference;
    std::uint64_t remaining = 0;
    std::size_t account = 0;
    protocol::new_order_single::fields_type entered{};   // what the client entered it with, which a response restates
    protocol::new_order_single request{};   // the request that admitted it, answered once the engine has it
    std::string firm{};   // the firm its client was admitted under, which the engine is told
};

// new_order_single -> new_order_message  (CmeGlobex.Ipc.Transforms.xml: ilink3_new_order)
inline ipc_ns::new_order_message to_ilink3_new_order(const protocol::new_order_single& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.firm.set(std::string_view{order.firm});
    out.side.set(static_cast<value_of<decltype(out.side)>>(m.fields.side.get().value()));
    out.quantity.set(m.fields.order_qty.get().value());
    out.price.set(m.fields.price_optional.get().value_or(decltype(m.fields.price_optional)::null_value));
    out.security_id.set(m.fields.security_id.get().value());
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>(static_cast<char>(m.fields.ord_type.get().value())));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](auto value) { switch (static_cast<long long>(value)) { case 255: return 0; case 0: return 0; case 1: return 1; case 3: return 3; case 4: return 4; case 6: return 6; case 99: return 99; default: return 0; } }(m.fields.time_in_force.get().value_or(decltype(m.fields.time_in_force)::null_value))));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_cancel_request -> cancel_order_message  (CmeGlobex.Ipc.Transforms.xml: ilink3_order_cancel)
inline ipc_ns::cancel_order_message to_ilink3_order_cancel(const protocol::order_cancel_request& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.security_id.set(m.fields.security_id.get().value());
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// new_order_single -> execution_report_new  (CmeGlobex.Ipc.Transforms.xml: ilink3_new)
inline protocol::execution_report_new to_ilink3_new(const protocol::new_order_single& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_new out{};
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(order.id));
    out.fields.exec_id.set(std::to_string(report));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.price.set(m.fields.price_optional.get().value_or(decltype(m.fields.price_optional)::null_value));
    out.fields.order_qty.set(m.fields.order_qty.get().value());
    out.fields.security_id.set(m.fields.security_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(m.fields.side.get().value()));
    out.fields.sender_id.set(m.fields.sender_id.get().value());
    out.fields.location.set(m.fields.location.get().value());
    out.fields.party_details_list_req_id.set(m.fields.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(m.fields.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(m.fields.manual_order_indicator.get().value()));
    return out;
}

// order_canceled_message -> execution_report_cancel  (CmeGlobex.Ipc.Transforms.xml: ilink3_cancel)
inline protocol::execution_report_cancel to_ilink3_cancel(const ipc_ns::order_canceled_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_cancel out{};
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(order.id));
    out.fields.exec_id.set(std::to_string(report));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.order_qty.set(order.entered.order_qty.get().value());
    out.fields.sender_id.set(order.entered.sender_id.get().value());
    out.fields.location.set(order.entered.location.get().value());
    out.fields.party_details_list_req_id.set(order.entered.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(order.entered.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(order.entered.manual_order_indicator.get().value()));
    out.fields.security_id.set(m.security_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(m.side.get().value()));
    out.fields.price.set(m.price.get().value());
    return out;
}

// order_eliminated_message -> execution_report_elimination  (CmeGlobex.Ipc.Transforms.xml: ilink3_elimination)
inline protocol::execution_report_elimination to_ilink3_elimination(const ipc_ns::order_eliminated_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_elimination out{};
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(order.id));
    out.fields.exec_id.set(std::to_string(report));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.order_qty.set(order.entered.order_qty.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(order.entered.time_in_force.get().value_or(decltype(order.entered.time_in_force)::null_value)));
    out.fields.sender_id.set(order.entered.sender_id.get().value());
    out.fields.location.set(order.entered.location.get().value());
    out.fields.party_details_list_req_id.set(order.entered.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(order.entered.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(order.entered.manual_order_indicator.get().value()));
    out.fields.security_id.set(m.security_id.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(m.side.get().value()));
    out.fields.price.set(m.price.get().value());
    return out;
}

// order_refused_message -> execution_report_reject  (CmeGlobex.Ipc.Transforms.xml: ilink3_reject)
inline protocol::execution_report_reject to_ilink3_reject(const ipc_ns::order_refused_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_reject out{};
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(order.id));
    out.fields.exec_id.set(std::to_string(report));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.price_optional.set(order.entered.price_optional.get());
    out.fields.order_qty.set(order.entered.order_qty.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(order.entered.time_in_force.get().value_or(decltype(order.entered.time_in_force)::null_value)));
    out.fields.sender_id.set(order.entered.sender_id.get().value());
    out.fields.location.set(order.entered.location.get().value());
    out.fields.party_details_list_req_id.set(order.entered.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(order.entered.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(order.entered.manual_order_indicator.get().value()));
    out.fields.security_id.set(m.security_id.get().value());
    out.fields.ord_rej_reason.set(static_cast<value_of<decltype(out.fields.ord_rej_reason)>>(static_cast<long long>(m.refusal_reason.get().value())));
    return out;
}

// new_order_single -> execution_report_reject  (CmeGlobex.Ipc.Transforms.xml: ilink3_reject_unreached)
inline protocol::execution_report_reject to_ilink3_reject_unreached(const protocol::new_order_single& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_reject out{};
    out.fields.exec_id.set(std::to_string(report));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.ord_rej_reason.set(static_cast<value_of<decltype(out.fields.ord_rej_reason)>>(2047));
    out.fields.price_optional.set(m.fields.price_optional.get());
    out.fields.order_qty.set(m.fields.order_qty.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(m.fields.side.get().value()));
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(m.fields.time_in_force.get().value_or(decltype(m.fields.time_in_force)::null_value)));
    out.fields.sender_id.set(m.fields.sender_id.get().value());
    out.fields.location.set(m.fields.location.get().value());
    out.fields.party_details_list_req_id.set(m.fields.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(m.fields.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(m.fields.manual_order_indicator.get().value()));
    out.fields.security_id.set(m.fields.security_id.get().value());
    return out;
}

// trade_message -> execution_report_trade_outright  (CmeGlobex.Ipc.Transforms.xml: ilink3_trade_resting)
inline protocol::execution_report_trade_outright to_ilink3_trade_resting(const ipc_ns::trade_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_trade_outright out{};
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(order.id));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.exec_id.set(std::to_string(report));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.aggressor_indicator.set(static_cast<value_of<decltype(out.fields.aggressor_indicator)>>(0));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.price.set(order.entered.price_optional.get().value_or(decltype(order.entered.price_optional)::null_value));
    out.fields.order_qty.set(order.entered.order_qty.get().value());
    out.fields.sender_id.set(order.entered.sender_id.get().value());
    out.fields.location.set(order.entered.location.get().value());
    out.fields.party_details_list_req_id.set(order.entered.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(order.entered.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(order.entered.manual_order_indicator.get().value()));
    out.fields.sec_exec_id.set(static_cast<value_of<decltype(out.fields.sec_exec_id)>>(m.trade_number.get().value()));
    out.fields.md_trade_entry_id.set(m.match_event.get().value());
    out.fields.side_trade_id.set(m.trade_number.get().value());
    out.fields.security_id.set(m.security_id.get().value());
    out.fields.last_px.set(m.price.get().value());
    out.fields.last_qty.set(m.quantity.get().value());
    protocol::start_group_write(out).start_fills().fill_px(m.price.get().value()).fill_qty(m.quantity.get().value()).fill_yield_type({}).end_fills().start_outright_order_events().end_outright_order_events();
    return out;
}

// trade_message -> execution_report_trade_outright  (CmeGlobex.Ipc.Transforms.xml: ilink3_trade_aggressor)
inline protocol::execution_report_trade_outright to_ilink3_trade_aggressor(const ipc_ns::trade_message& m, const Order& order, std::uint64_t report) {
    (void)m;
    (void)order;
    protocol::execution_report_trade_outright out{};
    out.fields.order_id.set(static_cast<value_of<decltype(out.fields.order_id)>>(order.id));
    out.fields.clordid.set(std::string_view{order.reference});
    out.fields.transact_time.set(static_cast<value_of<decltype(out.fields.transact_time)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.sending_time_epoch.set(static_cast<value_of<decltype(out.fields.sending_time_epoch)>>(static_cast<std::uint64_t>(send_time_nanos())));
    out.fields.exec_id.set(std::to_string(report));
    out.fields.poss_retrans_flag.set(static_cast<value_of<decltype(out.fields.poss_retrans_flag)>>(0));
    out.fields.aggressor_indicator.set(static_cast<value_of<decltype(out.fields.aggressor_indicator)>>(1));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(order.entered.side.get().value()));
    out.fields.price.set(order.entered.price_optional.get().value_or(decltype(order.entered.price_optional)::null_value));
    out.fields.order_qty.set(order.entered.order_qty.get().value());
    out.fields.sender_id.set(order.entered.sender_id.get().value());
    out.fields.location.set(order.entered.location.get().value());
    out.fields.party_details_list_req_id.set(order.entered.party_details_list_req_id.get().value());
    out.fields.order_request_id.set(order.entered.order_request_id.get().value());
    out.fields.manual_order_indicator.set(static_cast<value_of<decltype(out.fields.manual_order_indicator)>>(order.entered.manual_order_indicator.get().value()));
    out.fields.sec_exec_id.set(static_cast<value_of<decltype(out.fields.sec_exec_id)>>(m.trade_number.get().value()));
    out.fields.md_trade_entry_id.set(m.match_event.get().value());
    out.fields.side_trade_id.set(m.trade_number.get().value());
    out.fields.security_id.set(m.security_id.get().value());
    out.fields.last_px.set(m.price.get().value());
    out.fields.last_qty.set(m.quantity.get().value());
    protocol::start_group_write(out).start_fills().fill_px(m.price.get().value()).fill_qty(m.quantity.get().value()).fill_yield_type({}).end_fills().start_outright_order_events().end_outright_order_events();
    return out;
}

// The order-entry gateway: Cme iLink3 clients in, the Ipc to the engine out, and the engine's
// events back to the client each order belongs to. `Emit` is a callable(const char*, std::size_t)
// taking framed Ipc messages to the engine.
template <typename Emit>
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    // One of the venue's gateways, a gateway for each engine. Each numbers the orders it admits
    // in an interleave of its own - the k-th of n gateways k, k + n, k + 2n ... - so no two of them
    // give one number, and none has to ask another what it gave. The simulator's own scheme:
    // Nasdaq's feeds show orders numbered by the engine as they arrive, not by any gateway.
    // A gateway on its own - a test's - numbers from one, as the one gateway does.
    // Its place in that interleave is its port's too, and so names the Account the port is bound to.
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1) : emit_(emit), account_(first), next_id_(first), step_(step) {}

    // A login the gateway accepts; with none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A market segment whose engine it reaches, where it reaches some alone; it reaches every one while it is told
    // none. An order for an instrument of another it answers itself, and nothing of it reaches an engine.
    void reach(std::size_t segment) { reached_.push_back(segment); }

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

    // The engine's order_canceled_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_canceled_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ilink3_cancel(m, found->second, ++reports_));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ilink3_elimination(m, found->second, ++reports_));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ilink3_reject(m, found->second, ++reports_));
        close(m.order_id.get().value());
    }

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(to_ilink3_trade_resting(m, found->second, ++reports_));
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(to_ilink3_trade_aggressor(m, found->second, ++reports_));
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ilink3_new(found->second.request, found->second, ++reports_));
    }

private:
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        std::string firm{};   // the firm it was admitted under, none until it is
        ilink3::Session<Send, Client, sim::clock::Nanos> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session(send, *this) {}

        std::optional<ilink3::status> login(auto username, auto password) {
            const auto refused = gateway.login(username, password);
            if (!refused) firm = std::string(password);   // the firm Cme admitted the client under
            return refused;
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        void logout() { lost = true; }   // the session is over: logged out, or its login refused
        void silent() { lost = true; }   // heard nothing for longer than the session allows
        bool lost = false;
    };

    // A login is refused with the reason the exchange states, or the first the model gives.
    std::optional<ilink3::status> login(auto username, auto password) const {
        if (credentials_.empty()) return std::nullopt;
        // Credentials are configured as text, whatever the protocol presents them as.
        const auto named = [](auto value) {
            if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
            else return std::string(value);
        };
        const auto found = credentials_.find(named(username));
        if (found != credentials_.end() && found->second == named(password)) return std::nullopt;
        return static_cast<ilink3::status>(10);
    }

    // One unsequenced data packet from a client, dispatched by its message's code.
    void message(std::size_t client, std::string_view packet) {
        if (packet.size() <= sizeof(protocol::simple_open_framing_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::message_header::parse(bytes + 4)->template_id.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(514): {
                if (packet.size() < fixed_size<protocol::new_order_single>()) return;
                const auto& m = *protocol::new_order_single::parse(bytes);
                if (!([this](std::size_t segment) { return segment < sim::segments && (reached_.empty() || std::find(reached_.begin(), reached_.end(), segment) != reached_.end()); }(sim::segment_of(static_cast<std::int32_t>(m.fields.security_id.get().value()))))) { respond(to_ilink3_reject_unreached(m, Order{ 0, std::string(m.fields.clordid.get_trimmed().value()), 0, account_ }, ++reports_)); return; }
                Order order{ numbered(), std::string(m.fields.clordid.get_trimmed().value()), 0, account_ };
                order.firm = clients_.at(client)->firm;
                auto ipc = to_ilink3_new_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.entered = m.fields;
                std::memcpy(&order.request, packet.data(), std::min(packet.size(), sizeof order.request));   // as much of it as arrived
                orders_[order.id] = order;
                references_[order.reference] = order.id;
                detail_ipc::emit_framed(emit_, 'N', ipc);
                return;
            }
            case static_cast<decltype(selector)>(516): {
                if (packet.size() < fixed_size<protocol::order_cancel_request>()) return;
                const auto& m = *protocol::order_cancel_request::parse(bytes);
                const auto key = std::string(m.fields.clordid.get_trimmed().value());
                const auto found = references_.find(key);
                if (found == references_.end()) return;
                const Order& order = orders_.at(found->second);
                auto ipc = to_ilink3_order_cancel(m, order);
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
    std::size_t account_;   // the Account its port is bound to: the gateway's place among the venue's gateways
    // The states both ways reach, one writing: each kept by the one thread that owns this gateway and runs both ways, so none needs a lock or a fence.
    // Orders: in by Store, FindOrder, MarkOrder; out by Respond; read In and Out, written In and Out.
    std::map<std::uint64_t, Order> orders_;
    std::map<std::string, std::uint64_t> references_;   // each open order, by the reference the Account entered it under
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn
    std::uint64_t reports_ = 0;   // the reports sent, each numbered as it goes: none shares a number
    std::vector<std::size_t> reached_;   // the market segments whose engines it reaches; every one while none is said
};

}
