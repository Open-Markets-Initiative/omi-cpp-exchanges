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
#include <deque>
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderEntryRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderModificationRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/PriceModificationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderCancellationRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/KillSwitchRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderConfirmationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderResponseMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderCancellationConfirmationOrderEntryBody.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/InvalidMessageLengthResponseMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderModificationConfirmationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/TradeConfirmationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/MessageHeader.hpp"
#include "external/orderentry-nnfdirect/v9.50/structs/MessageHeader.hpp"
#include "NnfDirectSession.hpp"
#include "NnfRouterSession.hpp"
#include "../../ipc/IpcBus.hpp"
#include "../../../restart/Restart.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderTriggeredMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/OrderAcceptedMessage.hpp"
#include "internal/matchingengine-ipc/v2026.session/structs/PhaseAnnouncedMessage.hpp"

namespace sim::orderentry::nnfdirect {

namespace protocol = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;
namespace ipc_ns = ::nseindia::nsefo::matchingengine::ipc::v2026_session;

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
    bool traded = false;   // has it traded, so that once closed it is kept for a broken trade's answer
    protocol::order_entry_request_message::fields_type entered{};   // what the client entered it with, which a response restates
    protocol::order_entry_request_message request{};   // the request that admitted it, answered once the engine has it
    char side = 0;   // the side the engine was told it is on, as the Ipc says it
    std::uint64_t executed = 0;   // the shares it has executed, which an intended size counts
    std::uint64_t activity = 0;   // when it was last acted on, as the engine's event says, and later than the time before: what names its last activity
    std::uint64_t entry_time = 0;   // when the engine accepted it
    std::uint32_t pending = 0;   // the code of the request last acting on it, which tells its answers apart
    std::string client{};   // the username of the client that entered it, whose risk controls count it
    long double valued = 0;   // the price its open shares are valued at by its client's exposure: the Ipc's, or a market order's at its security's declared price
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

// order_entry_request_message -> new_order_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_order_entry)
inline ipc_ns::new_order_message to_nnf_order_entry(const protocol::order_entry_request_message& m, const Order& order) {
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
    out.self_match_action.set(static_cast<value_of<decltype(out.self_match_action)>>(((m.fields.order_entry_body.additional_order_flags.has_stpc()) ? 'W' : 'O')));
    out.client.set(m.fields.order_entry_body.account_number.get().value());
    out.member.set(m.fields.order_entry_body.broker_id.get().value());
    out.owner_group.set(static_cast<value_of<decltype(out.owner_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const auto held = m.fields.order_entry_body.pan.get().value(); std::string_view text{held}; if (text.empty() || text == "PAN_EXEMPT") return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_modification_request_message -> replace_order_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_order_modification)
inline ipc_ns::replace_order_message to_nnf_order_modification(const protocol::order_modification_request_message& m, const Order& order) {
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
    out.self_match_action.set(static_cast<value_of<decltype(out.self_match_action)>>(((m.fields.order_entry_body.additional_order_flags.has_stpc()) ? 'W' : 'O')));
    out.client.set(m.fields.order_entry_body.account_number.get().value());
    out.member.set(m.fields.order_entry_body.broker_id.get().value());
    out.owner_group.set(static_cast<value_of<decltype(out.owner_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const auto held = m.fields.order_entry_body.pan.get().value(); std::string_view text{held}; if (text.empty() || text == "PAN_EXEMPT") return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// price_modification_message -> replace_order_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification)
inline ipc_ns::replace_order_message to_nnf_price_modification(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.token.set(order.entered.order_entry_body.token_no.get().value());
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(order.remaining));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(0));
    out.disclosed_quantity.set(static_cast<value_of<decltype(out.disclosed_quantity)>>(std::min<std::uint64_t>(static_cast<std::uint64_t>((order.replaced_id != 0 ? static_cast<value_of<decltype(out.disclosed_quantity)>>(order.replace.fields.order_entry_body.disclosed_volume.get().value()) : static_cast<value_of<decltype(out.disclosed_quantity)>>(order.entered.order_entry_body.disclosed_volume.get().value()))), order.remaining)));
    out.trigger_price.set(static_cast<value_of<decltype(out.trigger_price)>>(0));
    out.client.set(order.entered.order_entry_body.account_number.get().value());
    out.member.set(order.entered.order_entry_body.broker_id.get().value());
    out.side.set(static_cast<value_of<decltype(out.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 1: return 'B'; case 2: return 'S'; default: return 'B'; } }(order.entered.order_entry_body.buy_sell_indicator.get().value())));
    out.price.set(static_cast<value_of<decltype(out.price)>>(m.fields.price.get().value()));
    out.self_match_action.set(static_cast<value_of<decltype(out.self_match_action)>>(((order.entered.order_entry_body.additional_order_flags.has_stpc()) ? 'W' : 'O')));
    out.owner_group.set(static_cast<value_of<decltype(out.owner_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const auto held = order.entered.order_entry_body.pan.get().value(); std::string_view text{held}; if (text.empty() || text == "PAN_EXEMPT") return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_cancellation_request_message -> cancel_order_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_order_cancel)
inline ipc_ns::cancel_order_message to_nnf_order_cancel(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.token.set(order.entered.order_entry_body.token_no.get().value());
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// kill_switch_request_message -> cancel_order_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_kill_switch)
inline ipc_ns::cancel_order_message to_nnf_kill_switch(const protocol::kill_switch_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.token.set(order.entered.order_entry_body.token_no.get().value());
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// order_entry_request_message -> order_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_order_confirmation)
inline protocol::order_confirmation_message to_nnf_order_confirmation(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.id));
    out.fields.order_entry_body.entry_date_time.set(static_cast<value_of<decltype(out.fields.order_entry_body.entry_date_time)>>((nanoseconds_since_dos_epoch(order.entry_time, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_modified.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_modified)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    out.fields.order_entry_body.disclosed_volume.set(m.fields.order_entry_body.disclosed_volume.get().value());
    out.fields.order_entry_body.disclosed_volume_remaining.set(m.fields.order_entry_body.disclosed_volume.get().value());
    out.fields.order_entry_body.total_volume_remaining.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.contract_desc.instrument_name.set(m.fields.order_entry_body.contract_desc.instrument_name.get().value());
    out.fields.order_entry_body.contract_desc.symbol.set(m.fields.order_entry_body.contract_desc.symbol.get().value());
    out.fields.order_entry_body.contract_desc.expiry_date.set(m.fields.order_entry_body.contract_desc.expiry_date.get().value());
    out.fields.order_entry_body.contract_desc.strike_price.set(m.fields.order_entry_body.contract_desc.strike_price.get().value());
    out.fields.order_entry_body.contract_desc.option_type.set(static_cast<value_of<decltype(out.fields.order_entry_body.contract_desc.option_type)>>(m.fields.order_entry_body.contract_desc.option_type.get().value()));
    out.fields.order_entry_body.contract_desc.ca_level.set(m.fields.order_entry_body.contract_desc.ca_level.get().value());
    out.fields.order_entry_body.account_number.set(m.fields.order_entry_body.account_number.get().value());
    out.fields.order_entry_body.book_type.set(static_cast<value_of<decltype(out.fields.order_entry_body.book_type)>>(m.fields.order_entry_body.book_type.get().value()));
    out.fields.order_entry_body.trigger_price.set(m.fields.order_entry_body.trigger_price.get().value());
    out.fields.order_entry_body.st_order_flags.set(m.fields.order_entry_body.st_order_flags.get().value());
    out.fields.order_entry_body.branch_id.set(m.fields.order_entry_body.branch_id.get().value());
    out.fields.order_entry_body.trader_id.set(m.fields.order_entry_body.trader_id.get().value());
    out.fields.order_entry_body.broker_id.set(m.fields.order_entry_body.broker_id.get().value());
    out.fields.order_entry_body.open_close.set(m.fields.order_entry_body.open_close.get().value());
    out.fields.order_entry_body.settlor.set(m.fields.order_entry_body.settlor.get().value());
    out.fields.order_entry_body.pro_client_indicator.set(m.fields.order_entry_body.pro_client_indicator.get().value());
    out.fields.order_entry_body.nnf_field.set(static_cast<double>(m.fields.order_entry_body.nnf_field.get().value()));
    out.fields.order_entry_body.pan.set(m.fields.order_entry_body.pan.get().value());
    out.fields.order_entry_body.algo_id.set(m.fields.order_entry_body.algo_id.get().value());
    out.fields.order_entry_body.participant_type.set(static_cast<value_of<decltype(out.fields.order_entry_body.participant_type)>>(static_cast<char>(m.fields.order_entry_body.participant_type.get().value_or(decltype(m.fields.order_entry_body.participant_type)::null_value))));
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_freeze_rejection)
inline protocol::order_response_message to_nnf_freeze_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_freeze_rejection)
inline protocol::order_response_message to_nnf_modification_freeze_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_book_rejection)
inline protocol::order_response_message to_nnf_book_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_book_rejection)
inline protocol::order_response_message to_nnf_modification_book_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_mit_rejection)
inline protocol::order_response_message to_nnf_mit_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_mit_rejection)
inline protocol::order_response_message to_nnf_modification_mit_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_regular_lot_sl_rejection)
inline protocol::order_response_message to_nnf_regular_lot_sl_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_regular_lot_sl_rejection)
inline protocol::order_response_message to_nnf_modification_regular_lot_sl_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_regular_lot_trigger_rejection)
inline protocol::order_response_message to_nnf_regular_lot_trigger_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_regular_lot_trigger_rejection)
inline protocol::order_response_message to_nnf_modification_regular_lot_trigger_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_stop_loss_sl_rejection)
inline protocol::order_response_message to_nnf_stop_loss_sl_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_stop_loss_sl_rejection)
inline protocol::order_response_message to_nnf_modification_stop_loss_sl_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_stop_loss_trigger_rejection)
inline protocol::order_response_message to_nnf_stop_loss_trigger_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_stop_loss_trigger_rejection)
inline protocol::order_response_message to_nnf_modification_stop_loss_trigger_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_gtc_rejection)
inline protocol::order_response_message to_nnf_gtc_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_gtc_rejection)
inline protocol::order_response_message to_nnf_modification_gtc_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_gtd_rejection)
inline protocol::order_response_message to_nnf_gtd_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_gtd_rejection)
inline protocol::order_response_message to_nnf_modification_gtd_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_aon_rejection)
inline protocol::order_response_message to_nnf_aon_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_aon_rejection)
inline protocol::order_response_message to_nnf_modification_aon_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_mf_rejection)
inline protocol::order_response_message to_nnf_mf_rejection(const protocol::order_entry_request_message& m, const Order& order) {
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

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_mf_rejection)
inline protocol::order_response_message to_nnf_modification_mf_rejection(const protocol::order_modification_request_message& m, const Order& order) {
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

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_client_account_rejection)
inline protocol::order_response_message to_nnf_client_account_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16585));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_broker_account_rejection)
inline protocol::order_response_message to_nnf_broker_account_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16585));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_client_account_rejection)
inline protocol::order_response_message to_nnf_modification_client_account_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16632));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_broker_account_rejection)
inline protocol::order_response_message to_nnf_modification_broker_account_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16585));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_algorithm_market_rejection)
inline protocol::order_response_message to_nnf_algorithm_market_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16732));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_algorithm_unnamed_rejection)
inline protocol::order_response_message to_nnf_algorithm_unnamed_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16730));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_algorithm_named_rejection)
inline protocol::order_response_message to_nnf_algorithm_named_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16731));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_nnf_field_rejection)
inline protocol::order_response_message to_nnf_nnf_field_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16733));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_algorithm_market_rejection)
inline protocol::order_response_message to_nnf_modification_algorithm_market_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16732));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_algorithm_unnamed_rejection)
inline protocol::order_response_message to_nnf_modification_algorithm_unnamed_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16730));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_algorithm_named_rejection)
inline protocol::order_response_message to_nnf_modification_algorithm_named_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16731));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_nnf_field_rejection)
inline protocol::order_response_message to_nnf_modification_nnf_field_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16733));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_pan_rejection)
inline protocol::order_response_message to_nnf_pan_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17177));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_registered_rejection)
inline protocol::order_response_message to_nnf_registered_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17177));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_debarred_rejection)
inline protocol::order_response_message to_nnf_debarred_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16807));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_pan_rejection)
inline protocol::order_response_message to_nnf_modification_pan_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17177));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_registered_rejection)
inline protocol::order_response_message to_nnf_modification_registered_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17177));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_debarred_rejection)
inline protocol::order_response_message to_nnf_modification_debarred_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16807));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_suspended_rejection)
inline protocol::order_response_message to_nnf_suspended_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16798));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_suspended_rejection)
inline protocol::order_response_message to_nnf_modification_suspended_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16798));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_suspended_rejection)
inline protocol::order_response_message to_nnf_price_modification_suspended_rejection(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16798));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_cancellation_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_cancel_suspended_rejection)
inline protocol::order_response_message to_nnf_cancel_suspended_rejection(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16798));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_closeout_rejection)
inline protocol::order_response_message to_nnf_closeout_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16686));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_closeout_book_rejection)
inline protocol::order_response_message to_nnf_closeout_book_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16686));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_closeout_rejection)
inline protocol::order_response_message to_nnf_modification_closeout_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16686));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_closeout_rejection)
inline protocol::order_response_message to_nnf_price_modification_closeout_rejection(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16686));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_quantity_limit_rejection)
inline protocol::order_response_message to_nnf_quantity_limit_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17045));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_quantity_limit_rejection)
inline protocol::order_response_message to_nnf_modification_quantity_limit_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17045));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_value_limit_rejection)
inline protocol::order_response_message to_nnf_value_limit_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16443));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_value_limit_rejection)
inline protocol::order_response_message to_nnf_modification_value_limit_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16443));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_user_buy_value_rejection)
inline protocol::order_response_message to_nnf_user_buy_value_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16444));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_user_buy_value_rejection)
inline protocol::order_response_message to_nnf_modification_user_buy_value_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16444));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_user_buy_value_rejection)
inline protocol::order_response_message to_nnf_price_modification_user_buy_value_rejection(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16444));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_user_sell_value_rejection)
inline protocol::order_response_message to_nnf_user_sell_value_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16444));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_user_sell_value_rejection)
inline protocol::order_response_message to_nnf_modification_user_sell_value_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16444));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_user_sell_value_rejection)
inline protocol::order_response_message to_nnf_price_modification_user_sell_value_rejection(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16444));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_branch_buy_value_rejection)
inline protocol::order_response_message to_nnf_branch_buy_value_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16333));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_branch_buy_value_rejection)
inline protocol::order_response_message to_nnf_modification_branch_buy_value_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16333));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_branch_buy_value_rejection)
inline protocol::order_response_message to_nnf_price_modification_branch_buy_value_rejection(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16333));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_entry_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_branch_sell_value_rejection)
inline protocol::order_response_message to_nnf_branch_sell_value_rejection(const protocol::order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16333));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_branch_sell_value_rejection)
inline protocol::order_response_message to_nnf_modification_branch_sell_value_rejection(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16333));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    out.fields.order_entry_body.token_no.set(m.fields.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(m.fields.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(m.fields.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(m.fields.order_entry_body.price.get().value());
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_branch_sell_value_rejection)
inline protocol::order_response_message to_nnf_price_modification_branch_sell_value_rejection(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16333));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_canceled_message -> order_cancellation_confirmation_order_entry_body  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_cancel_confirmation)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnf_cancel_confirmation(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    return out;
}

