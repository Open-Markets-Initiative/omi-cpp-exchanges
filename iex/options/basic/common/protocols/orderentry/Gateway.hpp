#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "FixAcceptor.hpp"
#include "../ipc/IpcBus.hpp"
#include "protocols/ipc/structs/NewOrderMessage.hpp"
#include "protocols/ipc/structs/CancelOrderMessage.hpp"
#include "protocols/ipc/structs/ReplaceOrderMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"

namespace sim::orderentry {

namespace protocol = ::iexoptions::order_entry;
namespace ipc_ns = ::iex::iexoptions::basicmatchingengine::ipc::v2026;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The tags the gateway reads and writes, as Iex.IexOptions.OrderEntry.Fix.v1.04 numbers them.
struct Tag {
    static constexpr std::uint32_t Account = 1;
    static constexpr std::uint32_t CancelInsteadOfSlide = 20003;
    static constexpr std::uint32_t ClOrdID = 11;
    static constexpr std::uint32_t ContraBroker = 375;
    static constexpr std::uint32_t ContraCustomerOrFirm = 20016;
    static constexpr std::uint32_t ContraOCCID = 20111;
    static constexpr std::uint32_t ContraOpenClose = 20018;
    static constexpr std::uint32_t ContraTrader = 337;
    static constexpr std::uint32_t CumQty = 14;
    static constexpr std::uint32_t CustomerOrFirm = 204;
    static constexpr std::uint32_t CxlRejResponseTo = 434;
    static constexpr std::uint32_t ExecID = 17;
    static constexpr std::uint32_t ExecInst = 18;
    static constexpr std::uint32_t ExecTransType = 20;
    static constexpr std::uint32_t ExecType = 150;
    static constexpr std::uint32_t FeeCode = 9882;
    static constexpr std::uint32_t LastMkt = 30;
    static constexpr std::uint32_t LastPx = 31;
    static constexpr std::uint32_t LastQty = 32;
    static constexpr std::uint32_t LeavesQty = 151;
    static constexpr std::uint32_t MaturityDay = 205;
    static constexpr std::uint32_t MaturityMonthYear = 200;
    static constexpr std::uint32_t NanosecondSendingTime = 20009;
    static constexpr std::uint32_t NanosecondTransactTime = 20010;
    static constexpr std::uint32_t NoContraBrokers = 382;
    static constexpr std::uint32_t OCCID = 20110;
    static constexpr std::uint32_t OpenClose = 77;
    static constexpr std::uint32_t OrdStatus = 39;
    static constexpr std::uint32_t OrdType = 40;
    static constexpr std::uint32_t OrderID = 37;
    static constexpr std::uint32_t OrderQty = 38;
    static constexpr std::uint32_t OrigClOrdID = 41;
    static constexpr std::uint32_t Price = 44;
    static constexpr std::uint32_t PutOrCall = 201;
    static constexpr std::uint32_t SecurityType = 167;
    static constexpr std::uint32_t SenderCompID = 49;
    static constexpr std::uint32_t Side = 54;
    static constexpr std::uint32_t StrikePrice = 202;
    static constexpr std::uint32_t Symbol = 55;
    static constexpr std::uint32_t Text = 58;
    static constexpr std::uint32_t TimeInForce = 59;
    static constexpr std::uint32_t TradeID = 9483;
    static constexpr std::uint32_t TradeLiquidityIndicator = 9730;
    static constexpr std::uint32_t TransactTime = 60;
};

// The characters first to last of a piece of an instrument's name, the first numbered 1; nothing where its text is shorter.
inline std::string_view key_characters(std::string_view text, std::size_t first, std::size_t last) {
    return text.size() >= last ? text.substr(first - 1, last - first + 1) : std::string_view{};
}

// A piece of an instrument's name read as a whole number, whatever zeros lead it; -1 where it is none.
inline std::int64_t key_number(std::string_view text) {
    std::int64_t number = 0;
    const auto read = std::from_chars(text.data(), text.data() + text.size(), number);
    return !text.empty() && read.ec == std::errc{} && read.ptr == text.data() + text.size() ? number : -1;
}

// A piece of an instrument's name read as a decimal at so many places, "250" at eight 25000000000; INT64_MIN where it
// is no decimal, or is finer than the places.
inline std::int64_t key_scaled(std::string_view text, const int places) {
    const bool negative = !text.empty() && text[0] == '-';
    std::int64_t whole = 0;
    int fraction = -1;
    bool digits = false;
    for (std::size_t at = negative ? 1 : 0; at < text.size(); ++at) {
        const char digit = text[at];
        if (digit == '.' && fraction < 0) {
            fraction = 0;
            continue;
        }
        if (digit < '0' || digit > '9') {
            return INT64_MIN;
        }
        if (fraction == places) {
            if (digit != '0') {
                return INT64_MIN;
            }
            continue;
        }
        if (whole > (INT64_MAX - 9) / 10) {
            return INT64_MIN;
        }
        whole = whole * 10 + (digit - '0');
        digits = true;
        if (fraction >= 0) {
            ++fraction;
        }
    }
    if (!digits) {
        return INT64_MIN;
    }
    for (int place = fraction < 0 ? 0 : fraction; place < places; ++place) {
        if (whole > INT64_MAX / 10) {
            return INT64_MIN;
        }
        whole *= 10;
    }
    return negative ? -whole : whole;
}

// The orderbook an order names by its Symbol, MaturityMonthYear, MaturityDay, PutOrCall, StrikePrice together, among those the venue lists; 0 for one it does not list.
inline std::uint64_t instrument_named(std::string_view symbol, std::string_view maturity_month_year, std::string_view maturity_day, std::string_view put_or_call, std::string_view strike_price) {
    if (symbol == "AAPL" && key_number(key_characters(maturity_month_year, 1, 4)) == 2027 && key_number(key_characters(maturity_month_year, 5, 6)) == 1 && key_number(maturity_day) == 15 && put_or_call == "1" && key_scaled(strike_price, 8) == 25000000000) return 101;   // AAPL  270115C00250000
    if (symbol == "AAPL" && key_number(key_characters(maturity_month_year, 1, 4)) == 2027 && key_number(key_characters(maturity_month_year, 5, 6)) == 1 && key_number(maturity_day) == 15 && put_or_call == "0" && key_scaled(strike_price, 8) == 25000000000) return 102;   // AAPL  270115P00250000
    return 0;
}

// A number as FIX writes it, its decimals and sign included: false where the text is no number.
inline bool number_of(std::string_view text, double& value) {
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    return error == std::errc{} && end == text.data() + text.size();
}

// Is a number from low to high, both included? A field the request leaves out holds no value to refuse; a text that is
// no number is refused.
inline bool number_in(std::string_view text, double low, double high) {
    if (text.empty()) {
        return true;
    }
    double value = 0;
    if (!number_of(text, value)) {
        return false;
    }
    return value >= low && value <= high;
}

// An order the gateway admitted: its id, the client's reference to it, the shares still open,
// the comp id's session that entered it, which its reports go to, and the Account that owns it -
// its port's, whichever comp id entered it.
// It also keeps what the client entered it with that its reports name: Account, ExecInst, OrdType, Side, Symbol, OpenClose, SecurityType, MaturityMonthYear, MaturityDay, PutOrCall, StrikePrice, CustomerOrFirm, TimeInForce.
struct Order {
    std::uint64_t id = 0;
    std::string reference;
    std::uint64_t remaining = 0;
    std::size_t client = 0;
    std::size_t account = 0;   // the Account that owns it: its port's
    std::string entered_account;
    std::string entered_exec_inst;
    std::string entered_ord_type;
    std::string entered_side;
    std::string entered_symbol;
    std::string entered_open_close;
    std::string entered_security_type;
    std::string entered_maturity_month_year;
    std::string entered_maturity_day;
    std::string entered_put_or_call;
    std::string entered_strike_price;
    std::string entered_customer_or_firm;
    std::string entered_time_in_force;
    std::uint64_t quantity = 0;   // what it was admitted with, which its reports count executions against
    std::string requested;   // the ClOrdID the latest request naming it was sent under: its own until another names it
    std::uint64_t replaced_id = 0;   // the order it replaces, until the engine has replaced it
    std::string replaced_reference;   // and that order's reference, which its report names
    std::string asked;   // the replace's own text, until the engine has answered it: what a refusal of it answers
    std::string request;   // the request that admitted it, until the engine has taken or refused it: what that answer is written from
    char time_in_force = 0;   // how long the engine was told it lives, its own code
};

// The quantity a replace leaves open. FIX's OrderQty is the order's total, executions included,
// which its replacement carries on; a replace may raise it, so what it leaves open is that less
// what the order chain has executed.
inline std::uint64_t liable(std::uint64_t size, const Order& order) {
    const std::uint64_t executed = order.quantity - order.remaining;
    return size > executed ? size - executed : 0;
}

// NewOrderSingle -> new_order_message  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_new_order)
inline ipc_ns::new_order_message to_fix_new_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.instrument_id.set(static_cast<value_of<decltype(out.instrument_id)>>(instrument_named(protocol::field(m, Tag::Symbol), protocol::field(m, Tag::MaturityMonthYear), protocol::field(m, Tag::MaturityDay), protocol::field(m, Tag::PutOrCall), protocol::field(m, Tag::StrikePrice))));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 8)));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0)));
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>(protocol::field_char(m, Tag::OrdType)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(protocol::field_char(m, Tag::TimeInForce)));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelRequest -> cancel_order_message  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_cancel_order)
inline ipc_ns::cancel_order_message to_fix_cancel_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.instrument_id.set(static_cast<value_of<decltype(out.instrument_id)>>(instrument_named(std::string_view{order.entered_symbol}, std::string_view{order.entered_maturity_month_year}, std::string_view{order.entered_maturity_day}, std::string_view{order.entered_put_or_call}, std::string_view{order.entered_strike_price})));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelReplaceRequest -> replace_order_message  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_replace_order)
inline ipc_ns::replace_order_message to_fix_replace_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.instrument_id.set(static_cast<value_of<decltype(out.instrument_id)>>(instrument_named(std::string_view{order.entered_symbol}, std::string_view{order.entered_maturity_month_year}, std::string_view{order.entered_maturity_day}, std::string_view{order.entered_put_or_call}, std::string_view{order.entered_strike_price})));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 8)));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(liable(static_cast<std::uint64_t>(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0))), order)));
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>(protocol::field_char(m, Tag::OrdType)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(protocol::field_char(m, Tag::TimeInForce)));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_order_new)
inline void to_fix_order_new(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"0"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_invalid_clordid)
inline void to_fix_invalid_clordid(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Duplicate ClOrdID"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_invalid_quantity)
inline void to_fix_invalid_quantity(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Invalid OrderQty"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_invalid_side)
inline void to_fix_invalid_side(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Invalid Side"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_invalid_series)
inline void to_fix_invalid_series(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Unknown series"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_invalid_price)
inline void to_fix_invalid_price(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Limit order without a price"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_rejected_type)
inline void to_fix_rejected_type(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Order type not accepted"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_rejected_time_in_force)
inline void to_fix_rejected_time_in_force(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, now_ns);
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
    out.put(Tag::ExecType, std::string_view{"8"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Text, std::string_view{"Time in force not accepted"});
}

// trade_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_filled_resting)
inline void to_fix_filled_resting(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXO"});
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 8);
    out.put(Tag::LastQty, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::NoContraBrokers, std::int64_t{1});
    out.put(Tag::ContraBroker, std::string_view{"0"});
    out.put(Tag::ContraTrader, std::string_view{"NONE"});
    out.put(Tag::TradeID, static_cast<std::int64_t>(m.execution_id.get().value()));
    out.put(Tag::TradeLiquidityIndicator, std::string_view{"1"});
    out.put(Tag::FeeCode, std::string_view{"AC"});
    out.put(Tag::ContraCustomerOrFirm, std::string_view{"1"});
    out.put(Tag::ContraOpenClose, std::string_view{"O"});
    out.put(Tag::OCCID, std::string_view{"0"});
    out.put(Tag::ContraOCCID, std::string_view{"0"});
}

// trade_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_partially_filled_resting)
inline void to_fix_partially_filled_resting(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"1"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXO"});
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 8);
    out.put(Tag::LastQty, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::NoContraBrokers, std::int64_t{1});
    out.put(Tag::ContraBroker, std::string_view{"0"});
    out.put(Tag::ContraTrader, std::string_view{"NONE"});
    out.put(Tag::TradeID, static_cast<std::int64_t>(m.execution_id.get().value()));
    out.put(Tag::TradeLiquidityIndicator, std::string_view{"1"});
    out.put(Tag::FeeCode, std::string_view{"AC"});
    out.put(Tag::ContraCustomerOrFirm, std::string_view{"1"});
    out.put(Tag::ContraOpenClose, std::string_view{"O"});
    out.put(Tag::OCCID, std::string_view{"0"});
    out.put(Tag::ContraOCCID, std::string_view{"0"});
}

// trade_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_filled_aggressor)
inline void to_fix_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXO"});
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 8);
    out.put(Tag::LastQty, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::NoContraBrokers, std::int64_t{1});
    out.put(Tag::ContraBroker, std::string_view{"0"});
    out.put(Tag::ContraTrader, std::string_view{"NONE"});
    out.put(Tag::TradeID, static_cast<std::int64_t>(m.execution_id.get().value()));
    out.put(Tag::TradeLiquidityIndicator, std::string_view{"2"});
    out.put(Tag::FeeCode, std::string_view{"AH"});
    out.put(Tag::ContraCustomerOrFirm, std::string_view{"1"});
    out.put(Tag::ContraOpenClose, std::string_view{"O"});
    out.put(Tag::OCCID, std::string_view{"0"});
    out.put(Tag::ContraOCCID, std::string_view{"0"});
}

// trade_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_partially_filled_aggressor)
inline void to_fix_partially_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"1"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXO"});
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 8);
    out.put(Tag::LastQty, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::NoContraBrokers, std::int64_t{1});
    out.put(Tag::ContraBroker, std::string_view{"0"});
    out.put(Tag::ContraTrader, std::string_view{"NONE"});
    out.put(Tag::TradeID, static_cast<std::int64_t>(m.execution_id.get().value()));
    out.put(Tag::TradeLiquidityIndicator, std::string_view{"2"});
    out.put(Tag::FeeCode, std::string_view{"AH"});
    out.put(Tag::ContraCustomerOrFirm, std::string_view{"1"});
    out.put(Tag::ContraOpenClose, std::string_view{"O"});
    out.put(Tag::OCCID, std::string_view{"0"});
    out.put(Tag::ContraOCCID, std::string_view{"0"});
}