// order_canceled_message -> order_cancellation_confirmation_order_entry_body  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_self_trade)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnf_self_trade(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(17071));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    return out;
}

// order_eliminated_message -> order_cancellation_confirmation_order_entry_body  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_eliminated)
inline protocol::order_cancellation_confirmation_order_entry_body to_nnf_eliminated(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_cancellation_confirmation_order_entry_body out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'N': return 16388; case 'E': return 16388; case 'B': return 17182; case 'P': return 17070; case 'R': return 16284; case 'W': return 16388; default: return 16388; } }(m.elimination_reason.get().value())));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    return out;
}

// order_eliminated_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_batch_cancel)
inline protocol::order_response_message to_nnf_batch_cancel(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(9002));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(order.entered.order_entry_body.price.get().value());
    out.fields.order_entry_body.last_modified.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_modified)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    return out;
}

// order_refused_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_order_error)
inline protocol::order_response_message to_nnf_order_error(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2231));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.order_entry_body.price.set(order.entered.order_entry_body.price.get().value());
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 16419; case 'R': return 16000; case 'B': return 16278; case 'A': return 16749; case 'T': return 16752; case 'H': return 16330; case 'K': return 16283; case 'L': return 16284; case 'X': return 17070; case 'G': return 16448; case 'J': return 17071; case 'D': return 16441; case 'Q': return 16324; case 'S': return 16419; case 'W': return 16315; case 'I': return 16316; case 'P': return 16419; case 'N': return 17181; case 'M': return 16328; case 'U': return 16556; case 'E': return 16325; case 'F': return 16557; case 'C': return 16419; case 'Y': return 16145; default: return 16419; } }(m.refusal_reason.get().value())));
    return out;
}

// order_refused_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_rejection)
inline protocol::order_response_message to_nnf_modification_rejection(const ipc_ns::order_refused_message& m, const Order& order) {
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
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 16419; case 'R': return 16346; case 'B': return 16278; case 'A': return 16749; case 'T': return 16752; case 'H': return 16330; case 'K': return 16283; case 'L': return 16284; case 'X': return 17070; case 'G': return 16448; case 'J': return 17071; case 'D': return 16441; case 'Q': return 16324; case 'S': return 16419; case 'W': return 16315; case 'I': return 16316; case 'P': return 16419; case 'N': return 17181; case 'M': return 16328; case 'U': return 16556; case 'E': return 16325; case 'F': return 16557; case 'C': return 16419; case 'Y': return 16145; default: return 16419; } }(m.refusal_reason.get().value())));
    return out;
}

// order_refused_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_rejection)
inline protocol::order_response_message to_nnf_price_modification_rejection(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.volume.get().value() : order.entered.order_entry_body.volume.get().value()));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'O': return 16419; case 'R': return 16346; case 'B': return 16278; case 'A': return 16749; case 'T': return 16752; case 'H': return 16330; case 'K': return 16283; case 'L': return 16284; case 'X': return 17070; case 'G': return 16448; case 'J': return 17071; case 'D': return 16441; case 'Q': return 16324; case 'S': return 16419; case 'W': return 16315; case 'I': return 16316; case 'P': return 16419; case 'N': return 17181; case 'M': return 16328; case 'U': return 16556; case 'E': return 16325; case 'F': return 16557; case 'C': return 16419; case 'Y': return 16145; default: return 16419; } }(m.refusal_reason.get().value())));
    return out;
}

// cancel_refused_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_cancel_rejection)
inline protocol::order_response_message to_nnf_cancel_rejection(const ipc_ns::cancel_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(order.remaining));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>([](auto value) { switch (static_cast<long long>(value)) { case 'R': return 16344; case 'B': return 16278; case 'A': return 16749; default: return 16344; } }(m.cancel_refusal_reason.get().value())));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_stale)
inline protocol::order_response_message to_nnf_modification_stale(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16044));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    return out;
}

// order_cancellation_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_cancel_stale)
inline protocol::order_response_message to_nnf_cancel_stale(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16343));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    return out;
}

// order_cancellation_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_cancel_unknown)
inline protocol::order_response_message to_nnf_cancel_unknown(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16013));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_unknown)
inline protocol::order_response_message to_nnf_modification_unknown(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16013));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_cancellation_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_cancel_not_owned)
inline protocol::order_response_message to_nnf_cancel_not_owned(const protocol::order_cancellation_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2072));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16014));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_not_owned)
inline protocol::order_response_message to_nnf_modification_not_owned(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16014));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_entry_body.order_number.get().value()));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_side)
inline protocol::order_response_message to_nnf_modification_side(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16405));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_contract)
inline protocol::order_response_message to_nnf_modification_contract(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16346));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_col)
inline protocol::order_response_message to_nnf_modification_col(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16346));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_modification_request_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_stpc)
inline protocol::order_response_message to_nnf_modification_stpc(const protocol::order_modification_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16346));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_unknown)
inline protocol::order_response_message to_nnf_price_modification_unknown(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16013));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_number.get().value()));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_not_owned)
inline protocol::order_response_message to_nnf_price_modification_not_owned(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16014));
    out.fields.order_entry_body.order_number.set(static_cast<double>(m.fields.order_number.get().value()));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_stale)
inline protocol::order_response_message to_nnf_price_modification_stale(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16044));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_side)
inline protocol::order_response_message to_nnf_price_modification_side(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16405));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_contract)
inline protocol::order_response_message to_nnf_price_modification_contract(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16346));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_algorithm_market)
inline protocol::order_response_message to_nnf_price_modification_algorithm_market(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16732));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// price_modification_message -> order_response_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_not_regular)
inline protocol::order_response_message to_nnf_price_modification_not_regular(const protocol::price_modification_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_response_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2042));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16346));
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    return out;
}

// order_replaced_message -> order_modification_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modified_by_exchange)
inline protocol::order_modification_confirmation_message to_nnf_modified_by_exchange(const ipc_ns::order_replaced_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_modification_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.order_entry_body.modified_cancelled_by.set(static_cast<value_of<decltype(out.fields.order_entry_body.modified_cancelled_by)>>('C'));
    out.fields.order_entry_body.entry_date_time.set(static_cast<value_of<decltype(out.fields.order_entry_body.entry_date_time)>>((nanoseconds_since_dos_epoch(order.entry_time, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_modified.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_modified)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    out.fields.order_entry_body.volume_filled_today.set(static_cast<value_of<decltype(out.fields.order_entry_body.volume_filled_today)>>(order.executed));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    out.fields.order_entry_body.price.set(static_cast<value_of<decltype(out.fields.order_entry_body.price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    return out;
}

// order_replaced_message -> order_modification_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_modification_confirmation)
inline protocol::order_modification_confirmation_message to_nnf_modification_confirmation(const ipc_ns::order_replaced_message& m, const Order& order) {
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
    out.fields.order_entry_body.entry_date_time.set(static_cast<value_of<decltype(out.fields.order_entry_body.entry_date_time)>>((nanoseconds_since_dos_epoch(order.entry_time, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_modified.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_modified)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    out.fields.order_entry_body.volume_filled_today.set(static_cast<value_of<decltype(out.fields.order_entry_body.volume_filled_today)>>(order.executed));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    out.fields.order_entry_body.disclosed_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.disclosed_volume_remaining)>>(m.quantity.get().value()));
    return out;
}

// order_replaced_message -> order_modification_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_price_modification_confirmation)
inline protocol::order_modification_confirmation_message to_nnf_price_modification_confirmation(const ipc_ns::order_replaced_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_modification_confirmation_message out{};
    out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(order.reference));
    out.fields.order_entry_body.token_no.set(order.entered.order_entry_body.token_no.get().value());
    out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.order_entry_body.volume.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.volume.get().value() : order.entered.order_entry_body.volume.get().value()));
    out.fields.order_entry_body.disclosed_volume.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.disclosed_volume.get().value() : order.entered.order_entry_body.disclosed_volume.get().value()));
    out.fields.order_entry_body.modified_cancelled_by.set(static_cast<value_of<decltype(out.fields.order_entry_body.modified_cancelled_by)>>('T'));
    out.fields.order_entry_body.entry_date_time.set(static_cast<value_of<decltype(out.fields.order_entry_body.entry_date_time)>>((nanoseconds_since_dos_epoch(order.entry_time, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_modified.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_modified)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(order.activity));
    out.fields.order_entry_body.volume_filled_today.set(static_cast<value_of<decltype(out.fields.order_entry_body.volume_filled_today)>>(order.executed));
    out.fields.order_entry_body.total_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.total_volume_remaining)>>(m.open_quantity.get().value()));
    out.fields.order_entry_body.price.set(static_cast<value_of<decltype(out.fields.order_entry_body.price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.order_entry_body.disclosed_volume_remaining.set(static_cast<value_of<decltype(out.fields.order_entry_body.disclosed_volume_remaining)>>(m.quantity.get().value()));
    return out;
}

// order_triggered_message -> trade_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_stop_triggered)
inline protocol::trade_confirmation_message to_nnf_stop_triggered(const ipc_ns::order_triggered_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2212));
    out.header.log_time.set(static_cast<value_of<decltype(out.header.log_time)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.remaining_volume.set(static_cast<value_of<decltype(out.fields.remaining_volume)>>(order.remaining));
    out.fields.activity_time.set(static_cast<value_of<decltype(out.fields.activity_time)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.last_activity_reference.set(static_cast<value_of<decltype(out.fields.last_activity_reference)>>(order.activity));
    out.fields.token.set(m.token.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    return out;
}

// trade_message -> trade_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_trade_resting)
inline protocol::trade_confirmation_message to_nnf_trade_resting(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.remaining_volume.set(static_cast<value_of<decltype(out.fields.remaining_volume)>>(order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value())));
    out.fields.volume_filled_today.set(static_cast<value_of<decltype(out.fields.volume_filled_today)>>(order.executed + m.quantity.get().value()));
    out.fields.broker_id.set(order.entered.order_entry_body.broker_id.get().value());
    out.fields.trader_number.set(order.entered.order_entry_body.trader_id.get().value());
    out.fields.account_number.set(order.entered.order_entry_body.account_number.get().value());
    out.fields.original_volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.contract_desc.instrument_name.set(order.entered.order_entry_body.contract_desc.instrument_name.get().value());
    out.fields.contract_desc.symbol.set(order.entered.order_entry_body.contract_desc.symbol.get().value());
    out.fields.contract_desc.expiry_date.set(order.entered.order_entry_body.contract_desc.expiry_date.get().value());
    out.fields.contract_desc.strike_price.set(order.entered.order_entry_body.contract_desc.strike_price.get().value());
    out.fields.contract_desc.option_type.set(static_cast<value_of<decltype(out.fields.contract_desc.option_type)>>(order.entered.order_entry_body.contract_desc.option_type.get().value()));
    out.fields.contract_desc.ca_level.set(order.entered.order_entry_body.contract_desc.ca_level.get().value());
    out.fields.open_close.set(order.entered.order_entry_body.open_close.get().value());
    out.fields.pan.set(order.entered.order_entry_body.pan.get().value());
    out.fields.algo_id.set(order.entered.order_entry_body.algo_id.get().value());
    out.fields.price.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.price.get().value() : order.entered.order_entry_body.price.get().value()));
    out.fields.disclosed_volume.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.disclosed_volume.get().value() : order.entered.order_entry_body.disclosed_volume.get().value()));
    out.fields.counter_trader_order_number.set(static_cast<value_of<decltype(out.fields.counter_trader_order_number)>>(order.reference));
    out.fields.activity_time.set(static_cast<value_of<decltype(out.fields.activity_time)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.last_activity_reference.set(static_cast<value_of<decltype(out.fields.last_activity_reference)>>(order.activity));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// trade_broken_message -> trade_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_trade_canceled_resting)
inline protocol::trade_confirmation_message to_nnf_trade_canceled_resting(const ipc_ns::trade_broken_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2282));
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.broker_id.set(order.entered.order_entry_body.broker_id.get().value());
    out.fields.trader_number.set(order.entered.order_entry_body.trader_id.get().value());
    out.fields.account_number.set(order.entered.order_entry_body.account_number.get().value());
    out.fields.original_volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.contract_desc.instrument_name.set(order.entered.order_entry_body.contract_desc.instrument_name.get().value());
    out.fields.contract_desc.symbol.set(order.entered.order_entry_body.contract_desc.symbol.get().value());
    out.fields.contract_desc.expiry_date.set(order.entered.order_entry_body.contract_desc.expiry_date.get().value());
    out.fields.contract_desc.strike_price.set(order.entered.order_entry_body.contract_desc.strike_price.get().value());
    out.fields.contract_desc.option_type.set(static_cast<value_of<decltype(out.fields.contract_desc.option_type)>>(order.entered.order_entry_body.contract_desc.option_type.get().value()));
    out.fields.contract_desc.ca_level.set(order.entered.order_entry_body.contract_desc.ca_level.get().value());
    out.fields.open_close.set(order.entered.order_entry_body.open_close.get().value());
    out.fields.pan.set(order.entered.order_entry_body.pan.get().value());
    out.fields.algo_id.set(order.entered.order_entry_body.algo_id.get().value());
    out.fields.counter_trader_order_number.set(static_cast<value_of<decltype(out.fields.counter_trader_order_number)>>(order.reference));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// trade_message -> trade_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_trade_aggressor)