// order_canceled_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_canceled)
inline void to_fix_canceled(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"4"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
}

// order_eliminated_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_eliminated)
inline void to_fix_eliminated(protocol::Writer& out, const ipc_ns::order_eliminated_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"4"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"4"});
}

// order_replaced_message -> ExecutionReport  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_replaced)
inline void to_fix_replaced(protocol::Writer& out, const ipc_ns::order_replaced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ExecType, std::string_view{"5"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_scaled(Tag::Price, static_cast<std::int64_t>(m.price.get().value()), 8);
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put(Tag::OpenClose, std::string_view{order.entered_open_close});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::SecurityType, std::string_view{order.entered_security_type});
    out.put(Tag::MaturityMonthYear, std::string_view{order.entered_maturity_month_year});
    out.put(Tag::PutOrCall, std::string_view{order.entered_put_or_call});
    out.put(Tag::StrikePrice, std::string_view{order.entered_strike_price});
    out.put(Tag::CustomerOrFirm, std::string_view{order.entered_customer_or_firm});
    out.put(Tag::MaturityDay, std::string_view{order.entered_maturity_day});
    out.put(Tag::CancelInsteadOfSlide, std::string_view{"0"});
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::LastQty, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"5"});
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// OrderCancelRequest -> OrderCancelReject  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_cancel_unknown)
inline void to_fix_cancel_unknown(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, std::string_view{"None"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    if (!protocol::field(m, Tag::OrigClOrdID).empty()) { out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID)); }
    out.put(Tag::Text, std::string_view{"Unknown order"});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
}