inline protocol::trade_confirmation_message to_nnf_trade_aggressor(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.remaining_volume.set(static_cast<value_of<decltype(out.fields.remaining_volume)>>(order.remaining - std::min<std::uint64_t>(order.remaining, m.quantity.get().value())));
    out.fields.volume_filled_today.set(static_cast<value_of<decltype(out.fields.volume_filled_today)>>(order.executed + m.quantity.get().value()));
    out.fields.broker_id.set(order.entered.order_entry_body.broker_id.get().value());
    out.fields.trader_number.set(order.entered.order_entry_body.trader_id.get().value());
    out.fields.account_number.set(order.entered.order_entry_body.account_number.get().value());
    out.fields.original_volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.contract_desc.instrument_name.set(order.entered.order_entry_body.contract_desc.instrument_name.get().value());
    out.fields.contract_desc.symbol.set(order.entered.order_entry_body.contract_desc.symbol.get().value());
    out.fields.contract_desc.expiry_date.set(order.entered.order_entry_body.contract_desc.expiry_date.get().value());
    out.fields.contract_desc.strike_price.set(order.entered.order_entry_body.contract_desc.strike_price.get().value());
    out.fields.contract_desc.option_type.set(static_cast<value_of<decltype(out.fields.contract_desc.option_type)>>(order.entered.order_entry_body.contract_desc.option_type.get().value()));
    out.fields.contract_desc.ca_level.set(order.entered.order_entry_body.contract_desc.ca_level.get().value());
    out.fields.open_close.set(order.entered.order_entry_body.open_close.get().value());
    out.fields.pan.set(order.entered.order_entry_body.pan.get().value());
    out.fields.algo_id.set(order.entered.order_entry_body.algo_id.get().value());
    out.fields.price.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.price.get().value() : order.entered.order_entry_body.price.get().value()));
    out.fields.disclosed_volume.set((order.replaced_id != 0 ? order.replace.fields.order_entry_body.disclosed_volume.get().value() : order.entered.order_entry_body.disclosed_volume.get().value()));
    out.fields.counter_trader_order_number.set(static_cast<value_of<decltype(out.fields.counter_trader_order_number)>>(order.reference));
    out.fields.activity_time.set(static_cast<value_of<decltype(out.fields.activity_time)>>((nanoseconds_since_dos_epoch(order.activity, kolkata()) / 1000000000ULL)));
    out.fields.last_activity_reference.set(static_cast<value_of<decltype(out.fields.last_activity_reference)>>(order.activity));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// trade_broken_message -> trade_confirmation_message  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_trade_canceled_aggressor)
inline protocol::trade_confirmation_message to_nnf_trade_canceled_aggressor(const ipc_ns::trade_broken_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::trade_confirmation_message out{};
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2282));
    out.fields.response_order_number.set(static_cast<value_of<decltype(out.fields.response_order_number)>>(order.reference));
    out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(order.entered.order_entry_body.buy_sell_indicator.get().value()));
    out.fields.broker_id.set(order.entered.order_entry_body.broker_id.get().value());
    out.fields.trader_number.set(order.entered.order_entry_body.trader_id.get().value());
    out.fields.account_number.set(order.entered.order_entry_body.account_number.get().value());
    out.fields.original_volume.set(order.entered.order_entry_body.volume.get().value());
    out.fields.contract_desc.instrument_name.set(order.entered.order_entry_body.contract_desc.instrument_name.get().value());
    out.fields.contract_desc.symbol.set(order.entered.order_entry_body.contract_desc.symbol.get().value());
    out.fields.contract_desc.expiry_date.set(order.entered.order_entry_body.contract_desc.expiry_date.get().value());
    out.fields.contract_desc.strike_price.set(order.entered.order_entry_body.contract_desc.strike_price.get().value());
    out.fields.contract_desc.option_type.set(static_cast<value_of<decltype(out.fields.contract_desc.option_type)>>(order.entered.order_entry_body.contract_desc.option_type.get().value()));
    out.fields.contract_desc.ca_level.set(order.entered.order_entry_body.contract_desc.ca_level.get().value());
    out.fields.open_close.set(order.entered.order_entry_body.open_close.get().value());
    out.fields.pan.set(order.entered.order_entry_body.pan.get().value());
    out.fields.algo_id.set(order.entered.order_entry_body.algo_id.get().value());
    out.fields.counter_trader_order_number.set(static_cast<value_of<decltype(out.fields.counter_trader_order_number)>>(order.reference));
    out.fields.fill_quantity.set(static_cast<value_of<decltype(out.fields.fill_quantity)>>(m.quantity.get().value()));
    out.fields.fill_price.set(static_cast<value_of<decltype(out.fields.fill_price)>>(m.price.get().value_or(decltype(m.price)::null_value)));
    out.fields.token.set(m.token.get().value());
    out.fields.fill_number.set(static_cast<value_of<decltype(out.fields.fill_number)>>(m.execution_id.get().value()));
    return out;
}

// A request of the wrong length, returned as it came  (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml: nnf_wrong_length).
inline protocol::invalid_message_length_response_message to_nnf_wrong_length(std::string_view request) {
    protocol::invalid_message_length_response_message out{};
    std::memcpy(static_cast<void*>(&out), request.data(), std::min(request.size(), sizeof(out)));
    out.header.transaction_code.set(static_cast<value_of<decltype(out.header.transaction_code)>>(2322));
    out.header.error_code.set(static_cast<value_of<decltype(out.header.error_code)>>(16573));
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
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1) : emit_(emit), next_id_(first), step_(step) {}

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
    // What a breach made by any session's end cancels is canceled, where its logout has not canceled it already.
    void disconnect(std::size_t client) {
        if (const auto held = clients_.find(client); held != clients_.end()) held->second->logged_off();
        clients_.erase(client);
    }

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
        if (static_cast<char>(m.prevented.get().value()) != 'Y' && static_cast<char>(m.elimination_reason.get().value()) != 'W') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_cancel_confirmation(m, found->second));
        if (static_cast<char>(m.prevented.get().value()) == 'Y') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_self_trade(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (static_cast<char>(m.elimination_reason.get().value()) != 'E' && static_cast<char>(m.elimination_reason.get().value()) != 'W') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_eliminated(m, found->second));
        if (static_cast<char>(m.elimination_reason.get().value()) == 'E') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_batch_cancel(m, found->second));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<std::uint32_t>(2040) && found->second.pending != static_cast<std::uint32_t>(2013)) respond(found->second.account, to_nnf_order_error(m, found->second));
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2040)) respond(found->second.account, to_nnf_modification_rejection(m, found->second));
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2013)) respond(found->second.account, to_nnf_price_modification_rejection(m, found->second));
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && (found->second.pending == static_cast<std::uint32_t>(2040) || found->second.pending == static_cast<std::uint32_t>(2013))) found->second.pending = 0;   // a replace refused: its order stands as it was
        else close(m.order_id.get().value());
    }

    // The engine's cancel_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::cancel_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_cancel_rejection(m, found->second));
    }

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) { found->second.activity = std::max<std::uint64_t>(found->second.activity + 1, m.timestamp.get().value()); }
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.open_quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending != static_cast<std::uint32_t>(2040) && found->second.pending != static_cast<std::uint32_t>(2013)) respond(found->second.account, to_nnf_modified_by_exchange(m, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2040)) respond(found->second.account, to_nnf_modification_confirmation(m, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && found->second.pending == static_cast<std::uint32_t>(2013)) respond(found->second.account, to_nnf_price_modification_confirmation(m, found->second));
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end() && (found->second.pending == static_cast<std::uint32_t>(2040) || found->second.pending == static_cast<std::uint32_t>(2013))) found->second.pending = 0;   // the replace is answered: what the engine says of the order next is its own
    }

    // The engine's order_triggered_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_triggered_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) { found->second.activity = std::max<std::uint64_t>(found->second.activity + 1, m.timestamp.get().value()); }
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_stop_triggered(m, found->second));
    }

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) { found->second.activity = std::max<std::uint64_t>(found->second.activity + 1, m.timestamp.get().value()); }
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) { found->second.activity = std::max<std::uint64_t>(found->second.activity + 1, m.timestamp.get().value()); }
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_trade_resting(m, found->second));
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_trade_aggressor(m, found->second));
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        exposed(m.resting_order_id.get().value(), m.quantity.get().value(), static_cast<long double>(m.price.get().value_or(0))); fill(m.resting_order_id.get().value(), m.quantity.get().value());
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        exposed(m.aggressor_order_id.get().value(), m.quantity.get().value(), static_cast<long double>(m.price.get().value_or(0))); fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's trade_broken_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_broken_message& m) {
        if (const Order* found = traded(m.resting_order_id.get().value()); found != nullptr) respond(found->account, to_nnf_trade_canceled_resting(m, *found));
        if (const Order* found = traded(m.aggressor_order_id.get().value()); found != nullptr) respond(found->account, to_nnf_trade_canceled_aggressor(m, *found));
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        { auto& last = accepted_[(m.order_id.get().value() - kStream) % step_]; last = std::max<std::uint64_t>(last, m.order_id.get().value()); }
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) { found->second.activity = std::max<std::uint64_t>(found->second.activity + 1, m.timestamp.get().value()); found->second.entry_time = found->second.activity; }
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(found->second.account, to_nnf_order_confirmation(found->second.request, found->second));
    }

    // The engine's phase_announced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::phase_announced_message& m) {
        if (const auto heard = m.announcement.get().value(); static_cast<char>(heard) == 'P' || static_cast<char>(heard) == 'R' || static_cast<char>(heard) == 'Q' || static_cast<char>(heard) == 'M') heard_phase_announced_message_announcement_ = static_cast<std::int64_t>(heard);   // the latest it said of those the order entry keeps, which a client risk control reads
    }

private:
    // The risk controls the venue declares of a client, each as its <Client> states it: a control it leaves out is
    // off, and a client stating none has no limit.
    struct Controls {
        bool registered_clients = false;   // RegisteredClients
        std::vector<std::string_view> registered_clients_registered{};   // its Registered list
        bool debarred_accounts = false;   // DebarredAccounts
        std::vector<std::string_view> debarred_accounts_account{};   // its Account list
        bool suspended = false;   // Suspended
        bool closeout = false;   // Closeout
        bool user_order_quantity_limit = false;   // UserOrderQuantityLimit
        long double user_order_quantity_limit_quantity = 0;   // its Quantity
        bool user_order_value_limit = false;   // UserOrderValueLimit
        long double user_order_value_limit_rupees = 0;   // its Rupees
        bool cancel_on_logout = false;   // CancelOnLogout
        bool user_open_value_limit = false;   // UserOpenValueLimit
        long double user_open_value_limit_buy_rupees = 0;   // its BuyRupees
        long double user_open_value_limit_sell_rupees = 0;   // its SellRupees
        bool branch_open_value_limit = false;   // BranchOpenValueLimit
        bool acts_for = false;   // ActsFor
        std::vector<std::string_view> acts_for_user{};   // its User list
    };

    static Controls controlled(std::string_view username) {
        Controls controls{};
        if (username == "10002") {
            controls.cancel_on_logout = true;
        }
        if (username == "10011") {
            controls.user_order_quantity_limit = true;
            controls.user_order_quantity_limit_quantity = 150;
        }
        if (username == "10012") {
            controls.user_order_value_limit = true;
            controls.user_order_value_limit_rupees = 5000000;
        }
        if (username == "10013") {
            controls.closeout = true;
        }
        if (username == "10014") {
            controls.suspended = true;
        }
        if (username == "10015") {
            controls.registered_clients = true;
            controls.registered_clients_registered = { "CLIENT0001/TESTR0001Z", "/TESTU0008Z" };
        }
        if (username == "10016") {
            controls.debarred_accounts = true;
            controls.debarred_accounts_account = { "DEBARRED01" };
        }
        if (username == "10021") {
            controls.acts_for = true;
            controls.acts_for_user = { "10023", "10022", "10024" };
        }
        if (username == "10022") {
            controls.acts_for = true;
            controls.acts_for_user = { "10023", "10024" };
        }
        if (username == "10031") {
            controls.user_open_value_limit = true;
            controls.user_open_value_limit_buy_rupees = 3795000;
            controls.user_open_value_limit_sell_rupees = 3795000;
        }
        return controls;
    }

    // What the gateway holds of a client for its risk controls, by the username it logs in as: kept the day,
    // across every connection it logs in on, as the port's Account is. Its orders are those it entered.
    struct Risk {
        std::string username{};   // the client's
        Controls controls{};   // its risk controls, as the venue declares them
        long double executed = 0;   // what its orders have executed: shares times the price, in the Ipc's price units, each side counted positive
    };

    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        std::string user{};   // the user it logged on as, who owns what it enters and is told of it: none until it does
        Controls controls{};   // the risk controls the venue declares of the client it logged in as: none until it does
        Risk* risk = nullptr;   // what the gateway holds of the client it logged in as, for its risk controls: none until it does
        nnfdirect::Session<Send, Client, sim::clock::Nanos> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session(send, *this) {}

        std::optional<nnfdirect::status> login(auto username, auto password) {
            controls = controlled(Gateway::named(username));   // the risk controls the venue declares of it
            const auto refused = gateway.login(username, password);
            if (!refused && gateway.logged_on(Gateway::named(username)) >= 1) return static_cast<nnfdirect::status>(16004);   // its user holds the most sessions here the gateway allows one user
            if (!refused) user = Gateway::named(username);   // the user it logged on as, who owns what it enters
            if (!refused) { risk = &gateway.risks_[Gateway::named(username)]; risk->username = Gateway::named(username); risk->controls = controls; }   // what the gateway holds of the client, kept the day across its connections
            return refused;
        }
        void message(std::string_view packet) { gateway.message(index, packet); }
        std::optional<nnfdirect::status> registration(auto box_id) { return gateway.registration(box_id, session); }
        std::optional<nnfdirect::status> box(auto box_id, auto broker_id, auto session_key) const { return gateway.box(box_id, broker_id, session_key); }
        void logout() { logged_off(); }   // its trader signed off: its box stays signed on, and its connection open
        void ended() { lost = true; }   // its box's session is over: signed off for a message failing its check
        void silent() { lost = true; }   // heard nothing for longer than the session allows
        bool lost = false;
        // Its client's session is over, by its logout or otherwise: what a breach of that cancels is canceled, once.
        void logged_off() {
            if (risk != nullptr) gateway.logged_off(*std::exchange(risk, nullptr));
        }
    };

    // A user as text, whatever the protocol presents it as: the owner its orders are kept under.
    static std::string named(auto value) {
        if constexpr (std::is_arithmetic_v<decltype(value)>) return std::to_string(value);
        else return std::string(value);
    }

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

    // The sessions at this gateway logged on as a user: what its limit on one user's logins counts.
    std::size_t logged_on(std::string_view user) const {
        std::size_t sessions = 0;
        for (const auto& held : clients_) if (held.second->user == user) ++sessions;
        return sessions;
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
        const std::string account = clients_.at(client)->user;   // the user its session logged on as: what it names and enters is that user's
        if (packet.size() <= sizeof(protocol::message_header)) return;
        if (clients_.at(client)->risk == nullptr) return;   // not logged in: nothing it sends is taken
        Risk& risk = *clients_.at(client)->risk;   // what the gateway holds of the client, for its risk controls
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::message_header::parse(bytes)->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2000): {
                if (packet.size() != fixed_size<protocol::order_entry_request_message>()) {
                    if (packet.size() <= sizeof(protocol::invalid_message_length_response_message)) { respond(account, to_nnf_wrong_length(packet)); }   // one longer than the venue's longest message is returned by nothing
                    return;
                }
                const auto& m = *protocol::order_entry_request_message::parse(bytes);
                if (!((static_cast<long long>(m.fields.order_entry_body.volume.get().value()) >= 0 && static_cast<long double>(m.fields.order_entry_body.volume.get().value()) <= listing_rules_max_trade_volume(static_cast<long long>(m.fields.order_entry_body.token_no.get().value()))))) { respond(account, to_nnf_freeze_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 0 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3)) { respond(account, to_nnf_book_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) <= 0))) { respond(account, to_nnf_mit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 0))) { respond(account, to_nnf_regular_lot_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 0))) { respond(account, to_nnf_regular_lot_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 1 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 1))) { respond(account, to_nnf_stop_loss_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 2147483647))) { respond(account, to_nnf_stop_loss_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) <= 0))) { respond(account, to_nnf_gtc_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()) <= 0))) { respond(account, to_nnf_gtd_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) <= 0))) { respond(account, to_nnf_aon_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) <= 0))) { respond(account, to_nnf_mf_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (m.fields.order_entry_body.pro_client_indicator.get().value() == 1 && !(stated_text(m.fields.order_entry_body.account_number.get().value()).empty() || stated_text(m.fields.order_entry_body.account_number.get().value()) != stated_text(m.fields.order_entry_body.broker_id.get().value()))) { respond(account, to_nnf_client_account_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (m.fields.order_entry_body.pro_client_indicator.get().value() == 2 && !(stated_text(m.fields.order_entry_body.account_number.get().value()).empty())) { respond(account, to_nnf_broker_account_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (heard_phase_announced_message_announcement_ == 'Q' && (static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 0 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 2 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 4) && !((static_cast<long long>(m.fields.order_entry_body.price.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.price.get().value()) <= 2147483647))) { respond(account, to_nnf_algorithm_market_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if ((static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 0 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 2 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 4) && !((static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) <= 2147483647))) { respond(account, to_nnf_algorithm_unnamed_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if ((static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 1 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 3 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 5 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 6 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 7 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 8) && !((static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) <= 0))) { respond(account, to_nnf_algorithm_named_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) >= 0 && static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) <= 8))) { respond(account, to_nnf_nnf_field_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!(!stated_text(m.fields.order_entry_body.pan.get().value()).empty())) { respond(account, to_nnf_pan_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
                if (controls.registered_clients && !(listed_in(controls.registered_clients_registered, stated_pair(m.fields.order_entry_body.account_number.get().value(), m.fields.order_entry_body.pan.get().value())))) { respond(account, to_nnf_registered_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.debarred_accounts && listed_in(controls.debarred_accounts_account, trimmed_symbol(m.fields.order_entry_body.account_number.get().value()))) { respond(account, to_nnf_debarred_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.suspended) { respond(account, to_nnf_suspended_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.closeout && !(static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_ioc()) == 1)) { respond(account, to_nnf_closeout_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.closeout && !(static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 0 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1)) { respond(account, to_nnf_closeout_book_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.user_order_quantity_limit && static_cast<long double>(m.fields.order_entry_body.volume.get().value()) > controls.user_order_quantity_limit_quantity) { respond(account, to_nnf_quantity_limit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.user_order_value_limit && !(static_cast<long long>(m.fields.order_entry_body.price.get().value()) == 0) && static_cast<long double>(m.fields.order_entry_body.volume.get().value()) * static_cast<long double>(m.fields.order_entry_body.price.get().value()) > controls.user_order_value_limit_rupees * 100) { respond(account, to_nnf_value_limit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                Order order{ numbered(), static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account };
                order.reference = static_cast<decltype(order.reference)>(order.id);   // the number the venue gave it, which its client names it by
                auto ipc = to_nnf_order_entry(m, order);
                const long double priced = (ipc.price.get().has_value() ? static_cast<long double>(ipc.price.get().value()) : static_cast<long double>(reference_of(ipc.token.get().value())));   // what its open shares are valued at by its client's exposure
                if (refuses_nnf_user_buy_value_limit(risk, static_cast<long double>(ipc.quantity.get().value()) * priced, 0, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_user_buy_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break UserOpenValueLimit
                if (refuses_nnf_user_sell_value_limit(risk, static_cast<long double>(ipc.quantity.get().value()) * priced, 0, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_user_sell_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break UserOpenValueLimit
                if (refuses_nnf_branch_buy_value_limit(static_cast<std::int64_t>(m.fields.order_entry_body.branch_id.get().value()), static_cast<long double>(ipc.quantity.get().value()) * priced, 0, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_branch_buy_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break BranchOpenValueLimit
                if (refuses_nnf_branch_sell_value_limit(static_cast<std::int64_t>(m.fields.order_entry_body.branch_id.get().value()), static_cast<long double>(ipc.quantity.get().value()) * priced, 0, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_branch_sell_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break BranchOpenValueLimit
                order.valued = priced;
                order.client = risk.username;   // the client that entered it
                order.remaining = ipc.quantity.get().value();
                order.side = static_cast<char>(ipc.side.get().value());   // the side the engine was told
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
                if (!((static_cast<long long>(m.fields.order_entry_body.volume.get().value()) >= 0 && static_cast<long double>(m.fields.order_entry_body.volume.get().value()) <= listing_rules_max_trade_volume(static_cast<long long>(m.fields.order_entry_body.token_no.get().value()))))) { respond(account, to_nnf_modification_freeze_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!(static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 0 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 || static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3)) { respond(account, to_nnf_modification_book_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mit()) <= 0))) { respond(account, to_nnf_modification_mit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 0))) { respond(account, to_nnf_modification_regular_lot_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 1 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 0))) { respond(account, to_nnf_modification_regular_lot_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) >= 1 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_sl()) <= 1))) { respond(account, to_nnf_modification_stop_loss_sl_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (static_cast<long long>(m.fields.order_entry_body.book_type.get().value()) == 3 && !((static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.trigger_price.get().value()) <= 2147483647))) { respond(account, to_nnf_modification_stop_loss_trigger_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_gtc()) <= 0))) { respond(account, to_nnf_modification_gtc_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.good_till_date.good_till_date_seconds.get().value()) <= 0))) { respond(account, to_nnf_modification_gtd_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_aon()) <= 0))) { respond(account, to_nnf_modification_aon_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) >= 0 && static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_mf()) <= 0))) { respond(account, to_nnf_modification_mf_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (m.fields.order_entry_body.pro_client_indicator.get().value() == 1 && !(stated_text(m.fields.order_entry_body.account_number.get().value()).empty() || stated_text(m.fields.order_entry_body.account_number.get().value()) != stated_text(m.fields.order_entry_body.broker_id.get().value()))) { respond(account, to_nnf_modification_client_account_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (m.fields.order_entry_body.pro_client_indicator.get().value() == 2 && !(stated_text(m.fields.order_entry_body.account_number.get().value()).empty())) { respond(account, to_nnf_modification_broker_account_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (heard_phase_announced_message_announcement_ == 'Q' && (static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 0 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 2 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 4) && !((static_cast<long long>(m.fields.order_entry_body.price.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.price.get().value()) <= 2147483647))) { respond(account, to_nnf_modification_algorithm_market_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if ((static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 0 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 2 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 4) && !((static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) >= 1 && static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) <= 2147483647))) { respond(account, to_nnf_modification_algorithm_unnamed_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if ((static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 1 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 3 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 5 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 6 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 7 || static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) == 8) && !((static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) >= 0 && static_cast<long long>(m.fields.order_entry_body.algo_id.get().value()) <= 0))) { respond(account, to_nnf_modification_algorithm_named_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!((static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) >= 0 && static_cast<long long>(stated_digit(m.fields.order_entry_body.nnf_field.get().value(), 3)) <= 8))) { respond(account, to_nnf_modification_nnf_field_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (!(!stated_text(m.fields.order_entry_body.pan.get().value()).empty())) { respond(account, to_nnf_modification_pan_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                const auto key = static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value());
                auto found = references_.find(Named{ account, key });
                // An order of a user it acts for, taken as that user's.
                if (const auto held = orders_.find(key); found == references_.end() && held != orders_.end() && acting(client, held->second.account)) { found = references_.find(Named{ held->second.account, key }); }
                if (found == references_.end()) {
                    if (anothers(key, account)) { respond(account, to_nnf_modification_not_owned(m, Order{ 0, key, 0, account })); return; }   // another user's order
                    respond(account, to_nnf_modification_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                const Order& replaced = orders_.at(found->second);
                Order order = replaced;
                if (static_cast<std::uint64_t>(m.fields.order_entry_body.last_activity_reference.get().value()) != order.activity) { respond(account, to_nnf_modification_stale(m, order)); return; }   // acted on since its client was last told of it: the order stands
                if (m.fields.order_entry_body.buy_sell_indicator.get().value() != order.entered.order_entry_body.buy_sell_indicator.get().value()) { respond(account, to_nnf_modification_side(m, order)); return; }   // it may not be changed: the order stands
                if (m.fields.order_entry_body.token_no.get().value() != order.entered.order_entry_body.token_no.get().value()) { respond(account, to_nnf_modification_contract(m, order)); return; }   // it may not be changed: the order stands
                if (m.fields.order_entry_body.additional_order_flags.has_col() != order.entered.order_entry_body.additional_order_flags.has_col()) { respond(account, to_nnf_modification_col(m, order)); return; }   // it may not be changed: the order stands
                if (m.fields.order_entry_body.additional_order_flags.has_stpc() != order.entered.order_entry_body.additional_order_flags.has_stpc()) { respond(account, to_nnf_modification_stpc(m, order)); return; }   // it may not be changed: the order stands
                const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
                if (controls.registered_clients && !(listed_in(controls.registered_clients_registered, stated_pair(m.fields.order_entry_body.account_number.get().value(), m.fields.order_entry_body.pan.get().value())))) { respond(account, to_nnf_modification_registered_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.debarred_accounts && listed_in(controls.debarred_accounts_account, trimmed_symbol(m.fields.order_entry_body.account_number.get().value()))) { respond(account, to_nnf_modification_debarred_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.suspended) { respond(account, to_nnf_modification_suspended_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.closeout && !(static_cast<long long>(m.fields.order_entry_body.st_order_flags.has_ioc()) == 1)) { respond(account, to_nnf_modification_closeout_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.user_order_quantity_limit && static_cast<long double>(m.fields.order_entry_body.volume.get().value()) > controls.user_order_quantity_limit_quantity) { respond(account, to_nnf_modification_quantity_limit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                if (controls.user_order_value_limit && !(static_cast<long long>(m.fields.order_entry_body.price.get().value()) == 0) && static_cast<long double>(m.fields.order_entry_body.volume.get().value()) * static_cast<long double>(m.fields.order_entry_body.price.get().value()) > controls.user_order_value_limit_rupees * 100) { respond(account, to_nnf_modification_value_limit_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }
                order.replaced_id = replaced.id;
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                order.pending = static_cast<std::uint32_t>(2040);
                auto ipc = to_nnf_order_modification(m, order);
                const long double priced = (ipc.price.get().has_value() ? static_cast<long double>(ipc.price.get().value()) : static_cast<long double>(reference_of(ipc.token.get().value())));   // what its open shares are valued at by its client's exposure
                if (refuses_nnf_user_buy_value_limit(risk, static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(replaced.remaining) * replaced.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_modification_user_buy_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break UserOpenValueLimit
                if (refuses_nnf_user_sell_value_limit(risk, static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(replaced.remaining) * replaced.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_modification_user_sell_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break UserOpenValueLimit
                if (refuses_nnf_branch_buy_value_limit(static_cast<std::int64_t>(replaced.entered.order_entry_body.branch_id.get().value()), static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(replaced.remaining) * replaced.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_modification_branch_buy_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break BranchOpenValueLimit
                if (refuses_nnf_branch_sell_value_limit(static_cast<std::int64_t>(replaced.entered.order_entry_body.branch_id.get().value()), static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(replaced.remaining) * replaced.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_modification_branch_sell_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_entry_body.order_number.get().value()), 0, account })); return; }   // admitted, it would break BranchOpenValueLimit
                order.valued = priced;
                orders_[order.id] = order;
                references_[Named{ order.account, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'M', ipc);
                return;
            }
            case static_cast<decltype(selector)>(2013): {
                if (packet.size() != fixed_size<protocol::price_modification_message>()) {
                    if (packet.size() <= sizeof(protocol::invalid_message_length_response_message)) { respond(account, to_nnf_wrong_length(packet)); }   // one longer than the venue's longest message is returned by nothing
                    return;
                }
                const auto& m = *protocol::price_modification_message::parse(bytes);
                const auto key = static_cast<std::uint64_t>(m.fields.order_number.get().value());
                auto found = references_.find(Named{ account, key });
                // An order of a user it acts for, taken as that user's.
                if (const auto held = orders_.find(key); found == references_.end() && held != orders_.end() && acting(client, held->second.account)) { found = references_.find(Named{ held->second.account, key }); }
                if (found == references_.end()) {
                    if (anothers(key, account)) { respond(account, to_nnf_price_modification_not_owned(m, Order{ 0, key, 0, account })); return; }   // another user's order
                    respond(account, to_nnf_price_modification_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                Order& order = orders_.at(found->second);
                if (static_cast<std::uint64_t>(m.fields.last_activity_reference.get().value()) != order.activity) { respond(account, to_nnf_price_modification_stale(m, order)); return; }   // acted on since its client was last told of it: the order stands
                if (static_cast<long long>(m.fields.buy_sell.get().value()) != static_cast<long long>(order.entered.order_entry_body.buy_sell_indicator.get().value())) { respond(account, to_nnf_price_modification_side(m, order)); return; }   // it may not be changed: the order stands
                if (m.fields.token_no.get().value() != order.entered.order_entry_body.token_no.get().value()) { respond(account, to_nnf_price_modification_contract(m, order)); return; }   // it may not be changed: the order stands
                if (heard_phase_announced_message_announcement_ == 'Q' && (static_cast<long long>(stated_digit(order.entered.order_entry_body.nnf_field.get().value(), 3)) == 0 || static_cast<long long>(stated_digit(order.entered.order_entry_body.nnf_field.get().value(), 3)) == 2 || static_cast<long long>(stated_digit(order.entered.order_entry_body.nnf_field.get().value(), 3)) == 4) && !((static_cast<long long>(m.fields.price.get().value()) >= 1 && static_cast<long long>(m.fields.price.get().value()) <= 2147483647))) { respond(account, to_nnf_price_modification_algorithm_market(m, order)); return; }
                if (!((static_cast<long long>((order.replaced_id != 0 ? order.replace.fields.order_entry_body.trigger_price.get().value() : order.entered.order_entry_body.trigger_price.get().value())) >= 0 && static_cast<long long>((order.replaced_id != 0 ? order.replace.fields.order_entry_body.trigger_price.get().value() : order.entered.order_entry_body.trigger_price.get().value())) <= 0))) { respond(account, to_nnf_price_modification_not_regular(m, order)); return; }   // not an order this request may act on: it stands
                const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
                if (controls.suspended) { respond(account, to_nnf_price_modification_suspended_rejection(m, order)); return; }
                if (controls.closeout) { respond(account, to_nnf_price_modification_closeout_rejection(m, order)); return; }
                auto ipc = to_nnf_price_modification(m, order);
                const long double priced = (ipc.price.get().has_value() ? static_cast<long double>(ipc.price.get().value()) : static_cast<long double>(reference_of(ipc.token.get().value())));   // what its open shares are valued at by its client's exposure
                if (refuses_nnf_user_buy_value_limit(risk, static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(order.remaining) * order.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_price_modification_user_buy_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_number.get().value()), 0, account })); return; }   // admitted, it would break UserOpenValueLimit
                if (refuses_nnf_user_sell_value_limit(risk, static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(order.remaining) * order.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_price_modification_user_sell_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_number.get().value()), 0, account })); return; }   // admitted, it would break UserOpenValueLimit
                if (refuses_nnf_branch_buy_value_limit(static_cast<std::int64_t>(order.entered.order_entry_body.branch_id.get().value()), static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(order.remaining) * order.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_price_modification_branch_buy_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_number.get().value()), 0, account })); return; }   // admitted, it would break BranchOpenValueLimit
                if (refuses_nnf_branch_sell_value_limit(static_cast<std::int64_t>(order.entered.order_entry_body.branch_id.get().value()), static_cast<long double>(ipc.quantity.get().value()) * priced, static_cast<long double>(order.remaining) * order.valued, static_cast<char>(ipc.side.get().value()))) { respond(account, to_nnf_price_modification_branch_sell_value_rejection(m, Order{ 0, static_cast<std::uint64_t>(m.fields.order_number.get().value()), 0, account })); return; }   // admitted, it would break BranchOpenValueLimit
                order.valued = priced;
                order.pending = static_cast<std::uint32_t>(2013);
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
                auto found = references_.find(Named{ account, key });
                // An order of a user it acts for, taken as that user's.
                if (const auto held = orders_.find(key); found == references_.end() && held != orders_.end() && acting(client, held->second.account)) { found = references_.find(Named{ held->second.account, key }); }
                if (found == references_.end()) {
                    if (anothers(key, account)) { respond(account, to_nnf_cancel_not_owned(m, Order{ 0, key, 0, account })); return; }   // another user's order
                    respond(account, to_nnf_cancel_unknown(m, Order{ 0, key, 0, account }));   // an order it does not hold
                    return;
                }
                Order& order = orders_.at(found->second);
                if (static_cast<std::uint64_t>(m.fields.order_entry_body.last_activity_reference.get().value()) != order.activity) { respond(account, to_nnf_cancel_stale(m, order)); return; }   // acted on since its client was last told of it: the order stands
                const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
                if (controls.suspended) { respond(account, to_nnf_cancel_suspended_rejection(m, order)); return; }
                order.pending = static_cast<std::uint32_t>(2070);
                auto ipc = to_nnf_order_cancel(m, order);
                detail_ipc::emit_framed(emit_, 'C', ipc);
                return;
            }
            case static_cast<decltype(selector)>(2062): {
                if (packet.size() != fixed_size<protocol::kill_switch_request_message>()) {
                    if (packet.size() <= sizeof(protocol::invalid_message_length_response_message)) { respond(account, to_nnf_wrong_length(packet)); }   // one longer than the venue's longest message is returned by nothing
                    return;
                }
                const auto& m = *protocol::kill_switch_request_message::parse(bytes);
                std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
                for (const auto& [id, order] : orders_) if ((order.account == account || acting(client, order.account)) && (static_cast<long long>(m.fields.order_entry_body.trader_id.get().value()) == static_cast<long long>(order.entered.order_entry_body.trader_id.get().value())) && (static_cast<long long>(m.fields.order_entry_body.token_no.get().value()) == -1 || static_cast<long long>(m.fields.order_entry_body.token_no.get().value()) == static_cast<long long>(order.entered.order_entry_body.token_no.get().value())) && !(static_cast<long long>(order.entered.order_entry_body.st_order_flags.has_order_pre_open()) == 1)) taken.push_back(id);
                for (const auto id : taken) {
                    const auto held = orders_.find(id);
                    if (held == orders_.end()) continue;
                    held->second.pending = static_cast<std::uint32_t>(2062);
                    auto ipc = to_nnf_kill_switch(m, held->second);
                    detail_ipc::emit_framed(emit_, 'C', ipc);
                }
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

    // A symbol as a request names it, without the spaces that fill it.
    static std::string_view trimmed_symbol(std::string_view symbol) {
        while (!symbol.empty() && symbol.back() == ' ') symbol.remove_suffix(1);
        return symbol;
    }

    // Is a value one of a list a client's risk control states?
    static bool listed_in(const std::vector<std::string_view>& list, std::string_view value) {
        return std::find(list.begin(), list.end(), value) != list.end();
    }

    // Each instrument's <Listing><Rules/MaxTradeVolume>, as the venue declares it, by the instrument a request names: 0 for one it does not list.
    static long double listing_rules_max_trade_volume(long long locate) {
        if (locate == 78753) { return 600; }
        if (locate == 78754) { return 1800; }
        if (locate == 78755) { return 1500; }
        if (locate == 78756) { return 571500; }
        if (locate == 78757) { return 600; }
        if (locate == 78758) { return 1800; }
        return 0;
    }

    // What a client's open orders leave open: each one's open shares at the price it is valued at.
    long double opened(const Risk& risk) const {
        long double open = 0;
        for (const auto& held : orders_) if (held.second.client == risk.username) open += static_cast<long double>(held.second.remaining) * held.second.valued;
        return open;
    }

    // What a client's open orders of one side leave open, as the engine codes the side.
    long double opened(const Risk& risk, char side) const {
        long double open = 0;
        for (const auto& held : orders_) if (held.second.client == risk.username && held.second.side == side) open += static_cast<long double>(held.second.remaining) * held.second.valued;
        return open;
    }

    // Each orderbook's reference as the venue declares it, at the Ipc's price as the orderbook places the point: what a
    // market order, which states no price, is valued at. 0 for one it does not list.
    static std::int64_t reference_of(std::uint64_t orderbook) {
        if (orderbook == 78753) return 6350880;
        if (orderbook == 78754) return 2573320;
        if (orderbook == 78755) return 1362600;
        if (orderbook == 78756) return 3396;
        if (orderbook == 78757) return 6393220;
        if (orderbook == 78758) return 2591440;
        return 0;
    }

    // An execution of an order a client entered, counted in what its orders have executed: the client, or none.
    Risk* exposed(std::uint64_t id, std::uint64_t shares, long double price) {
        const auto found = orders_.find(id);
        if (found == orders_.end() || found->second.client.empty()) return nullptr;
        const auto risk = risks_.find(found->second.client);
        if (risk == risks_.end()) return nullptr;
        risk->second.executed += static_cast<long double>(shares) * price;
        return &risk->second;
    }

    // nnf_user_buy_value_limit: would the request break the limit of UserOpenValueLimit, which refuses it alone?
    bool refuses_nnf_user_buy_value_limit(const Risk& risk, long double entering, long double leaving, char side) const {
        const long double open_buy = opened(risk, 'B') + (side == 'B' ? entering - leaving : 0);   // what its buys leave open, with the request's
        return risk.controls.user_open_value_limit && side == 'B' && entering > leaving && open_buy > risk.controls.user_open_value_limit_buy_rupees * 100;
    }

    // nnf_user_sell_value_limit: would the request break the limit of UserOpenValueLimit, which refuses it alone?
    bool refuses_nnf_user_sell_value_limit(const Risk& risk, long double entering, long double leaving, char side) const {
        const long double open_sell = opened(risk, 'S') + (side == 'S' ? entering - leaving : 0);   // what its sells leave open, with the request's
        return risk.controls.user_open_value_limit && side == 'S' && entering > leaving && open_sell > risk.controls.user_open_value_limit_sell_rupees * 100;
    }

    // The client's open orders nnf_cancel_all_on_logout cancels (CancelOnLogout), each as nnf_kill_switch cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_nnf_cancel_all_on_logout(const Risk& risk) {
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.client == risk.username && !(static_cast<long long>(held.second.entered.order_entry_body.st_order_flags.has_order_pre_open()) == 1)) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            auto ipc = to_nnf_kill_switch(protocol::kill_switch_request_message{}, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // The client's open orders nnf_cancel_marked_on_logout cancels (every client's), each as nnf_kill_switch cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_nnf_cancel_marked_on_logout(const Risk& risk) {
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.client == risk.username && (static_cast<long long>(held.second.entered.order_entry_body.additional_order_flags.has_col()) == 1) && !(static_cast<long long>(held.second.entered.order_entry_body.st_order_flags.has_order_pre_open()) == 1) && held.second.pending == 0) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            auto ipc = to_nnf_kill_switch(protocol::kill_switch_request_message{}, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // A client's session ended in any way - its logout, its connection dropped, its session gone silent: what each
    // breach of that does.
    void logged_off(const Risk& risk) {
        if (risk.controls.cancel_on_logout) canceled_nnf_cancel_all_on_logout(risk);   // CancelOnLogout
        canceled_nnf_cancel_marked_on_logout(risk);   // every client's
    }

    // The BuyRupees of BranchOpenValueLimit of each branch the participants declare with it: -1 for any other branch.
    static long double branch_branch_open_value_limit_buy_rupees(std::int64_t branch) {
        if (branch == 1) return 2500000.0L;
        return -1;
    }

    // nnf_branch_buy_value_limit: would the request break the limit of BranchOpenValueLimit of the branch it is entered in, which refuses it alone?
    bool refuses_nnf_branch_buy_value_limit(std::int64_t branch, long double entering, long double leaving, char side) const {
        const long double most = branch_branch_open_value_limit_buy_rupees(branch);
        if (most < 0 || side != 'B' || entering <= leaving) return false;   // a branch not held, or a request adding nothing to the side's open value
        long double open_buy = entering - leaving;   // what the side's open orders in the branch leave open, with the request's
        for (const auto& held : orders_) if (held.second.side == 'B' && static_cast<std::int64_t>(held.second.entered.order_entry_body.branch_id.get().value()) == branch) open_buy += static_cast<long double>(held.second.remaining) * held.second.valued;
        return open_buy > most * 100;
    }

    // The SellRupees of BranchOpenValueLimit of each branch the participants declare with it: -1 for any other branch.
    static long double branch_branch_open_value_limit_sell_rupees(std::int64_t branch) {
        if (branch == 1) return 2500000.0L;
        return -1;
    }

    // nnf_branch_sell_value_limit: would the request break the limit of BranchOpenValueLimit of the branch it is entered in, which refuses it alone?
    bool refuses_nnf_branch_sell_value_limit(std::int64_t branch, long double entering, long double leaving, char side) const {
        const long double most = branch_branch_open_value_limit_sell_rupees(branch);
        if (most < 0 || side != 'S' || entering <= leaving) return false;   // a branch not held, or a request adding nothing to the side's open value
        long double open_sell = entering - leaving;   // what the side's open orders in the branch leave open, with the request's
        for (const auto& held : orders_) if (held.second.side == 'S' && static_cast<std::int64_t>(held.second.entered.order_entry_body.branch_id.get().value()) == branch) open_sell += static_cast<long double>(held.second.remaining) * held.second.valued;
        return open_sell > most * 100;
    }

    // One digit of a number a request states, counted from the right; -1 of one that is no number, is below zero or is too long to count.
    template <typename Number>
    static long long stated_digit(Number number, int place) {
        if (!(number >= Number{0}) || static_cast<long double>(number) >= 1e18L) return -1;
        auto digits = static_cast<long long>(number);
        while (--place > 0) digits /= 10;
        return digits % 10;
    }

    // Two texts a request states, each without the spaces that fill it, parted by a slash: as a client's control lists them.
    static std::string stated_pair(std::string_view first, std::string_view second) {
        const auto stated = [](std::string_view text) { while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.remove_suffix(1); return text; };
        return std::string(stated(first)) + "/" + std::string(stated(second));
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
        found->second.traded = true;
        if (found->second.remaining == 0) close(id);
    }

    void close(std::uint64_t id) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        references_.erase(Named{ found->second.account, found->second.reference });
        if (found->second.traded) { traded_.insert(orders_.extract(found)); return; }   // kept the day, for a broken trade's answer
        orders_.erase(found);
    }

    // An order the gateway holds open, or closed after it traded; none where it holds neither.
    const Order* traded(std::uint64_t id) const {
        if (const auto open = orders_.find(id); open != orders_.end()) return &open->second;
        if (const auto kept = traded_.find(id); kept != traded_.end()) return &kept->second;
        return nullptr;
    }

    // The number of the next order admitted, and the gateway's next after it.
    std::uint64_t numbered() {
        // Served, its turns are counted from those it keeps, and next_id_ stays its first: the k-th
        // turn kept is k - 1 steps past it, so one started again never gives a number twice.
        if (kept_) return kStream + next_id_ + (kept_->next() - 1) * step_;
        const std::uint64_t id = next_id_;
        next_id_ += step_;
        return kStream + id;
    }

    // Does the user a session logged on as act on another user's orders as its own: one its control ActsFor lists?
    bool acting(std::size_t client, const std::string& owner) const {
        const auto& controls = clients_.at(client)->controls;
        return controls.acts_for && listed_in(controls.acts_for_user, owner);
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
    std::int64_t heard_phase_announced_message_announcement_ = 0;   // the latest announcement of the engine's phase_announced_message, which a client risk control reads: 0 before it hears one
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::map<std::string, Risk, std::less<>> risks_;   // what the gateway holds of each client for its risk controls, by username: kept the day
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
    struct Box { std::string broker, session_key, key, vector; std::int64_t counter; std::string additional; };   // a box as the venue declares it, its keys as bytes
    std::map<std::uint64_t, Box> boxes_;   // the boxes it admits, by Box Id
    // The states both ways reach, one writing: each kept by the one thread that owns this gateway and runs both ways, so none needs a lock or a fence.
    // ClientState: in by Stopped, Breaches; out by Respond; read In, written In and Out.
    // Orders: in by Store, FindOrder, MarkOrder, SelectOrders; out by Respond; read In and Out, written In and Out.
    std::map<std::uint64_t, Order> orders_;
    std::map<std::uint64_t, Order> traded_;   // orders that traded and have closed, kept the day: a broken trade is told their owners
    using Named = std::pair<std::string, std::uint64_t>;   // what names an order: the user that owns it, and its reference among that user's
    std::map<Named, std::uint64_t> references_;   // each open order, by its user and the reference the user entered it under
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn
    static constexpr std::uint64_t kStream = 100000000000000u;   // stream 1, ahead of the 14 digits of an order's sequence number
    std::map<std::uint64_t, std::uint64_t> accepted_;   // the last number the engine accepted of each gateway's, by its turn of the interleave
    std::optional<sim::restart::Numbers> kept_;   // where a served venue's gateway keeps the numbers it gives
};

}