// OrderCancelRequest -> OrderCancelReject  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_cancel_too_late)
inline void to_fix_cancel_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    if (!protocol::field(m, Tag::OrigClOrdID).empty()) { out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID)); }
    out.put(Tag::Text, std::string_view{"Too late to cancel"});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_replace_unknown)
inline void to_fix_replace_unknown(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, std::string_view{"None"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::Text, std::string_view{"Unknown order"});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_replace_too_late)
inline void to_fix_replace_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::Text, std::string_view{"Too late to replace"});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexOptions.Options.Basic.Fix.Transforms.xml: fix_replace_invalid_side)
inline void to_fix_replace_invalid_side(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>(order.id));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::Text, std::string_view{"Invalid side"});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put_time(Tag::NanosecondSendingTime, now_ns);
    out.put_time(Tag::NanosecondTransactTime, now_ns);
}

// The order-entry gateway: Fix clients in, the Ipc to the engine out, and the engine's
// events back to the client each order belongs to. `Emit` is a callable(const char*, std::size_t)
// taking framed Ipc messages to the engine; `Clock` tells the time.
template <typename Emit, typename Clock = sim::clock::Nanos>   // the venue's clock: SendingTime, and what its timers wait from
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;

    // One of the venue's gateways, each named by the venue. Each numbers the orders it admits
    // in an interleave of its own - the k-th of n gateways k, k + n, k + 2n ... - so no two of them
    // give one number, and none has to ask another what it gave: the simulator's own scheme. A
    // gateway on its own numbers from one, as the one gateway does.
    // Its place in that interleave is its port's too, and so names the Account the port is bound to.
    explicit Gateway(Emit emit, std::uint64_t first = 1, std::uint64_t step = 1, Clock clock = {})
        : emit_(emit), clock_(clock), account_(first), next_id_(first), step_(step) {
        config_.comp_id = "IEXO";
        next_report_ = first;
    }

    // A login the gateway accepts, by the SenderCompID a client logs on with; the model's Logon carries no password, so none is checked.
    // With none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A new connection, writing through `send`; returns its number. Whose session it carries is
    // known at its first message, by the comp id that names it sends from.
    std::size_t connect(Send send) {
        const auto connection = next_connection_++;
        connections_.emplace(connection, Connection{ std::move(send), npos, {}, false });
        return connection;
    }

    // A connection that has gone. The session it carried waits for its comp id's next - told the
    // connection dropped, where it had not ended already - and what it left resting stays in the book.
    void disconnect(std::size_t connection) {
        const auto found = connections_.find(connection);
        if (found == connections_.end()) return;
        if (found->second.client != npos) {
            auto& client = *clients_.at(found->second.client);
            client.connection = npos;
            client.session.dropped(clock_());
        }
        connections_.erase(found);
    }

    // Bytes from a connection, in whatever pieces they came. Until its first whole message it carries
    // no session: that message names the comp id it is from, whose session it takes up - kept from
    // its last connection, or new. A comp id already carried on another connection is not taken up twice.
    void on_bytes(std::size_t connection, const char* data, std::size_t length) {
        const auto found = connections_.find(connection);
        if (found == connections_.end()) return;
        auto& held = found->second;
        if (held.client != npos) {
            held.foreign = !clients_.at(held.client)->session.on_bytes(data, length, clock_());
            return;
        }

        held.pending.append(data, length);
        using Session = protocol::Acceptor<Send, Client&>;
        const auto cut = Session::framed(held.pending);
        if (cut.is == Session::Cuts::Partial) return;
        if (cut.is != Session::Cuts::Whole) { held.foreign = true; return; }
        auto& client = taken(protocol::field(std::string_view{ held.pending }.substr(0, cut.length), Tag::SenderCompID));
        if (client.connection != npos) { held.foreign = true; return; }

        client.connection = connection;
        held.client = client.index;
        client.session.reconnect(clock_());   // a session that had ended takes this connection up; a new one is connected already
        const std::string pending = std::move(held.pending);
        held.foreign = !client.session.on_bytes(pending.data(), pending.size(), clock_());
    }

    // Is a connection over - its session logged out, refused or gone silent, or the connection not
    // FIX at all? It is then the loop's to close; the session waits for the next.
    bool ended(std::size_t connection) const {
        const auto found = connections_.find(connection);
        if (found == connections_.end() || found->second.foreign) return true;
        return found->second.client != npos && clients_.at(found->second.client)->session.ended();
    }

    // The time: every session fires what is due by it - heartbeats, test requests, the end of a
    // session gone silent.
    void tick() {
        const auto now = clock_();
        for (auto& held : clients_) held.second->session.tick(now);
    }

    std::size_t open_orders() const { return orders_.size(); }

    // The engine's trade_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::trade_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            answered.remaining -= std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining);
            if (answered.remaining == 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_filled_resting(out, m, answered, now, reported()); }, now);
            if (answered.remaining != 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_partially_filled_resting(out, m, answered, now, reported()); }, now);
        }
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            answered.remaining -= std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining);
            if (answered.remaining == 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_filled_aggressor(out, m, answered, now, reported()); }, now);
            if (answered.remaining != 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_partially_filled_aggressor(out, m, answered, now, reported()); }, now);
        }
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_canceled_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_canceled_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_canceled(out, m, answered, now, reported()); }, now);
        }
        close(m.order_id.get().value());
    }

    // The engine's order_eliminated_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_eliminated(out, m, answered, now, reported()); }, now);
        }
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_replaced_message: the replacement known by the number the engine gives it, then answered.
    void on_event(const ipc_ns::order_replaced_message& m) {
        const auto now = clock_();
        const std::uint64_t replaced = m.order_id.get().value();
        const std::uint64_t stands = m.replacement_id.get().value();
        const auto given = replacing_.find(replaced);
        if (given == replacing_.end()) return;   // a replace this gateway did not ask for
        const std::uint64_t asked = given->second;
        replacing_.erase(given);
        if (stands == replaced) {
            // It kept its place: the order keeps its number, and takes the replacement's reference.
            auto kept = orders_.find(replaced);
            auto replacement = orders_.find(asked);
            if (kept == orders_.end() || replacement == orders_.end()) return;
            references_.erase({ kept->second.client, kept->second.reference });
            references_[{ replacement->second.client, replacement->second.reference }] = replaced;
            replacement->second.id = replaced;
            kept->second = replacement->second;
            orders_.erase(replacement);
        } else {
            close(replaced);
        }
        const auto found = orders_.find(stands);
        if (found == orders_.end()) return;
        found->second.remaining = m.quantity.get().value();   // what of it rests
        found->second.replaced_id = 0;
        found->second.asked.clear();
        const Order& answered = found->second;
        respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_replaced(out, m, answered, now, reported()); }, now);
        // What waited on the replace is taken now, in the order it came.
        const std::size_t client = answered.client;
        if (auto waited = held_.find(asked); waited != held_.end()) {
            auto requests = std::move(waited->second);
            held_.erase(waited);
            for (const auto& waiting : requests) { awaiting_.erase({ client, waiting.introduces }); message(client, waiting.type, waiting.text); }
        }
    }

    // The engine's order_accepted_message: the request that admitted the order answered, now the engine has it.
    void on_event(const ipc_ns::order_accepted_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.order_id.get().value());
        if (found == orders_.end()) return;
        Order& answered = found->second;
        respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_new(out, answered.request, answered, now, reported()); }, now);
        answered.request.clear();
    }

    // The engine's order_refused_message: the request that admitted the order answered, now the engine has it.
    void on_event(const ipc_ns::order_refused_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.order_id.get().value());
        if (found == orders_.end()) return;
        if (found->second.replaced_id != 0) {
            Order answered = found->second;
            replacing_.erase(answered.replaced_id);
            references_.erase({ answered.client, answered.reference });
            orders_.erase(found);
            answered.id = answered.replaced_id;   // the order it was to replace, which stands
            respond(answered.client, "9", [&](protocol::Writer& out) { to_fix_replace_too_late(out, answered.asked, answered, now); }, now);
            if (auto waited = held_.find(m.order_id.get().value()); waited != held_.end()) {
                auto requests = std::move(waited->second);
                held_.erase(waited);
                for (const auto& waiting : requests) { awaiting_.erase({ answered.client, waiting.introduces }); message(answered.client, waiting.type, waiting.text); }
            }
            return;
        }
        Order& answered = found->second;
        if (static_cast<char>(m.refusal_reason.get().value()) == 'T') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_type(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'L') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_time_in_force(out, answered.request, answered, now, reported()); }, now);
        close(m.order_id.get().value());   // refused: it never stood in the book
    }

private:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    // A connection: what writes to it, the session it carries once its first message says whose,
    // what came before that whole, and whether it is FIX at all.
    struct Connection {
        Send send;
        std::size_t client;
        std::string pending;
        bool foreign;
    };

    // A comp id's session: kept from its last connection, or begun.
    struct Client;
    Client& taken(std::string_view comp_id) {
        if (const auto known = comp_ids_.find(comp_id); known != comp_ids_.end()) return *clients_.at(known->second);
        const auto client = next_client_++;
        comp_ids_.emplace(std::string(comp_id), client);
        return *clients_.emplace(client, std::make_unique<Client>(*this, client)).first->second;
    }

    // What a session writes, onto the connection carrying it; nothing while it has none.
    void write(std::size_t connection, const char* data, std::size_t length) {
        if (const auto found = connections_.find(connection); found != connections_.end()) found->second.send(data, length);
    }

    // A request held behind a replace the engine has not answered: its type, its text, and the
    // reference it gives, where it is a replace itself.
    struct Held {
        std::string type;
        std::string text;
        std::string introduces;
    };

    // A comp id's session, kept all day: its numbers, what it sent, and the orders it entered
    // outlive any one connection, and it writes through whichever carries it - none while away.
    struct Client {
        Gateway& gateway;
        std::size_t index;
        std::size_t connection = npos;
        Send send;
        protocol::Acceptor<Send, Client&> session;

        Client(Gateway& owner, std::size_t at)
            : gateway(owner), index(at), send([this](const char* data, std::size_t length) { gateway.write(connection, data, length); }),
              session(owner.config_, send, *this) {}

        bool login(std::string_view, std::string_view text, std::string& refusal) { return gateway.login(text, refusal); }
        void message(std::string_view type, std::string_view text) { gateway.message(index, type, text); }
        void logout() {}
    };

    bool login(std::string_view text, std::string& refusal) const {
        if (credentials_.empty()) return true;
        const auto found = credentials_.find(protocol::field(text, Tag::SenderCompID));
        const bool accepted = found != credentials_.end();
        if (!accepted) refusal = "credentials not recognised";
        return accepted;
    }

    // One application message from a client, recognised by its MsgType.
    void message(std::size_t client, std::string_view type, std::string_view m) {
        const auto now = clock_();

        if (type == "D") {   // NewOrderSingle: fix_new_order
            const auto rejected = [&](auto&& report, std::string_view kind) {
                Order order{};
                order.id = numbered();
                order.reference = std::string(protocol::field(m, Tag::ClOrdID));
                order.client = client;
                order.account = account_;
                order.requested = order.reference;
                order.entered_account = std::string(protocol::field(m, Tag::Account));
                order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
                order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
                order.entered_side = std::string(protocol::field(m, Tag::Side));
                order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
                order.entered_open_close = std::string(protocol::field(m, Tag::OpenClose));
                order.entered_security_type = std::string(protocol::field(m, Tag::SecurityType));
                order.entered_maturity_month_year = std::string(protocol::field(m, Tag::MaturityMonthYear));
                order.entered_maturity_day = std::string(protocol::field(m, Tag::MaturityDay));
                order.entered_put_or_call = std::string(protocol::field(m, Tag::PutOrCall));
                order.entered_strike_price = std::string(protocol::field(m, Tag::StrikePrice));
                order.entered_customer_or_firm = std::string(protocol::field(m, Tag::CustomerOrFirm));
                order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
                const auto ipc = to_fix_new_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.time_in_force = static_cast<char>(ipc.time_in_force.get().value());
                order.quantity = order.remaining;
                respond(client, kind, [&](protocol::Writer& out) { report(out, order); }, now);
            };
            if (!(!references_.contains({ client, std::string(protocol::field(m, Tag::ClOrdID)) }))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_clordid(out, m, order, now, reported()); }, "8"); return; }
            if (!(number_in(protocol::field(m, Tag::OrderQty), 1, 999999))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_quantity(out, m, order, now, reported()); }, "8"); return; }
            if (!(protocol::field(m, Tag::Side) == "1" || protocol::field(m, Tag::Side) == "2")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_side(out, m, order, now, reported()); }, "8"); return; }
            if (!(instrument_named(protocol::field(m, Tag::Symbol), protocol::field(m, Tag::MaturityMonthYear), protocol::field(m, Tag::MaturityDay), protocol::field(m, Tag::PutOrCall), protocol::field(m, Tag::StrikePrice)) != 0)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_series(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::OrdType) == "2" && !(!protocol::field(m, Tag::Price).empty())) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_price(out, m, order, now, reported()); }, "8"); return; }
            Order order{ numbered(), std::string(protocol::field(m, Tag::ClOrdID)), 0, client, account_, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, 0, {}, 0, {}, {}, {}, 0 };
            auto ipc = to_fix_new_order(m, order);
            order.remaining = ipc.quantity.get().value();
            order.time_in_force = static_cast<char>(ipc.time_in_force.get().value());
            order.quantity = order.remaining;
            order.requested = order.reference;
            order.entered_account = std::string(protocol::field(m, Tag::Account));
            order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
            order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
            order.entered_side = std::string(protocol::field(m, Tag::Side));
            order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
            order.entered_open_close = std::string(protocol::field(m, Tag::OpenClose));
            order.entered_security_type = std::string(protocol::field(m, Tag::SecurityType));
            order.entered_maturity_month_year = std::string(protocol::field(m, Tag::MaturityMonthYear));
            order.entered_maturity_day = std::string(protocol::field(m, Tag::MaturityDay));
            order.entered_put_or_call = std::string(protocol::field(m, Tag::PutOrCall));
            order.entered_strike_price = std::string(protocol::field(m, Tag::StrikePrice));
            order.entered_customer_or_firm = std::string(protocol::field(m, Tag::CustomerOrFirm));
            order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
            order.request = std::string(m);   // answered once the engine has it
            orders_[order.id] = order;
            references_[{ client, order.reference }] = order.id;
            detail_ipc::emit_framed(emit_, 'N', ipc);
            return;
        }

        if (type == "F") {   // OrderCancelRequest: fix_cancel_order
            const auto named = std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID)));
            const auto found = references_.find(named);
            if (found == references_.end()) {
                if (const auto awaited = awaiting_.find(named); awaited != awaiting_.end()) {   // the reference a held replace will give
                    Held waiting{ std::string(type), std::string(m), std::string{} };
                    if (!waiting.introduces.empty()) awaiting_[{ client, waiting.introduces }] = awaited->second;
                    held_[awaited->second].push_back(std::move(waiting));
                    return;
                }
                if (const auto gone = closed_.find(named); gone != closed_.end()) {
                    Order order{};
                    order.id = gone->second;
                    order.reference = named.second;
                    order.client = client;
                    order.account = account_;
                    respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_too_late(out, m, order, now); }, now);
                    return;
                }
                Order unknown{};
                unknown.reference = named.second;
                unknown.client = client;
                unknown.account = account_;
                respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_unknown(out, m, unknown, now); }, now);
                return;
            }
            if (orders_.at(found->second).replaced_id != 0) {
                Held waiting{ std::string(type), std::string(m), std::string{} };
                if (!waiting.introduces.empty()) awaiting_[{ client, waiting.introduces }] = found->second;
                held_[found->second].push_back(std::move(waiting));
                return;
            }
            Order& order = orders_.at(found->second);
            order.requested = std::string(protocol::field(m, Tag::ClOrdID));
            auto ipc = to_fix_cancel_order(m, order);
            detail_ipc::emit_framed(emit_, 'C', ipc);
            return;
        }

        if (type == "G") {   // OrderCancelReplaceRequest: fix_replace_order
            const auto named = std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID)));
            const auto found = references_.find(named);
            if (found == references_.end()) {
                if (const auto awaited = awaiting_.find(named); awaited != awaiting_.end()) {   // the reference a held replace will give
                    Held waiting{ std::string(type), std::string(m), std::string(protocol::field(m, Tag::ClOrdID)) };
                    if (!waiting.introduces.empty()) awaiting_[{ client, waiting.introduces }] = awaited->second;
                    held_[awaited->second].push_back(std::move(waiting));
                    return;
                }
                if (const auto gone = closed_.find(named); gone != closed_.end()) {
                    Order order{};
                    order.id = gone->second;
                    order.reference = named.second;
                    order.client = client;
                    order.account = account_;
                    respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_too_late(out, m, order, now); }, now);
                    return;
                }
                Order unknown{};
                unknown.reference = named.second;
                unknown.client = client;
                unknown.account = account_;
                respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_unknown(out, m, unknown, now); }, now);
                return;
            }
            if (orders_.at(found->second).replaced_id != 0) {
                Held waiting{ std::string(type), std::string(m), std::string(protocol::field(m, Tag::ClOrdID)) };
                if (!waiting.introduces.empty()) awaiting_[{ client, waiting.introduces }] = found->second;
                held_[found->second].push_back(std::move(waiting));
                return;
            }
            const Order& replaced = orders_.at(found->second);
            if (!(protocol::field(m, Tag::Side) == "1" || protocol::field(m, Tag::Side) == "2")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_invalid_side(out, m, replaced, now); }, now); return; }
            std::string carried(m);   // the replace, with what it leaves out as the order was entered with it
            if (const auto at = carried.find("\x01" "40="); at != std::string::npos) carried.erase(at + 1, carried.find('\x01', at + 1) - at);   // OrdType as stated, kept of the order instead
            if (!replaced.entered_ord_type.empty()) carried.append("40=").append(replaced.entered_ord_type).append("\x01");
            if (const auto at = carried.find("\x01" "54="); at != std::string::npos) carried.erase(at + 1, carried.find('\x01', at + 1) - at);   // Side as stated, kept of the order instead
            if (!replaced.entered_side.empty()) carried.append("54=").append(replaced.entered_side).append("\x01");
            if (const auto at = carried.find("\x01" "59="); at != std::string::npos) carried.erase(at + 1, carried.find('\x01', at + 1) - at);   // TimeInForce as stated, kept of the order instead
            if (!replaced.entered_time_in_force.empty()) carried.append("59=").append(replaced.entered_time_in_force).append("\x01");
            if (const auto at = carried.find("\x01" "77="); at != std::string::npos) carried.erase(at + 1, carried.find('\x01', at + 1) - at);   // OpenClose as stated, kept of the order instead
            if (!replaced.entered_open_close.empty()) carried.append("77=").append(replaced.entered_open_close).append("\x01");
            Order order = replaced;
            order.entered_account = std::string(protocol::field(m, Tag::Account));
            order.id = numbered();
            order.reference = std::string(protocol::field(m, Tag::ClOrdID));
            order.requested = order.reference;
            order.replaced_id = replaced.id;
            order.replaced_reference = replaced.reference;
            order.asked = carried;
            auto ipc = to_fix_replace_order(carried, order);
            order.quantity = ipc.quantity.get().value() + (replaced.quantity - replaced.remaining);   // the whole, its executions included
            order.remaining = ipc.quantity.get().value();
            order.time_in_force = static_cast<char>(ipc.time_in_force.get().value());
            replacing_[replaced.id] = order.id;
            orders_[order.id] = order;
            references_[{ client, order.reference }] = order.id;
            detail_ipc::emit_framed(emit_, 'M', ipc);
            return;
        }

        // a message the order entry does not map
    }

    // A response to a client, written into a body its session numbers, frames and keeps.
    // A client that has gone is not written to.
    template <typename Write>
    void respond(std::size_t client, std::string_view type, Write write, const std::int64_t now) {
        const auto held = clients_.find(client);
        if (held == clients_.end()) { return; }

        std::array<char, 1024> body{};
        protocol::Writer out{body.data(), body.data() + body.size()};
        write(out);

        if (!out.overflowed) {
            held->second->session.message(type, std::string_view{body.data(), out.used(body.data())}, now);
        }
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
        closed_[{ found->second.client, found->second.reference }] = id;
        references_.erase({ found->second.client, found->second.reference });
        orders_.erase(found);
    }

    Emit emit_;
    Clock clock_;
    protocol::AcceptorConfig config_{};
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::size_t, Connection> connections_;
    std::size_t next_connection_ = 0;   // connection numbers, never reused
    std::map<std::string, std::size_t, std::less<>> comp_ids_;   // each comp id's session, by its number
    std::map<std::string, std::string, std::less<>> credentials_;
    std::size_t account_;   // the Account its port is bound to: the gateway's place among the venue's gateways
    std::map<std::uint64_t, Order> orders_;
    std::map<std::pair<std::size_t, std::string>, std::uint64_t, std::less<>> references_;
    std::map<std::pair<std::size_t, std::string>, std::uint64_t, std::less<>> closed_;   // the day's orders that have left the book, which a late request is refused naming
    std::map<std::uint64_t, std::uint64_t> replacing_;   // an order a replace is asked of, and the number the gateway gave its replacement
    std::map<std::uint64_t, std::vector<Held>> held_;   // requests on a replacement the engine has not answered, by its number
    std::map<std::pair<std::size_t, std::string>, std::uint64_t, std::less<>> awaiting_;   // the references held replaces will give, and the queue each waits in
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn

    // The number of the next order admitted, and the gateway's next after it.
    std::uint64_t numbered() {
        const std::uint64_t id = next_id_;
        next_id_ += step_;
        return id;
    }

    // The number of the next report sent, in the same interleave as the orders' numbers, so no two
    // gateways send one ExecID: IEX's is "Unique" (IEX FIX Specification v2.91, p. 14).
    std::uint64_t next_report_ = 0;
    std::uint64_t reported() {
        const std::uint64_t id = next_report_;
        next_report_ += step_;
        return id;
    }
};

}  // namespace sim::orderentry
