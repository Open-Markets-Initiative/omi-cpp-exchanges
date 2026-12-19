#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <set>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <chrono>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "FixAcceptor.hpp"
#include "../../ipc/IpcBus.hpp"
#include "../../charts/EntryState.hpp"
#include "../../../restart/Restart.hpp"
#include "protocols/ipc/structs/NewOrderMessage.hpp"
#include "protocols/ipc/structs/ReduceOrderMessage.hpp"
#include "protocols/ipc/structs/CancelOrderMessage.hpp"
#include "protocols/ipc/structs/ReplaceOrderMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/TradeBrokenMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReducedMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/CancelPendingMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"
#include "protocols/ipc/structs/ReduceRefusedMessage.hpp"
#include "protocols/ipc/structs/PhaseAnnouncedMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"

namespace sim::orderentry::fix {

namespace protocol = ::nsmequities::order_entry;
namespace ipc_ns = ::nasdaq::nsmequities::completematchingengine::ipc::v2026;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The tags the gateway reads and writes, as Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 numbers them.
struct Tag {
    static constexpr std::uint32_t AIQGroupID = 22205;
    static constexpr std::uint32_t AIQStrategy = 7928;
    static constexpr std::uint32_t Account = 1;
    static constexpr std::uint32_t AvgPx = 6;
    static constexpr std::uint32_t ClOrdID = 11;
    static constexpr std::uint32_t ClientID = 109;
    static constexpr std::uint32_t CrossTradeFlag = 9355;
    static constexpr std::uint32_t CumQty = 14;
    static constexpr std::uint32_t CxlRejReason = 102;
    static constexpr std::uint32_t CxlRejResponseTo = 434;
    static constexpr std::uint32_t DisplayInst = 9140;
    static constexpr std::uint32_t DisplayRange = 8020;
    static constexpr std::uint32_t ExecBroker = 76;
    static constexpr std::uint32_t ExecID = 17;
    static constexpr std::uint32_t ExecInst = 18;
    static constexpr std::uint32_t ExecRefID = 19;
    static constexpr std::uint32_t ExecRestatementReason = 378;
    static constexpr std::uint32_t ExecTransType = 20;
    static constexpr std::uint32_t ExecType = 150;
    static constexpr std::uint32_t ExpireTime = 126;
    static constexpr std::uint32_t ExtendedReasonCode = 22204;
    static constexpr std::uint32_t GroupId = 20107;
    static constexpr std::uint32_t LastPx = 31;
    static constexpr std::uint32_t LastShares = 32;
    static constexpr std::uint32_t LeavesQty = 151;
    static constexpr std::uint32_t LiquidityFlag = 9882;
    static constexpr std::uint32_t LocateReqd = 114;
    static constexpr std::uint32_t MaxFloor = 111;
    static constexpr std::uint32_t MinQty = 110;
    static constexpr std::uint32_t OrdRejReason = 103;
    static constexpr std::uint32_t OrdStatus = 39;
    static constexpr std::uint32_t OrdType = 40;
    static constexpr std::uint32_t OrderID = 37;
    static constexpr std::uint32_t OrderQty = 38;
    static constexpr std::uint32_t OrigClOrdID = 41;
    static constexpr std::uint32_t PegDifference = 211;
    static constexpr std::uint32_t Price = 44;
    static constexpr std::uint32_t PurgeRequestResponse = 22203;
    static constexpr std::uint32_t PurgeRequestType = 22202;
    static constexpr std::uint32_t SenderCompID = 49;
    static constexpr std::uint32_t Side = 54;
    static constexpr std::uint32_t Symbol = 55;
    static constexpr std::uint32_t Text = 58;
    static constexpr std::uint32_t TimeInForce = 59;
    static constexpr std::uint32_t TransactTime = 60;
};

// A UTCTimestamp, YYYYMMDD-HH:MM:SS with up to nine places of a second, as nanoseconds since the
// epoch: the days from the civil date by Howard Hinnant's days-from-civil algorithm. 0 where the
// request carries none, text that is no timestamp, or a year a count of nanoseconds from the epoch
// cannot hold: the first and the last it holds whole are 1678 and 2261.
inline std::int64_t utc_nanos(std::string_view text) {
    if (text.size() < 17 || text[8] != '-' || text[11] != ':' || text[14] != ':') return 0;
    constexpr std::size_t at[6] = { 0, 4, 6, 9, 12, 15 };
    constexpr std::size_t width[6] = { 4, 2, 2, 2, 2, 2 };
    std::int64_t part[6] = {};
    for (std::size_t which = 0; which < 6; ++which) {
        for (std::size_t digit = 0; digit < width[which]; ++digit) {
            const char c = text[at[which] + digit];
            if (c < '0' || c > '9') return 0;
            part[which] = part[which] * 10 + (c - '0');
        }
    }
    const auto [year, month, day, hour, minute, second] = part;
    if (year < 1678 || year > 2261) return 0;
    if (month < 1 || month > 12 || day < 1 || day > 31 || hour > 23 || minute > 59 || second > 60) return 0;

    std::int64_t fraction = 0;
    std::size_t places = 0;
    if (text.size() > 17) {
        if (text[17] != '.' || text.size() == 18 || text.size() > 27) return 0;
        for (std::size_t digit = 18; digit < text.size(); ++digit, ++places) {
            if (text[digit] < '0' || text[digit] > '9') return 0;
            fraction = fraction * 10 + (text[digit] - '0');
        }
    }
    for (; places < 9; ++places) fraction *= 10;

    const std::int64_t shifted = month <= 2 ? year - 1 : year;
    const std::int64_t era = (shifted >= 0 ? shifted : shifted - 399) / 400;
    const std::int64_t of_era = shifted - era * 400;
    const std::int64_t of_year = (153 * (month > 2 ? month - 3 : month + 9) + 2) / 5 + day - 1;
    const std::int64_t days = era * 146'097 + of_era * 365 + of_era / 4 - of_era / 100 + of_year - 719'468;
    return ((days * 86'400 + hour * 3'600 + minute * 60 + second) * 1'000'000'000) + fraction;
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

// Does a text hold none of these characters? A field the request leaves out holds none.
inline bool text_excludes(std::string_view text, std::string_view characters) {
    return text.find_first_of(characters) == std::string_view::npos;
}

// The whole seconds from the venue's clock now until a time in nanoseconds since the epoch, rounded up, so an order
// lives at least until the time its request states: 0 for no time, or one already past.
inline std::int64_t seconds_until(const std::int64_t at) {
    const std::int64_t now = sim::clock::now_nanos();
    return at > now ? (at - now + 999'999'999) / 1'000'000'000 : 0;
}

// Does a UTCTimestamp fall no later than the venue's current trading day, the date its clock reads in the zone its settings give ([clock] zone)? A request
// stating no time, or text that is none, states none to hold. A year past 2261 is later than any day, and more than
// nanoseconds since the epoch count to.
inline bool by_today(std::string_view text) {
    if (text.size() >= 17 && text[0] <= '9' && text.substr(0, 4) > "2261") return false;
    const std::int64_t at = utc_nanos(text);
    if (at == 0) return true;
    const auto day = [zone = sim::clock::venue_zone()](const std::int64_t nanos) {
        return std::chrono::floor<std::chrono::days>(zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ nanos } }));
    };
    return day(at) <= day(sim::clock::now_nanos());
}

// An order the gateway admitted: its id, the client's reference to it, the shares still open,
// the comp id's session that entered it, which its reports go to, and the Account that owns it -
// its port's, whichever comp id entered it.
// It also keeps what the client entered it with that its reports name: Symbol, Side, TimeInForce, DisplayInst, ExecInst, MaxFloor, MinQty, AIQStrategy, AIQGroupID, OrdType, Price, GroupId.
struct Order {
    std::uint64_t id = 0;
    std::string reference;
    std::uint64_t remaining = 0;
    std::size_t client = 0;
    std::size_t account = 0;   // the Account that owns it: its port's
    std::string entered_symbol;
    std::string entered_side;
    std::string entered_time_in_force;
    std::string entered_display_inst;
    std::string entered_exec_inst;
    std::string entered_max_floor;
    std::string entered_min_qty;
    std::string entered_aiqstrategy;
    std::string entered_aiqgroup_id;
    std::string entered_ord_type;
    std::string entered_price;
    std::string entered_group_id;
    std::uint64_t quantity = 0;   // what it was admitted with, which its reports count executions against
    std::string requested;   // the ClOrdID the latest request naming it was sent under: its own until another names it
    std::uint64_t replaced_id = 0;   // the order it replaces, until the engine has replaced it
    std::string replaced_reference;   // and that order's reference, which its report names
    std::string asked;   // the replace's own text, until the engine has answered it: what a refusal of it answers
    std::string request;   // the request that admitted it, until the engine has taken or refused it: what that answer is written from
    std::optional<std::int64_t> price;   // the price the engine was told: entered, or as a replace restated it; none for a market order
    char display = 0;   // whether the engine was told to show it, its own code
    std::uint64_t executed_value = 0;   // each execution's price times its shares, summed: what its average price is read from
    char status = 0;   // FIX's OrdStatus once it has left the book - 2 filled, 4 canceled, 8 rejected - and 0 while it is open
    std::string owner{};   // the username of the client that entered it, whose risk controls count it
    long double valued = 0;   // the price its open shares are valued at by its client's exposure: the Ipc's, or a market order's at its security's declared price
    char pending = 0;   // the mark of the breach of its client's risk controls that canceled it, which tells the answer to that cancel apart; 0 until one does
    struct Fill { std::uint64_t report = 0; std::int64_t time = 0; std::uint64_t shares = 0; std::int64_t price = 0; };   // a fill told of it: the report it was told in, when the match was made, its shares and price
    std::map<std::uint64_t, Fill> fills{};   // its fills, by the engine's number for the match: what a match broken names
    Fill busted{};   // the fill a match broken is answered about
    std::uint64_t first_id = 0;   // the id its reports name it by, where the engine has renamed it since; 0 where it is its id
    std::vector<std::string> lowered{};   // the references it had before each replace lowering it that the engine has not answered, the oldest first: each names it until then
};

// The quantity a replace leaves open. FIX's OrderQty is the order's total, executions included,
// which its replacement carries on; a replace may raise it, so what it leaves open is that less
// what the order chain has executed.
inline std::uint64_t liable(std::uint64_t size, const Order& order) {
    const std::uint64_t executed = order.quantity - order.remaining;
    return size > executed ? size - executed : 0;
}

// NewOrderSingle -> new_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_new_order)
inline ipc_ns::new_order_message to_fix_new_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.price.set(static_cast<value_of<decltype(out.price)>>(2147483647));
    out.peg.set(static_cast<value_of<decltype(out.peg)>>('L'));
    out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>('N'));
    out.discretion_price.set(static_cast<value_of<decltype(out.discretion_price)>>(0));
    out.discretion_type.set(static_cast<value_of<decltype(out.discretion_type)>>('L'));
    out.late_limit.set(static_cast<value_of<decltype(out.late_limit)>>('R'));
    out.extended_close.set(static_cast<value_of<decltype(out.extended_close)>>('Y'));
    out.extended_life_book.set(static_cast<value_of<decltype(out.extended_life_book)>>('N'));
    out.instruction.set(static_cast<value_of<decltype(out.instruction)>>('N'));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'S'; case '6': return 'S'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'T'; case '6': return 'E'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0)));
    if (!protocol::field(m, Tag::Price).empty()) out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 4)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](char value) { switch (value) { case '1': return '5'; case 'A': return '5'; case '2': return '0'; case '7': return '0'; case '\0': return '0'; default: return value; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case '2': return 'O'; case '7': return 'C'; case 'E': return 'A'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case 'A': return 'A'; case 'N': return 'N'; case 'L': return 'A'; case 'M': return 'N'; case 'm': return 'N'; case 'n': return 'N'; case 'W': return 'N'; case 'B': return 'N'; case '\0': return 'Y'; default: return 'Y'; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.post_only.set(static_cast<value_of<decltype(out.post_only)>>([](char value) { switch (value) { case 'P': return 'P'; case 'L': return 'P'; case 'W': return 'P'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.imbalance_only.set(static_cast<value_of<decltype(out.imbalance_only)>>([](char value) { switch (value) { case 'I': return 'Y'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.min_qty.set(static_cast<value_of<decltype(out.min_qty)>>(protocol::field_scaled(m, Tag::MinQty, 0)));
    out.attribution.set(protocol::field(m, Tag::ClientID));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"MNPQR"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.peg.set(static_cast<value_of<decltype(out.peg)>>([](char value) { switch (value) { case 'M': return 'M'; case 'N': return 'L'; case 'P': return 'P'; case 'Q': return 'Q'; case 'R': return 'R'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "M" || listed == "m" || listed == "W" || listed == "B") out.peg.set(static_cast<value_of<decltype(out.peg)>>([](char value) { switch (value) { case 'M': return 'M'; case 'm': return 'M'; case 'W': return 'M'; case 'B': return 'M'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.peg_offset.set(static_cast<value_of<decltype(out.peg_offset)>>(protocol::field_scaled(m, Tag::PegDifference, 4)));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"Bb"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'B': return 'Y'; case 'b': return 'N'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "m" || listed == "n") out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'm': return 'Y'; case 'n': return 'Y'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.max_floor.set(static_cast<value_of<decltype(out.max_floor)>>(protocol::field_scaled(m, Tag::MaxFloor, 0)));
    out.random_reserve.set(static_cast<value_of<decltype(out.random_reserve)>>(protocol::field_scaled(m, Tag::DisplayRange, 0)));
    out.self_match_strategy.set(static_cast<value_of<decltype(out.self_match_strategy)>>([](char value) { switch (value) { case 'Y': return 'D'; case 'D': return 'D'; case 'O': return 'O'; case 'W': return 'W'; case 'R': return 'R'; case 'y': return 'D'; case 'd': return 'D'; case 'o': return 'O'; case 'w': return 'W'; case 'r': return 'R'; case 'Z': return 'D'; case 'E': return 'D'; case 'P': return 'O'; case 'X': return 'W'; case 'S': return 'R'; case '0': return 'D'; case '1': return 'D'; case '2': return 'O'; case '4': return 'W'; case '5': return 'R'; case '*': return 'N'; case '\0': return 'N'; default: return value; } }(protocol::field_char(m, Tag::AIQStrategy))));
    out.self_match_level.set(static_cast<value_of<decltype(out.self_match_level)>>([](char value) { switch (value) { case 'Y': return 'F'; case 'D': return 'F'; case 'O': return 'F'; case 'W': return 'F'; case 'R': return 'F'; case 'y': return 'O'; case 'd': return 'O'; case 'o': return 'O'; case 'w': return 'O'; case 'r': return 'O'; case 'Z': return 'A'; case 'E': return 'A'; case 'P': return 'A'; case 'X': return 'A'; case 'S': return 'A'; case '0': return 'M'; case '1': return 'M'; case '2': return 'M'; case '4': return 'M'; case '5': return 'M'; case '*': return 'N'; case '\0': return 'N'; default: return value; } }(protocol::field_char(m, Tag::AIQStrategy))));
    out.aiq_strategy.set(static_cast<value_of<decltype(out.aiq_strategy)>>([](char value) { switch (value) { case '\0': return 'N'; default: return value; } }(protocol::field_char(m, Tag::AIQStrategy))));
    out.expire_time.set(static_cast<value_of<decltype(out.expire_time)>>(seconds_until(utc_nanos(protocol::field(m, Tag::ExpireTime)))));
    if (const std::string_view listed = protocol::field(m, Tag::CrossTradeFlag); listed == "O" || listed == "C" || listed == "E" || listed == "A") out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case 'O': return 'O'; case 'C': return 'C'; case 'E': return 'E'; case 'A': return 'A'; default: return value; } }(protocol::field_char(m, Tag::CrossTradeFlag))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "B") out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case 'B': return 'E'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"f"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.instruction.set(static_cast<value_of<decltype(out.instruction)>>([](char value) { switch (value) { case 'f': return 'Y'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "B") out.extended_life_book.set(static_cast<value_of<decltype(out.extended_life_book)>>([](char value) { switch (value) { case 'B': return 'B'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.self_match_group.set(static_cast<value_of<decltype(out.self_match_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; mix(std::to_string(order.account)); { const auto held = protocol::field(m, Tag::ClientID); std::string_view text{held}; mix(text); } { const auto held = protocol::field(m, Tag::AIQGroupID); std::string_view text{held}; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelReplaceRequest -> reduce_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_lowered)
inline ipc_ns::reduce_order_message to_fix_replace_lowered(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::reduce_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(liable(static_cast<std::uint64_t>(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0))), order)));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelRequest -> cancel_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_order)
inline ipc_ns::cancel_order_message to_fix_cancel_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelReplaceRequest -> replace_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_order)
inline ipc_ns::replace_order_message to_fix_replace_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.price.set(static_cast<value_of<decltype(out.price)>>(2147483647));
    out.display.set(static_cast<value_of<decltype(out.display)>>(order.display));
    out.peg.set(static_cast<value_of<decltype(out.peg)>>('L'));
    out.peg_offset.set(static_cast<value_of<decltype(out.peg_offset)>>(0));
    out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>('N'));
    out.random_reserve.set(static_cast<value_of<decltype(out.random_reserve)>>(0));
    out.discretion_price.set(static_cast<value_of<decltype(out.discretion_price)>>(0));
    out.discretion_type.set(static_cast<value_of<decltype(out.discretion_type)>>('L'));
    out.expire_time.set(static_cast<value_of<decltype(out.expire_time)>>(0));
    out.extended_close.set(static_cast<value_of<decltype(out.extended_close)>>('Y'));
    out.extended_life_book.set(static_cast<value_of<decltype(out.extended_life_book)>>('N'));
    out.instruction.set(static_cast<value_of<decltype(out.instruction)>>('N'));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'S'; case '6': return 'S'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'T'; case '6': return 'E'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(liable(static_cast<std::uint64_t>(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0))), order)));
    if (!protocol::field(m, Tag::Price).empty()) out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 4)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](char value) { switch (value) { case '1': return '5'; case 'A': return '5'; case '2': return '0'; case '7': return '0'; case '\0': return '0'; default: return value; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case '2': return 'O'; case '7': return 'C'; case 'E': return 'A'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.post_only.set(static_cast<value_of<decltype(out.post_only)>>([](char value) { switch (value) { case 'P': return 'P'; case 'L': return 'P'; case 'W': return 'P'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.imbalance_only.set(static_cast<value_of<decltype(out.imbalance_only)>>([](char value) { switch (value) { case 'I': return 'Y'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.min_qty.set(static_cast<value_of<decltype(out.min_qty)>>(protocol::field_scaled(m, Tag::MinQty, 0)));
    out.attribution.set(protocol::field(m, Tag::ClientID));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"MNPQR"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.peg.set(static_cast<value_of<decltype(out.peg)>>([](char value) { switch (value) { case 'M': return 'M'; case 'N': return 'L'; case 'P': return 'P'; case 'Q': return 'Q'; case 'R': return 'R'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "M" || listed == "m" || listed == "W" || listed == "B") out.peg.set(static_cast<value_of<decltype(out.peg)>>([](char value) { switch (value) { case 'M': return 'M'; case 'm': return 'M'; case 'W': return 'M'; case 'B': return 'M'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"Bb"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'B': return 'Y'; case 'b': return 'N'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "m" || listed == "n") out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'm': return 'Y'; case 'n': return 'Y'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.max_floor.set(static_cast<value_of<decltype(out.max_floor)>>(protocol::field_scaled(m, Tag::MaxFloor, 0)));
    out.self_match_strategy.set(static_cast<value_of<decltype(out.self_match_strategy)>>([](char value) { switch (value) { case 'Y': return 'D'; case 'D': return 'D'; case 'O': return 'O'; case 'W': return 'W'; case 'R': return 'R'; case 'y': return 'D'; case 'd': return 'D'; case 'o': return 'O'; case 'w': return 'W'; case 'r': return 'R'; case 'Z': return 'D'; case 'E': return 'D'; case 'P': return 'O'; case 'X': return 'W'; case 'S': return 'R'; case '0': return 'D'; case '1': return 'D'; case '2': return 'O'; case '4': return 'W'; case '5': return 'R'; case '*': return 'N'; case '\0': return 'N'; default: return value; } }(protocol::field_char(m, Tag::AIQStrategy))));
    out.self_match_level.set(static_cast<value_of<decltype(out.self_match_level)>>([](char value) { switch (value) { case 'Y': return 'F'; case 'D': return 'F'; case 'O': return 'F'; case 'W': return 'F'; case 'R': return 'F'; case 'y': return 'O'; case 'd': return 'O'; case 'o': return 'O'; case 'w': return 'O'; case 'r': return 'O'; case 'Z': return 'A'; case 'E': return 'A'; case 'P': return 'A'; case 'X': return 'A'; case 'S': return 'A'; case '0': return 'M'; case '1': return 'M'; case '2': return 'M'; case '4': return 'M'; case '5': return 'M'; case '*': return 'N'; case '\0': return 'N'; default: return value; } }(protocol::field_char(m, Tag::AIQStrategy))));
    out.aiq_strategy.set(static_cast<value_of<decltype(out.aiq_strategy)>>([](char value) { switch (value) { case '\0': return 'N'; default: return value; } }(protocol::field_char(m, Tag::AIQStrategy))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "B") out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case 'B': return 'E'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"f"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.instruction.set(static_cast<value_of<decltype(out.instruction)>>([](char value) { switch (value) { case 'f': return 'Y'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "B") out.extended_life_book.set(static_cast<value_of<decltype(out.extended_life_book)>>([](char value) { switch (value) { case 'B': return 'B'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.self_match_group.set(static_cast<value_of<decltype(out.self_match_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; mix(std::to_string(order.account)); { const auto held = protocol::field(m, Tag::ClientID); std::string_view text{held}; mix(text); } { const auto held = protocol::field(m, Tag::AIQGroupID); std::string_view text{held}; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderPurgeRequest -> cancel_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_purge_orders)
inline ipc_ns::cancel_order_message to_fix_purge_orders(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(std::string_view{order.entered_symbol});
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_new)
inline void to_fix_order_new(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    if (!protocol::field(m, Tag::DisplayInst).empty()) { out.put(Tag::DisplayInst, protocol::field(m, Tag::DisplayInst)); }
    if (!protocol::field(m, Tag::TimeInForce).empty()) { out.put(Tag::TimeInForce, protocol::field(m, Tag::TimeInForce)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected)
inline void to_fix_order_rejected(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_canceled_slid)
inline void to_fix_order_canceled_slid(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_other)
inline void to_fix_order_rejected_other(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x000F"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"O"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_peg)
inline void to_fix_order_rejected_peg(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0005"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"E"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_type)
inline void to_fix_order_rejected_type(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002C"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_cross)
inline void to_fix_order_rejected_cross(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0014"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_unreferenced)
inline void to_fix_order_rejected_unreferenced(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x000E"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_aggressive)
inline void to_fix_order_rejected_aggressive(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0019"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_fat_finger)
inline void to_fix_order_rejected_fat_finger(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0026"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"e"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_limit_protection)
inline void to_fix_order_rejected_limit_protection(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0006"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_pegging)
inline void to_fix_order_rejected_pegging(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0011"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_no_midpoint)
inline void to_fix_order_rejected_no_midpoint(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0001"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_halted)
inline void to_fix_order_rejected_halted(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0007"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_midpoint_post_only)
inline void to_fix_order_rejected_midpoint_post_only(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x001B"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_tick)
inline void to_fix_order_rejected_tick(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    out.put(Tag::OrdType, protocol::field(m, Tag::OrdType));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x001D"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_quantity)
inline void to_fix_rejected_quantity(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"Q"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_min_qty)
inline void to_fix_rejected_min_qty(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x000D"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"K"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_inav_peg)
inline void to_fix_rejected_inav_peg(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0005"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"E"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_symbol)
inline void to_fix_rejected_symbol(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"1"});
    out.put(Tag::Text, std::string_view{"S"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_side)
inline void to_fix_rejected_side(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"I"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_aiq)
inline void to_fix_rejected_aiq(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0040"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_type)
inline void to_fix_rejected_type(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"V"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_unpriced)
inline void to_fix_rejected_unpriced(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"X"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_price)
inline void to_fix_rejected_price(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"X"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_expire_later)
inline void to_fix_rejected_expire_later(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x000F"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"O"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_locate_short)
inline void to_fix_rejected_locate_short(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"Y"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_locate_exempt)
inline void to_fix_rejected_locate_exempt(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"Y"});
}

// trade_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_filled_resting)
inline void to_fix_filled_resting(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LiquidityFlag, [](char v0, char v1, char v2, char v3) -> std::string_view { if (v0 == 'I') return "K"; if (v0 == 'R') return "H"; if (v0 == 'O') return "O"; if (v0 == 'C') return "C"; if (v0 == 'M') return "M"; if (v0 == 'L') return "L"; if (v0 == 'A') return "i"; if (v0 == 'E') return "n"; if (v0 == 'N' && v1 == 'N' && v2 == 'N' && v3 == 'N') return "J"; if (v0 == 'N' && v2 == 'Y' && v3 == 'N') return "k"; if (v0 == 'N' && v2 == 'N' && v3 == 'Y') return "u"; return "A"; }(static_cast<char>(m.auction.get().value()), static_cast<char>(m.resting_display.get().value()), static_cast<char>(m.resting_midpoint.get().value()), static_cast<char>(m.resting_reserve.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
}

// trade_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_partially_filled_resting)
inline void to_fix_partially_filled_resting(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LiquidityFlag, [](char v0, char v1, char v2, char v3) -> std::string_view { if (v0 == 'I') return "K"; if (v0 == 'R') return "H"; if (v0 == 'O') return "O"; if (v0 == 'C') return "C"; if (v0 == 'M') return "M"; if (v0 == 'L') return "L"; if (v0 == 'A') return "i"; if (v0 == 'E') return "n"; if (v0 == 'N' && v1 == 'N' && v2 == 'N' && v3 == 'N') return "J"; if (v0 == 'N' && v2 == 'Y' && v3 == 'N') return "k"; if (v0 == 'N' && v2 == 'N' && v3 == 'Y') return "u"; return "A"; }(static_cast<char>(m.auction.get().value()), static_cast<char>(m.resting_display.get().value()), static_cast<char>(m.resting_midpoint.get().value()), static_cast<char>(m.resting_reserve.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
}

// trade_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_filled_aggressor)
inline void to_fix_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LiquidityFlag, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "m"; case ('N' << 8 | 'N'): return "R"; case ('A' << 8 | 'Y'): return "i"; case ('A' << 8 | 'N'): return "i"; case ('E' << 8 | 'Y'): return "n"; case ('E' << 8 | 'N'): return "n"; case ('I' << 8 | 'Y'): return "K"; case ('I' << 8 | 'N'): return "K"; case ('R' << 8 | 'Y'): return "H"; case ('R' << 8 | 'N'): return "H"; case ('O' << 8 | 'Y'): return "O"; case ('O' << 8 | 'N'): return "O"; case ('C' << 8 | 'Y'): return "C"; case ('C' << 8 | 'N'): return "C"; case ('M' << 8 | 'Y'): return "O"; case ('M' << 8 | 'N'): return "O"; case ('L' << 8 | 'Y'): return "C"; case ('L' << 8 | 'N'): return "C"; default: return "R"; } }(static_cast<unsigned char>(m.auction.get().value()), static_cast<unsigned char>(m.resting_midpoint.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
}

// trade_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_partially_filled_aggressor)
inline void to_fix_partially_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LiquidityFlag, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "m"; case ('N' << 8 | 'N'): return "R"; case ('A' << 8 | 'Y'): return "i"; case ('A' << 8 | 'N'): return "i"; case ('E' << 8 | 'Y'): return "n"; case ('E' << 8 | 'N'): return "n"; case ('I' << 8 | 'Y'): return "K"; case ('I' << 8 | 'N'): return "K"; case ('R' << 8 | 'Y'): return "H"; case ('R' << 8 | 'N'): return "H"; case ('O' << 8 | 'Y'): return "O"; case ('O' << 8 | 'N'): return "O"; case ('C' << 8 | 'Y'): return "C"; case ('C' << 8 | 'N'): return "C"; case ('M' << 8 | 'Y'): return "O"; case ('M' << 8 | 'N'): return "O"; case ('L' << 8 | 'Y'): return "C"; case ('L' << 8 | 'N'): return "C"; default: return "R"; } }(static_cast<unsigned char>(m.auction.get().value()), static_cast<unsigned char>(m.resting_midpoint.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
}

// trade_broken_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_trade_broken_filled_resting)
inline void to_fix_trade_broken_filled_resting(protocol::Writer& out, const ipc_ns::trade_broken_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LastShares, static_cast<std::int64_t>(order.busted.shares));
    out.put_scaled(Tag::LastPx, order.busted.price, 4);
}

// trade_broken_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_trade_broken_partially_filled_resting)
inline void to_fix_trade_broken_partially_filled_resting(protocol::Writer& out, const ipc_ns::trade_broken_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LastShares, static_cast<std::int64_t>(order.busted.shares));
    out.put_scaled(Tag::LastPx, order.busted.price, 4);
}

// trade_broken_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_trade_broken_filled_aggressor)
inline void to_fix_trade_broken_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_broken_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LastShares, static_cast<std::int64_t>(order.busted.shares));
    out.put_scaled(Tag::LastPx, order.busted.price, 4);
}

// trade_broken_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_trade_broken_partially_filled_aggressor)
inline void to_fix_trade_broken_partially_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_broken_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LastShares, static_cast<std::int64_t>(order.busted.shares));
    out.put_scaled(Tag::LastPx, order.busted.price, 4);
}

// order_canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_canceled)
inline void to_fix_canceled(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "Q"; case ('X' << 8 | 'N'): return "X"; case ('X' << 8 | 'Y'): return "X"; case ('S' << 8 | 'N'): return "S"; case ('S' << 8 | 'Y'): return "S"; case ('Z' << 8 | 'N'): return "Z"; case ('Z' << 8 | 'Y'): return "Z"; default: return "U"; } }(static_cast<unsigned char>(m.elimination_reason.get().value()), static_cast<unsigned char>(m.prevented.get().value())));
}

// order_reduced_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_restated)
inline void to_fix_restated(protocol::Writer& out, const ipc_ns::order_reduced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"D"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::ExecRestatementReason, std::string_view{"5"});
}

// order_eliminated_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_eliminated)
inline void to_fix_eliminated(protocol::Writer& out, const ipc_ns::order_eliminated_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::Text, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('H' << 8 | '0'): return "H"; case ('H' << 8 | '3'): return "H"; case ('H' << 8 | '5'): return "H"; case ('H' << 8 | '6'): return "H"; case ('H' << 8 | 'E'): return "H"; case ('X' << 8 | '0'): return "X"; case ('X' << 8 | '3'): return "X"; case ('X' << 8 | '5'): return "X"; case ('X' << 8 | '6'): return "X"; case ('X' << 8 | 'E'): return "X"; case ('N' << 8 | '3'): return "I"; default: return "T"; } }(static_cast<unsigned char>(m.elimination_reason.get().value()), static_cast<unsigned char>(m.time_in_force.get().value())));
}

// cancel_pending_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_pending)
inline void to_fix_cancel_pending(protocol::Writer& out, const ipc_ns::cancel_pending_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"6"});
    out.put(Tag::OrdStatus, std::string_view{"6"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
}

// order_replaced_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replaced)
inline void to_fix_replaced(protocol::Writer& out, const ipc_ns::order_replaced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"5"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put_scaled(Tag::Price, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// order_reduced_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replaced_lowered)
inline void to_fix_replaced_lowered(protocol::Writer& out, const ipc_ns::order_reduced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"5"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// reduce_refused_message -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_lowered_refused)
inline void to_fix_replace_lowered_refused(protocol::Writer& out, const ipc_ns::reduce_refused_message& m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0010"});
}

// OrderCancelRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_too_late)
inline void to_fix_cancel_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::CxlRejReason, std::string_view{"0"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_too_late)
inline void to_fix_replace_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::CxlRejReason, std::string_view{"0"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_refused)
inline void to_fix_replace_refused(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0010"});
}

// OrderCancelRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_unknown)
inline void to_fix_cancel_unknown(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, std::string_view{"Unknown"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::CxlRejReason, std::string_view{"1"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_unknown)
inline void to_fix_replace_unknown(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, std::string_view{"Unknown"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::CxlRejReason, std::string_view{"1"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_unmatched)
inline void to_fix_replace_unmatched(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"I"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_rejected_inav_peg)
inline void to_fix_replace_rejected_inav_peg(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"E"});
}

// OrderPurgeRequest -> OrderPurgeResponse  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_purged)
inline void to_fix_purged(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::Account, protocol::field(m, Tag::Account));
    out.put(Tag::PurgeRequestType, protocol::field(m, Tag::PurgeRequestType));
    out.put(Tag::PurgeRequestResponse, std::string_view{"1"});
    out.put(Tag::ClientID, protocol::field(m, Tag::ClientID));
    if (!protocol::field(m, Tag::Symbol).empty()) { out.put(Tag::Symbol, protocol::field(m, Tag::Symbol)); }
    if (!protocol::field(m, Tag::Side).empty()) { out.put(Tag::Side, protocol::field(m, Tag::Side)); }
    if (!protocol::field(m, Tag::GroupId).empty()) { out.put(Tag::GroupId, protocol::field(m, Tag::GroupId)); }
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
}

// OrderPurgeRequest -> OrderPurgeResponse  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_disabled)
inline void to_fix_disabled(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::Account, protocol::field(m, Tag::Account));
    out.put(Tag::PurgeRequestType, protocol::field(m, Tag::PurgeRequestType));
    out.put(Tag::PurgeRequestResponse, std::string_view{"1"});
    out.put(Tag::ClientID, protocol::field(m, Tag::ClientID));
    if (!protocol::field(m, Tag::Symbol).empty()) { out.put(Tag::Symbol, protocol::field(m, Tag::Symbol)); }
    if (!protocol::field(m, Tag::Side).empty()) { out.put(Tag::Side, protocol::field(m, Tag::Side)); }
    if (!protocol::field(m, Tag::GroupId).empty()) { out.put(Tag::GroupId, protocol::field(m, Tag::GroupId)); }
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
}

// OrderPurgeRequest -> OrderPurgeResponse  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_enabled)
inline void to_fix_enabled(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::Account, protocol::field(m, Tag::Account));
    out.put(Tag::PurgeRequestType, protocol::field(m, Tag::PurgeRequestType));
    out.put(Tag::PurgeRequestResponse, std::string_view{"1"});
    out.put(Tag::ClientID, protocol::field(m, Tag::ClientID));
    if (!protocol::field(m, Tag::Symbol).empty()) { out.put(Tag::Symbol, protocol::field(m, Tag::Symbol)); }
    if (!protocol::field(m, Tag::Side).empty()) { out.put(Tag::Side, protocol::field(m, Tag::Side)); }
    if (!protocol::field(m, Tag::GroupId).empty()) { out.put(Tag::GroupId, protocol::field(m, Tag::GroupId)); }
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_disabled)
inline void to_fix_rejected_disabled(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x000C"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"L"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_share_size)
inline void to_fix_risk_share_size(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0031"});
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"p"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_share_size_replace)
inline void to_fix_risk_share_size_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0031"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_notional)
inline void to_fix_risk_notional(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0030"});
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"n"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_notional_unpriced)
inline void to_fix_risk_notional_unpriced(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0030"});
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"n"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_notional_replace)
inline void to_fix_risk_notional_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0030"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_notional_unpriced_replace)
inline void to_fix_risk_notional_unpriced_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0030"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_restricted)
inline void to_fix_risk_restricted(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0022"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"a"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_hard_to_borrow)
inline void to_fix_risk_hard_to_borrow(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0023"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"b"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_pre_market)
inline void to_fix_risk_pre_market(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002D"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"o"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_post_market)
inline void to_fix_risk_post_market(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002E"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"o"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_after_hours)
inline void to_fix_risk_after_hours(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002E"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"o"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_pre_market_replace)
inline void to_fix_risk_pre_market_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x002D"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_post_market_replace)
inline void to_fix_risk_post_market_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x002E"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_after_hours_replace)
inline void to_fix_risk_after_hours_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x002E"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_short_sale)
inline void to_fix_risk_short_sale(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002B"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"o"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_short_sale_exempt)
inline void to_fix_risk_short_sale_exempt(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002F"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"o"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_market_impact_buy)
inline void to_fix_risk_market_impact_buy(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0021"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"r"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_market_impact_sell)
inline void to_fix_risk_market_impact_sell(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0021"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"r"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_market_impact_buy_replace)
inline void to_fix_risk_market_impact_buy_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0021"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_market_impact_sell_replace)
inline void to_fix_risk_market_impact_sell_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0021"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_average_daily_volume)
inline void to_fix_risk_average_daily_volume(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0025"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"d"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_average_daily_volume_replace)
inline void to_fix_risk_average_daily_volume_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0025"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_port_rate)
inline void to_fix_risk_port_rate(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0029"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"u"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_port_rate_replace)
inline void to_fix_risk_port_rate_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0029"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_busy)
inline void to_fix_rejected_busy(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0029"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"u"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_busy)
inline void to_fix_replace_busy(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0029"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_symbol_rate)
inline void to_fix_risk_symbol_rate(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0028"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"v"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_symbol_rate_replace)
inline void to_fix_risk_symbol_rate_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0028"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_duplicate)
inline void to_fix_risk_duplicate(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x002A"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"w"});
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_stopped)
inline void to_fix_risk_stopped(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, protocol::field(m, Tag::Symbol));
    out.put(Tag::Side, protocol::field(m, Tag::Side));
    out.put(Tag::OrderQty, protocol::field(m, Tag::OrderQty));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, std::string_view{"0"});
    out.put(Tag::AvgPx, std::string_view{"0"});
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::ExtendedReasonCode, std::string_view{"0x0020"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_stopped_replace)
inline void to_fix_risk_stopped_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0020"});
}

// order_canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_risk_canceled)
inline void to_fix_risk_canceled(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, std::string_view{"Z"});
}

// order_canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_disconnect_canceled)
inline void to_fix_disconnect_canceled(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put_scaled(Tag::AvgPx, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, std::string_view{"L"});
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
        config_.comp_id = "INET";
        next_report_ = first;
    }

    // A login the gateway accepts, by the SenderCompID a client logs on with; the model's Logon carries no password, so none is checked.
    // With none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }
    // Its backlog rule: past `limit` messages held unread - `held` measures them - it answers new orders and replaces
    // itself, as busy, and takes them again once it holds fewer than half the limit. A limit of 0 turns the rule off.
    void backlog(const std::size_t limit, std::function<std::size_t()> held) { backlog_limit_ = limit; backlog_held_ = std::move(held); }

    // A served venue's gateway: numbers the orders it admits from those kept at `path`, so one
    // started again never gives an order a number an order in the book already has.
    void keep(const std::string& path) { kept_.emplace(path); }

    // A gateway keeping a journal of what it takes in: what it takes is written to `path` as it takes it,
    // and what a journal already there holds is first taken in again - each connection, each client's
    // bytes, each end and each engine event, the venue's clock reading the time it was first taken at -
    // so it holds the day's orders and its clients' streams as it did. While it does `quiet` is set, and
    // the loop sends the sequencer nothing: the sequencer's journal holds it. `take` is what the loop does
    // with an engine event.
    template <typename Take>
    void journal(const std::string& path, bool& quiet, Take take) {
        inputs_.emplace(path);
        quiet_ = &quiet;
        quiet = true;
        std::size_t again = 0;
        for (auto& input : inputs_->taken()) {
            sim::clock::again_at = input.at;
            ++again;
            if (input.kind == 'C' && connect([](const char*, std::size_t) {}) != input.connection) throw std::runtime_error("the gateway's journal " + path + " numbers a connection otherwise than the gateway does");
            if (input.kind == 'B') on_bytes(input.connection, input.bytes.data(), input.bytes.size());
            if (input.kind == 'D') disconnect(input.connection);
            if (input.kind == 'E') {
                in_event_ = true;
                take(std::string_view(input.bytes));
                in_event_ = false;
                again_.push_back(std::move(input.bytes));
            }
        }
        sim::clock::again_at = 0;
        for (auto& open : connections_) { if (open.second.client != npos) { auto& client = *clients_.at(open.second.client); client.connection = npos; client.session.dropped(clock_()); } } connections_.clear();   // the sessions the venue's stop left open wait for their comp ids' next connections: the venue stopped, not the client (JUDGEMENT), so nothing a session's end cancels is canceled
        quiet = false;
        if (again > 0) std::printf("GATEWAY took in again %zu inputs from %s, %zu of them engine events\n", again, path.c_str(), again_.size());
    }

    // An engine event the loop takes. One its journal holds, which the engine has made again as the venue
    // carries its day on, was taken already and is let go, checked against the one taken; any other is
    // written to the journal and taken. What a client sent before every instrument was heard, which the
    // event lets it take, was written as it came.
    template <typename Take>
    void take_event(std::string_view message, Take take) {
        if (made_again_ < again_.size()) {
            if (message != again_[made_again_] && !differed_) {
                differed_ = true;
                std::printf("GATEWAY ENGINE EVENT %zu MADE AGAIN DIFFERS from the one it took\n", made_again_ + 1);
            }
            if (++made_again_ < again_.size()) return;
            std::printf("GATEWAY carried the day on: %zu engine events made again\n", made_again_);
            again_.clear();
            again_.shrink_to_fit();
            made_again_ = 0;
            return;
        }
        took('E', 0, message.data(), message.size());
        in_event_ = true;
        take(message);
        in_event_ = false;
    }

    // A new connection, writing through `send`; returns its number. Whose session it carries is
    // known at its first message, by the comp id that names it sends from.
    std::size_t connect(Send send) {
        const auto connection = next_connection_++;
        took('C', connection, nullptr, 0);
        connections_.emplace(connection, Connection{ std::move(send), npos, {}, false });
        return connection;
    }

    // A connection that has gone. The session it carried waits for its comp id's next - told the
    // connection dropped, where it had not ended already - and what it left resting stays in the book.
    void disconnect(std::size_t connection) {
        took('D', connection, nullptr, 0);
        const auto found = connections_.find(connection);
        if (found == connections_.end()) return;
        if (found->second.client != npos) {
            auto& client = *clients_.at(found->second.client);
            client.connection = npos;
            client.session.dropped(clock_());
            if (client.risk != nullptr && !client.logged_out) disconnected(*client.risk);   // its session ended without its logout: what a breach of that cancels
        }
        connections_.erase(found);
    }

    // Bytes from a connection, in whatever pieces they came. Until its first whole message it carries
    // no session: that message names the comp id it is from, whose session it takes up - kept from
    // its last connection, or new. A comp id already carried on another connection is not taken up twice.
    void on_bytes(std::size_t connection, const char* data, std::size_t length) {
        took('B', connection, data, length);
        if (listing_ == 0 || listed_.size() < listing_) { early_.emplace_back(connection, std::string(data, length)); return; }   // nothing is taken of a client before every instrument is heard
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
        if (inputs_) inputs_->flush();   // what it took in this pass, handed to the system first
        const auto now = clock_();
        for (auto& held : clients_) held.second->session.tick(now);
    }

    std::size_t open_orders() const { return orders_.size(); }

    // The engine's trade_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::trade_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) {
            found->second.executed_value += static_cast<std::uint64_t>(m.price.get().value()) * m.quantity.get().value();
            Order answered = found->second;
            answered.remaining -= std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining);
            if (answered.remaining == 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_filled_resting(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()), static_cast<std::uint64_t>(m.quantity.get().value()), static_cast<std::int64_t>(m.price.get().value()) }; }
            if (answered.remaining != 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_partially_filled_resting(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()), static_cast<std::uint64_t>(m.quantity.get().value()), static_cast<std::int64_t>(m.price.get().value()) }; }
        }
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) {
            found->second.executed_value += static_cast<std::uint64_t>(m.price.get().value()) * m.quantity.get().value();
            Order answered = found->second;
            answered.remaining -= std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining);
            if (answered.remaining == 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_filled_aggressor(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()), static_cast<std::uint64_t>(m.quantity.get().value()), static_cast<std::int64_t>(m.price.get().value()) }; }
            if (answered.remaining != 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_partially_filled_aggressor(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()), static_cast<std::uint64_t>(m.quantity.get().value()), static_cast<std::int64_t>(m.price.get().value()) }; }
        }
        { Risk* exposed_by = exposed(m.resting_order_id.get().value(), m.quantity.get().value(), static_cast<long double>(m.price.get().value_or(0))); fill(m.resting_order_id.get().value(), m.quantity.get().value()); if (exposed_by != nullptr) broken(*exposed_by, 0, 0); }
        { Risk* exposed_by = exposed(m.aggressor_order_id.get().value(), m.quantity.get().value(), static_cast<long double>(m.price.get().value_or(0))); fill(m.aggressor_order_id.get().value(), m.quantity.get().value()); if (exposed_by != nullptr) broken(*exposed_by, 0, 0); }
    }

    // The engine's trade_broken_message: a match broken, answered to the client owning each order it names about the fill it breaks.
    void on_event(const ipc_ns::trade_broken_message& m) {
        const auto now = clock_();
        if (const Order* found = traded(m.resting_order_id.get().value()); found != nullptr) {
            if (const auto fill = found->fills.find(m.execution_id.get().value()); fill != found->fills.end()) {
                Order answered = *found;
                answered.busted = fill->second;
                if (answered.remaining == 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_trade_broken_filled_resting(out, m, answered, now, reported()); }, now);
                if (answered.remaining != 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_trade_broken_partially_filled_resting(out, m, answered, now, reported()); }, now);
            }
        }
        if (const Order* found = traded(m.aggressor_order_id.get().value()); found != nullptr) {
            if (const auto fill = found->fills.find(m.execution_id.get().value()); fill != found->fills.end()) {
                Order answered = *found;
                answered.busted = fill->second;
                if (answered.remaining == 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_trade_broken_filled_aggressor(out, m, answered, now, reported()); }, now);
                if (answered.remaining != 0) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_trade_broken_partially_filled_aggressor(out, m, answered, now, reported()); }, now);
            }
        }
    }

    // The engine's order_canceled_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_canceled_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            if (answered.pending != static_cast<char>('Z') && answered.pending != static_cast<char>('L')) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_canceled(out, m, answered, now, reported()); }, now);
            if (answered.pending == static_cast<char>('Z')) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_risk_canceled(out, m, answered, now, reported()); }, now);
            if (answered.pending == static_cast<char>('L')) respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_disconnect_canceled(out, m, answered, now, reported()); }, now);
        }
        close(m.order_id.get().value());
    }

    // The engine's order_reduced_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_reduced_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            { const std::uint64_t taken = std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining); answered.remaining -= taken; answered.quantity -= taken; }
            if (static_cast<char>(m.prevented.get().value()) != 'Y' && !answered.lowered.empty()) {   // the oldest lowering unanswered is the one answered: told by its own reference, and the one it replaced
                answered.replaced_reference = answered.lowered.front();
                if (answered.lowered.size() > 1) answered.reference = answered.lowered[1];
                answered.requested = answered.reference;
            }
            if (static_cast<char>(m.prevented.get().value()) == 'Y') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_restated(out, m, answered, now, reported()); }, now);
            if (static_cast<char>(m.prevented.get().value()) != 'Y') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_replaced_lowered(out, m, answered, now, reported()); }, now);
        }
        lower(m.order_id.get().value(), m.quantity.get().value());
        if (static_cast<char>(m.prevented.get().value()) != 'Y') lowered(m.order_id.get().value(), true);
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

    // The engine's cancel_pending_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::cancel_pending_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_cancel_pending(out, m, answered, now, reported()); }, now);
        }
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
            for (const auto& former : kept->second.lowered) forget(kept->second, former, replaced);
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
            for (const auto& waiting : requests) { awaiting_.erase({ client, waiting.introduces }); message(client, waiting.type, waiting.text, true); }
        }
    }

    // The engine's reduce_refused_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::reduce_refused_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            if (!answered.lowered.empty()) {   // the oldest lowering unanswered is the one answered: told by its own reference, and the one it replaced
                answered.replaced_reference = answered.lowered.front();
                if (answered.lowered.size() > 1) answered.reference = answered.lowered[1];
                answered.requested = answered.reference;
            }
            respond(answered.client, "9", [&](protocol::Writer& out) { to_fix_replace_lowered_refused(out, m, answered, now); }, now);
        }
        lowered(m.order_id.get().value(), false);
    }

    // The engine's phase_announced_message: what a client risk control reads of it, kept.
    void on_event(const ipc_ns::phase_announced_message& m) {
        if (const auto heard = m.announcement.get().value(); static_cast<char>(heard) == 'O' || static_cast<char>(heard) == 'S' || static_cast<char>(heard) == 'Q' || static_cast<char>(heard) == 'M' || static_cast<char>(heard) == 'E' || static_cast<char>(heard) == 'C') heard_phase_announced_message_announcement_ = static_cast<std::int64_t>(heard);   // the latest it said of those the order entry keeps, which a client risk control reads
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
            const auto standing = orders_.find(answered.id);
            const Order& stands = standing != orders_.end() ? standing->second : answered;
            respond(answered.client, "9", [&](protocol::Writer& out) { to_fix_replace_refused(out, answered.asked, stands, now); }, now);
            if (auto waited = held_.find(m.order_id.get().value()); waited != held_.end()) {
                auto requests = std::move(waited->second);
                held_.erase(waited);
                for (const auto& waiting : requests) { awaiting_.erase({ answered.client, waiting.introduces }); message(answered.client, waiting.type, waiting.text, true); }
            }
            return;
        }
        Order& answered = found->second;
        if (static_cast<char>(m.refusal_reason.get().value()) == 'E') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'G') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_canceled_slid(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'O') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_other(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'P') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_peg(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'T') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_type(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'C') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_cross(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'N') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_unreferenced(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'A') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_aggressive(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'F') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_fat_finger(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'L') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_limit_protection(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'W') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_pegging(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'Q') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_no_midpoint(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'H') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_halted(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'M') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_midpoint_post_only(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'I') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_tick(out, answered.request, answered, now, reported()); }, now);
        close(m.order_id.get().value(), '8');   // refused: it never stood in the book
    }

    // The engine's order_rested_message: an order it renames, kept by its new id; its client is told nothing.
    void on_event(const ipc_ns::order_rested_message& m) {
        if (m.refreshed_from.get().value() != 0) { if (auto found = orders_.find(m.refreshed_from.get().value()); found != orders_.end()) { auto held = orders_.extract(found); if (held.mapped().first_id == 0) held.mapped().first_id = held.key(); held.key() = m.order_id.get().value(); held.mapped().id = held.key(); references_[{ held.mapped().client, held.mapped().reference }] = held.key(); for (const auto& former : held.mapped().lowered) references_[{ held.mapped().client, former }] = held.key(); orders_.insert(std::move(held)); } }
    }

    // An instrument the venue's store said, as the engine said it on: kept, with each fact the risk controls read of
    // its listing. Once every instrument the venue lists is heard, what its clients sent meanwhile is taken, in order.
    void on_event(const ipc_ns::instrument_message& m) {
        listing_ = static_cast<std::size_t>(m.listed.get().value());   // how many the store lists
        auto& listed = listed_[std::string(m.symbol.get_trimmed().value())];
        listed.luld_reference = static_cast<long double>(m.luld_reference.get().value());
        listed.luld_upper = static_cast<long double>(m.luld_upper.get().value());
        listed.luld_lower = static_cast<long double>(m.luld_lower.get().value());
        listed.average_daily_volume = static_cast<long double>(m.average_daily_volume.get().value());
        if (listing_ == 0 || listed_.size() < listing_ || early_.empty()) return;
        auto early = std::move(early_);
        early_.clear();
        for (const auto& [client, bytes] : early) on_bytes(client, bytes.data(), bytes.size());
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

    // The risk controls the venue declares of a client, each as its <Client> states it: a control it leaves out is
    // off, and a client stating none has no limit.
    struct Controls {
        bool share_size_control = false;   // ShareSizeControl
        long double share_size_control_shares = 0;   // its Shares
        bool maximum_single_order_notional = false;   // MaximumSingleOrderNotional
        long double maximum_single_order_notional_dollars = 0;   // its Dollars
        bool restricted_stock_list = false;   // RestrictedStockList
        std::vector<std::string_view> restricted_stock_list_symbol{};   // its Symbol list
        bool hard_to_borrow_list = false;   // HardToBorrowList
        std::vector<std::string_view> hard_to_borrow_list_symbol{};   // its Symbol list
        bool order_type_check_pre_market = false;   // OrderTypeCheck.PreMarket
        bool order_type_check_post_market = false;   // OrderTypeCheck.PostMarket
        bool order_type_check_short_sale = false;   // OrderTypeCheck.ShortSale
        bool order_type_check_short_sale_exempt = false;   // OrderTypeCheck.ShortSaleExempt
        bool market_impact_check = false;   // MarketImpactCheck
        bool average_daily_volume_check = false;   // AverageDailyVolumeCheck
        long double average_daily_volume_check_minimum_shares = 0;   // its MinimumShares
        long double average_daily_volume_check_percent = 0;   // its Percent
        bool rate_thresholds_port = false;   // RateThresholds.Port
        long double rate_thresholds_port_messages = 0;   // its Messages
        long double rate_thresholds_port_milliseconds = 0;   // its Milliseconds
        bool rate_thresholds_symbol = false;   // RateThresholds.Symbol
        long double rate_thresholds_symbol_messages = 0;   // its Messages
        long double rate_thresholds_symbol_milliseconds = 0;   // its Milliseconds
        bool duplication_control = false;   // DuplicationControl
        long double duplication_control_seconds = 0;   // its Seconds
        bool kill_switch_gross_executed_exposure = false;   // KillSwitch.GrossExecutedExposure
        long double kill_switch_gross_executed_exposure_dollars = 0;   // its Dollars
        bool kill_switch_gross_notional_exposure = false;   // KillSwitch.GrossNotionalExposure
        long double kill_switch_gross_notional_exposure_dollars = 0;   // its Dollars
        bool gross_exposure_check = false;   // GrossExposureCheck
        std::vector<std::string_view> gross_exposure_check_measure{};   // its Measure list
        std::vector<std::string_view> gross_exposure_check_cancel_open_orders{};   // its CancelOpenOrders list
        long double gross_exposure_check_dollars = 0;   // its Dollars
        bool cancel_on_disconnect = false;   // CancelOnDisconnect
    };

    static Controls controlled(std::string_view username) {
        Controls controls{};
        if (username == "RISKST") {
            controls.share_size_control = true;
            controls.share_size_control_shares = 5000;
            controls.maximum_single_order_notional = true;
            controls.maximum_single_order_notional_dollars = 2000;
            controls.order_type_check_pre_market = true;
            controls.order_type_check_post_market = true;
            controls.order_type_check_short_sale = true;
            controls.order_type_check_short_sale_exempt = true;
            controls.hard_to_borrow_list = true;
            controls.hard_to_borrow_list_symbol = { "ZWZZT" };
            controls.market_impact_check = true;
            controls.average_daily_volume_check = true;
            controls.average_daily_volume_check_minimum_shares = 100000;
            controls.average_daily_volume_check_percent = 1;
        }
        if (username == "RSTRCT") {
            controls.restricted_stock_list = true;
            controls.restricted_stock_list_symbol = { "ZXZZT" };
        }
        if (username == "RATEDP") {
            controls.rate_thresholds_port = true;
            controls.rate_thresholds_port_messages = 10;
            controls.rate_thresholds_port_milliseconds = 1000;
            controls.rate_thresholds_symbol = true;
            controls.rate_thresholds_symbol_messages = 4;
            controls.rate_thresholds_symbol_milliseconds = 1000;
            controls.duplication_control = true;
            controls.duplication_control_seconds = 2;
        }
        if (username == "KILLSW") {
            controls.kill_switch_gross_executed_exposure = true;
            controls.kill_switch_gross_executed_exposure_dollars = 300;
            controls.kill_switch_gross_notional_exposure = true;
            controls.kill_switch_gross_notional_exposure_dollars = 2000;
            controls.cancel_on_disconnect = true;
        }
        if (username == "GROSSX") {
            controls.gross_exposure_check = true;
            controls.gross_exposure_check_measure = { "Open" };
            controls.gross_exposure_check_cancel_open_orders = { "Yes" };
            controls.gross_exposure_check_dollars = 1000;
        }
        if (username == "FIXRSK") {
            controls.share_size_control = true;
            controls.share_size_control_shares = 5000;
            controls.maximum_single_order_notional = true;
            controls.maximum_single_order_notional_dollars = 2000;
            controls.order_type_check_pre_market = true;
            controls.order_type_check_post_market = true;
            controls.order_type_check_short_sale = true;
            controls.order_type_check_short_sale_exempt = true;
            controls.restricted_stock_list = true;
            controls.restricted_stock_list_symbol = { "ZXZZT" };
            controls.market_impact_check = true;
            controls.duplication_control = true;
            controls.duplication_control_seconds = 2;
            controls.gross_exposure_check = true;
            controls.gross_exposure_check_measure = { "Open" };
            controls.gross_exposure_check_cancel_open_orders = { "Yes" };
            controls.gross_exposure_check_dollars = 1000;
            controls.cancel_on_disconnect = true;
        }
        return controls;
    }

    // What the gateway holds of a client for its risk controls, by the username it logs in as: kept the day,
    // across every connection it logs in on, as the port's Account is. Its orders are those it entered.
    struct Risk {
        std::string username{};   // the client's
        Controls controls{};   // its risk controls, as the venue declares them
        std::deque<std::int64_t> rate_thresholds_port{};   // RateThresholds.Port: when each of its messages within the window came, on the venue's clock
        std::map<std::string, std::deque<std::int64_t>, std::less<>> rate_thresholds_symbol{};   // RateThresholds.Symbol: the same, for the messages naming each instrument
        std::deque<std::pair<std::int64_t, std::string>> duplication_control{};   // DuplicationControl: when each order it entered within the window came, and what it is told apart by
        long double executed = 0;   // what its orders have executed: shares times the price, in the Ipc's price units, each side counted positive
        bool stopped = false;   // has a breach stopped it entering orders for the rest of the day?
    };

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
        Controls controls{};   // the risk controls the venue declares of the client it logged on as: none until it does
        Risk* risk = nullptr;   // what the gateway holds of the client it logged on as, for its risk controls: none until it does
        bool logged_out = false;   // did its session end by its logout, or its logon's refusal, rather than by a disruption?
        bool unextended = false;   // does its port keep its LOC Orders out of the Extended Trading Close, as the venue declares the client it logged on as
        std::uint32_t protection_percent = 0;   // how far through the book's best opposite price its port lets an order be priced, in hundredths of a percent of it, as the venue declares the client: 0 for none
        std::int64_t protection_amount = 0;   // and as an amount, at the Ipc's price decimals: 0 for none

        Client(Gateway& owner, std::size_t at)
            : gateway(owner), index(at), send([this](const char* data, std::size_t length) { gateway.write(connection, data, length); }),
              session(owner.config_, send, *this) {}

        bool login(std::string_view, std::string_view text, std::string& refusal) {
            const bool accepted = gateway.login(text, refusal);
            if (accepted) controls = controlled(protocol::field(text, Tag::SenderCompID));   // the risk controls the venue declares of it
            if (accepted) { unextended = unextending(protocol::field(text, Tag::SenderCompID)); }   // its port's choice for its LOC Orders
            if (accepted) { protecting(protocol::field(text, Tag::SenderCompID), protection_percent, protection_amount); }   // its port's limit on how far through the book's best opposite price an order is priced
            if (accepted) { risk = &gateway.risks_[std::string(protocol::field(text, Tag::SenderCompID))]; risk->username = std::string(protocol::field(text, Tag::SenderCompID)); risk->controls = controls; }   // what the gateway holds of the client, kept the day across its sessions
            logged_out = !accepted;
            return accepted;
        }
        void message(std::string_view type, std::string_view text) { gateway.message(index, type, text); }
        void logout() { logged_out = true; }   // the session ended by its logout, no disruption
    };

    // Does a client's port keep its LOC Orders out of the Extended Trading Close, as the venue declares it:
    // Nasdaq's "a Participant may opt to disable an LOC Order from participating" (Equity 4, Rule
    // 4702(b)(12)(A)).
    static bool unextending(std::string_view username) {
        return username == "FIXOPT";
    }

    // How far through the book's best opposite price each client's port lets an order be priced, as the venue
    // declares it: Nasdaq's Fat Finger Protection, "percentage-based and dollar-based controls are available"
    // (Equity 6, Section 5(m)) - a percent of that price, in hundredths of a percent, and an amount at the Ipc's
    // price decimals, each 0 for none. The engine measures it, holding the book.
    static void protecting(std::string_view username, std::uint32_t& percent, std::int64_t& amount) {
        if (username == "FATFNG") { percent = 500; amount = 200; return; }
        percent = 0;
        amount = 0;
    }

    // An order or a replace of a client, carrying its port's limit to the engine.
    template <typename Ipc>
    static void protect(Ipc& ipc, std::uint32_t percent, std::int64_t amount) {
        ipc.protection_percent.set(static_cast<std::remove_cvref_t<decltype(ipc.protection_percent.get().value())>>(percent));
        ipc.protection_amount.set(static_cast<std::remove_cvref_t<decltype(ipc.protection_amount.get().value())>>(amount));
    }

    bool login(std::string_view text, std::string& refusal) const {
        if (credentials_.empty()) return true;
        const auto found = credentials_.find(protocol::field(text, Tag::SenderCompID));
        const bool accepted = found != credentials_.end();
        if (!accepted) refusal = "credentials not recognised";
        return accepted;
    }

    // One application message from a client, recognised by its MsgType.
    void message(std::size_t client, std::string_view type, std::string_view m, const bool counted = false) {
        const auto now = clock_();
        if (clients_.at(client)->risk == nullptr) return;   // not logged in: nothing it sends is taken
        Risk& risk = *clients_.at(client)->risk;   // what the gateway holds of the client, for its risk controls
        if (!counted) {   // one taken now that waited was counted as it came
            if (risk.controls.rate_thresholds_port) tallied(risk.rate_thresholds_port, now, risk.controls.rate_thresholds_port_milliseconds * 1000000);   // RateThresholds.Port: every message it sends, within the window
        }

        if (type == "PQ" && protocol::field(m, Tag::PurgeRequestType) == "2") {   // OrderPurgeRequest: fix_disabled
            respond(client, "PR", [&](protocol::Writer& out) { to_fix_disabled(out, m, Order{}, now); }, now);
            entry_state_.message_blocks();   // it takes no new orders
            return;
        }

        if (type == "PQ" && protocol::field(m, Tag::PurgeRequestType) == "3") {   // OrderPurgeRequest: fix_enabled
            respond(client, "PR", [&](protocol::Writer& out) { to_fix_enabled(out, m, Order{}, now); }, now);
            entry_state_.message_unblocks();   // it takes new orders again
            return;
        }

        if (type == "G" && [&] { const auto at = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID)))); if (at == references_.end()) { return false; } const auto held = orders_.find(at->second); if (held == orders_.end()) { return false; } const Order& order = held->second; if (order.replaced_id != 0) { return false; } const std::string_view text = protocol::field(m, Tag::OrderQty); std::uint64_t whole = 0; const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), whole); if (text.empty() || error != std::errc{} || end != text.data() + text.size() || whole >= order.quantity) { return false; } if (!protocol::field(m, Tag::Side).empty() && protocol::field(m, Tag::Side) != order.entered_side) { return false; } if (!protocol::field(m, Tag::OrdType).empty() && protocol::field(m, Tag::OrdType) != order.entered_ord_type) { return false; } if (!protocol::field(m, Tag::Price).empty() && protocol::field(m, Tag::Price) != order.entered_price) { return false; } if (!protocol::field(m, Tag::ExecInst).empty() && protocol::field(m, Tag::ExecInst) != order.entered_exec_inst) { return false; } if (!protocol::field(m, Tag::DisplayInst).empty() && protocol::field(m, Tag::DisplayInst) != order.entered_display_inst) { return false; } if (!protocol::field(m, Tag::TimeInForce).empty() && protocol::field(m, Tag::TimeInForce) != order.entered_time_in_force) { return false; } if (!protocol::field(m, Tag::MinQty).empty() && protocol::field(m, Tag::MinQty) != order.entered_min_qty) { return false; } if (!protocol::field(m, Tag::MaxFloor).empty() && protocol::field(m, Tag::MaxFloor) != order.entered_max_floor) { return false; } if (!protocol::field(m, Tag::AIQStrategy).empty() && protocol::field(m, Tag::AIQStrategy) != order.entered_aiqstrategy) { return false; } if (!protocol::field(m, Tag::AIQGroupID).empty() && protocol::field(m, Tag::AIQGroupID) != order.entered_aiqgroup_id) { return false; } return true; }()) {   // OrderCancelReplaceRequest: fix_replace_lowered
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
                    order.id = gone->second.id;
                    order.status = gone->second.status;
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
            Order& order = orders_.at(found->second);
            [[maybe_unused]] const Order& replaced = order;   // the order it names, as every replace's refusals read it
            if (risk.controls.rate_thresholds_symbol) tallied(risk.rate_thresholds_symbol[std::string(std::string_view{replaced.entered_symbol})], now, risk.controls.rate_thresholds_symbol_milliseconds * 1000000);   // RateThresholds.Symbol: the messages it sent naming the instrument, within the window
            if (busy()) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_busy(out, m, replaced, now); }, now); return; }   // past its backlog limit: busy, the order standing
            if (risk.stopped) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_stopped_replace(out, m, replaced, now); }, now); return; }   // a breach stopped its client for the day
            if (!(text_excludes(protocol::field(m, Tag::ExecInst), "I"))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_rejected_inav_peg(out, m, replaced, now); }, now); return; }
            const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
            if (controls.share_size_control && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > controls.share_size_control_shares) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_share_size_replace(out, m, replaced, now); }, now); return; }
            if (controls.maximum_single_order_notional && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > controls.maximum_single_order_notional_dollars * 10000) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_notional_replace(out, m, replaced, now); }, now); return; }
            if (controls.maximum_single_order_notional && protocol::field(m, Tag::OrdType) == "1" && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * listing_luld_reference(std::string_view{replaced.entered_symbol}) > controls.maximum_single_order_notional_dollars * 10000) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_notional_unpriced_replace(out, m, replaced, now); }, now); return; }
            if (controls.order_type_check_pre_market && (heard_phase_announced_message_announcement_ == 'O' || heard_phase_announced_message_announcement_ == 'S') && (std::string_view{replaced.entered_time_in_force} == "1" || std::string_view{replaced.entered_time_in_force} == "3" || std::string_view{replaced.entered_time_in_force} == "5" || std::string_view{replaced.entered_time_in_force} == "6" || std::string_view{replaced.entered_time_in_force} == "A")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_pre_market_replace(out, m, replaced, now); }, now); return; }
            if (controls.order_type_check_post_market && (heard_phase_announced_message_announcement_ == 'M' || heard_phase_announced_message_announcement_ == 'E') && (std::string_view{replaced.entered_time_in_force} == "1" || std::string_view{replaced.entered_time_in_force} == "3" || std::string_view{replaced.entered_time_in_force} == "5" || std::string_view{replaced.entered_time_in_force} == "6" || std::string_view{replaced.entered_time_in_force} == "A")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_post_market_replace(out, m, replaced, now); }, now); return; }
            if (controls.order_type_check_post_market && std::string_view{replaced.entered_time_in_force} == "E") { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_after_hours_replace(out, m, replaced, now); }, now); return; }
            if (controls.market_impact_check && std::string_view{replaced.entered_side} == "1" && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > listing_luld_upper(std::string_view{replaced.entered_symbol})) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_market_impact_buy_replace(out, m, replaced, now); }, now); return; }
            if (controls.market_impact_check && (std::string_view{replaced.entered_side} == "2" || std::string_view{replaced.entered_side} == "5" || std::string_view{replaced.entered_side} == "6") && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) < listing_luld_lower(std::string_view{replaced.entered_symbol})) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_market_impact_sell_replace(out, m, replaced, now); }, now); return; }
            if (controls.average_daily_volume_check && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > std::max(listing_average_daily_volume(std::string_view{replaced.entered_symbol}), controls.average_daily_volume_check_minimum_shares) * controls.average_daily_volume_check_percent / 100) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_average_daily_volume_replace(out, m, replaced, now); }, now); return; }
            if (controls.rate_thresholds_port && static_cast<long double>(risk.rate_thresholds_port.size()) > controls.rate_thresholds_port_messages) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_port_rate_replace(out, m, replaced, now); }, now); return; }
            if (controls.rate_thresholds_symbol && static_cast<long double>(risk.rate_thresholds_symbol[std::string(std::string_view{replaced.entered_symbol})].size()) > controls.rate_thresholds_symbol_messages) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_symbol_rate_replace(out, m, replaced, now); }, now); return; }
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            order.lowered.push_back(order.reference);   // names it still, until the engine answers
            order.replaced_reference = order.reference;
            order.reference = std::string(protocol::field(m, Tag::ClOrdID));
            order.requested = order.reference;
            references_[{ client, order.reference }] = order.id;
            auto ipc = to_fix_replace_lowered(m, order);
            detail_ipc::emit_framed(emit_, 'D', ipc);
            return;
        }

        if (type == "D") {   // NewOrderSingle: fix_new_order
            if (risk.controls.rate_thresholds_symbol) tallied(risk.rate_thresholds_symbol[std::string(protocol::field(m, Tag::Symbol))], now, risk.controls.rate_thresholds_symbol_milliseconds * 1000000);   // RateThresholds.Symbol: the messages it sent naming the instrument, within the window
            if (!(!used_.contains({ client, std::string(protocol::field(m, Tag::ClOrdID)) }))) { return; }   // fix_duplicate_ignored: ignored, answered nothing
            const auto rejected = [&](auto&& report, std::string_view kind) {
                Order order{};
                order.id = numbered();
                order.reference = std::string(protocol::field(m, Tag::ClOrdID));
                order.client = client;
                order.account = account_;
                order.requested = order.reference;
                order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
                order.entered_side = std::string(protocol::field(m, Tag::Side));
                order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
                order.entered_display_inst = std::string(protocol::field(m, Tag::DisplayInst));
                order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
                order.entered_max_floor = std::string(protocol::field(m, Tag::MaxFloor));
                order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
                order.entered_aiqstrategy = std::string(protocol::field(m, Tag::AIQStrategy));
                order.entered_aiqgroup_id = std::string(protocol::field(m, Tag::AIQGroupID));
                order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
                order.entered_price = std::string(protocol::field(m, Tag::Price));
                order.entered_group_id = std::string(protocol::field(m, Tag::GroupId));
                const auto ipc = to_fix_new_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.price = ipc.price.get();   // none for a market order
                order.display = static_cast<char>(ipc.display.get().value());
                order.quantity = order.remaining;
                respond(client, kind, [&](protocol::Writer& out) { report(out, order); }, now);
            };
            if (busy()) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_busy(out, m, order, now, reported()); }, "8"); return; }   // past its backlog limit: busy
            if (risk.stopped) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_stopped(out, m, order, now, reported()); }, "8"); return; }   // a breach stopped its client for the day
            if (entry_state_.message_enter() == ::sim::gateway::entry_state::Refusal::Blocked) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_disabled(out, m, order, now, reported()); }, "8"); return; }   // its port asked to take no new orders
            if (!(number_in(protocol::field(m, Tag::OrderQty), 1, 999999))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_quantity(out, m, order, now, reported()); }, "8"); return; }
            if (!([](std::string_view text) { std::uint64_t value = 0; const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value); return text.empty() || (error == std::errc{} && end == text.data() + text.size() && value % 100 == 0); }(protocol::field(m, Tag::MinQty)))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_min_qty(out, m, order, now, reported()); }, "8"); return; }
            if (!(text_excludes(protocol::field(m, Tag::ExecInst), "I"))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_inav_peg(out, m, order, now, reported()); }, "8"); return; }
            if (!(listed_.contains(protocol::field(m, Tag::Symbol)))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_symbol(out, m, order, now, reported()); }, "8"); return; }
            if (!(protocol::field(m, Tag::Side) == "1" || protocol::field(m, Tag::Side) == "2" || protocol::field(m, Tag::Side) == "5" || protocol::field(m, Tag::Side) == "6")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_side(out, m, order, now, reported()); }, "8"); return; }
            if (!(protocol::field(m, Tag::AIQStrategy).empty() || protocol::field(m, Tag::AIQStrategy) == "*" || protocol::field(m, Tag::AIQStrategy) == "N" || protocol::field(m, Tag::AIQStrategy) == "Y" || protocol::field(m, Tag::AIQStrategy) == "D" || protocol::field(m, Tag::AIQStrategy) == "O" || protocol::field(m, Tag::AIQStrategy) == "W" || protocol::field(m, Tag::AIQStrategy) == "R" || protocol::field(m, Tag::AIQStrategy) == "y" || protocol::field(m, Tag::AIQStrategy) == "d" || protocol::field(m, Tag::AIQStrategy) == "o" || protocol::field(m, Tag::AIQStrategy) == "w" || protocol::field(m, Tag::AIQStrategy) == "r" || protocol::field(m, Tag::AIQStrategy) == "Z" || protocol::field(m, Tag::AIQStrategy) == "E" || protocol::field(m, Tag::AIQStrategy) == "P" || protocol::field(m, Tag::AIQStrategy) == "X" || protocol::field(m, Tag::AIQStrategy) == "S" || protocol::field(m, Tag::AIQStrategy) == "0" || protocol::field(m, Tag::AIQStrategy) == "1" || protocol::field(m, Tag::AIQStrategy) == "2" || protocol::field(m, Tag::AIQStrategy) == "4" || protocol::field(m, Tag::AIQStrategy) == "5")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_aiq(out, m, order, now, reported()); }, "8"); return; }
            if (!(protocol::field(m, Tag::OrdType) == "1" || protocol::field(m, Tag::OrdType) == "2")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_type(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::OrdType) == "2" && !(!protocol::field(m, Tag::Price).empty())) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_unpriced(out, m, order, now, reported()); }, "8"); return; }
            if (!(number_in(protocol::field(m, Tag::Price), 0, 199999.99))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_price(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::TimeInForce) == "6" && !(by_today(protocol::field(m, Tag::ExpireTime)))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_expire_later(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::Side) == "5" && !(protocol::field(m, Tag::LocateReqd) == "N")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_locate_short(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::Side) == "6" && !(protocol::field(m, Tag::LocateReqd) == "N")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_locate_exempt(out, m, order, now, reported()); }, "8"); return; }
            const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
            if (controls.share_size_control && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > controls.share_size_control_shares) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_share_size(out, m, order, now, reported()); }, "8"); return; }
            if (controls.maximum_single_order_notional && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > controls.maximum_single_order_notional_dollars * 10000) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_notional(out, m, order, now, reported()); }, "8"); return; }
            if (controls.maximum_single_order_notional && protocol::field(m, Tag::OrdType) == "1" && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * listing_luld_reference(protocol::field(m, Tag::Symbol)) > controls.maximum_single_order_notional_dollars * 10000) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_notional_unpriced(out, m, order, now, reported()); }, "8"); return; }
            if (controls.restricted_stock_list && listed_in(controls.restricted_stock_list_symbol, protocol::field(m, Tag::Symbol))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_restricted(out, m, order, now, reported()); }, "8"); return; }
            if (controls.hard_to_borrow_list && (protocol::field(m, Tag::Side) == "5" || protocol::field(m, Tag::Side) == "6") && listed_in(controls.hard_to_borrow_list_symbol, protocol::field(m, Tag::Symbol))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_hard_to_borrow(out, m, order, now, reported()); }, "8"); return; }
            if (controls.order_type_check_pre_market && (heard_phase_announced_message_announcement_ == 'O' || heard_phase_announced_message_announcement_ == 'S') && (protocol::field(m, Tag::TimeInForce) == "1" || protocol::field(m, Tag::TimeInForce) == "3" || protocol::field(m, Tag::TimeInForce) == "5" || protocol::field(m, Tag::TimeInForce) == "6" || protocol::field(m, Tag::TimeInForce) == "A")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_pre_market(out, m, order, now, reported()); }, "8"); return; }
            if (controls.order_type_check_post_market && (heard_phase_announced_message_announcement_ == 'M' || heard_phase_announced_message_announcement_ == 'E') && (protocol::field(m, Tag::TimeInForce) == "1" || protocol::field(m, Tag::TimeInForce) == "3" || protocol::field(m, Tag::TimeInForce) == "5" || protocol::field(m, Tag::TimeInForce) == "6" || protocol::field(m, Tag::TimeInForce) == "A")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_post_market(out, m, order, now, reported()); }, "8"); return; }
            if (controls.order_type_check_post_market && protocol::field(m, Tag::TimeInForce) == "E") { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_after_hours(out, m, order, now, reported()); }, "8"); return; }
            if (controls.order_type_check_short_sale && protocol::field(m, Tag::Side) == "5") { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_short_sale(out, m, order, now, reported()); }, "8"); return; }
            if (controls.order_type_check_short_sale_exempt && protocol::field(m, Tag::Side) == "6") { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_short_sale_exempt(out, m, order, now, reported()); }, "8"); return; }
            if (controls.market_impact_check && protocol::field(m, Tag::Side) == "1" && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > listing_luld_upper(protocol::field(m, Tag::Symbol))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_market_impact_buy(out, m, order, now, reported()); }, "8"); return; }
            if (controls.market_impact_check && (protocol::field(m, Tag::Side) == "2" || protocol::field(m, Tag::Side) == "5" || protocol::field(m, Tag::Side) == "6") && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) < listing_luld_lower(protocol::field(m, Tag::Symbol))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_market_impact_sell(out, m, order, now, reported()); }, "8"); return; }
            if (controls.average_daily_volume_check && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > std::max(listing_average_daily_volume(protocol::field(m, Tag::Symbol)), controls.average_daily_volume_check_minimum_shares) * controls.average_daily_volume_check_percent / 100) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_average_daily_volume(out, m, order, now, reported()); }, "8"); return; }
            if (controls.rate_thresholds_port && static_cast<long double>(risk.rate_thresholds_port.size()) > controls.rate_thresholds_port_messages) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_port_rate(out, m, order, now, reported()); }, "8"); return; }
            if (controls.rate_thresholds_symbol && static_cast<long double>(risk.rate_thresholds_symbol[std::string(protocol::field(m, Tag::Symbol))].size()) > controls.rate_thresholds_symbol_messages) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_symbol_rate(out, m, order, now, reported()); }, "8"); return; }
            const std::string key_fix_risk_duplicate = std::string(protocol::field(m, Tag::Symbol)) + '\x1f' + std::string(protocol::field(m, Tag::Side)) + '\x1f' + std::string(protocol::field(m, Tag::OrderQty)) + '\x1f' + std::string(protocol::field(m, Tag::Price)) + '\x1f' + std::string(protocol::field(m, Tag::TimeInForce));   // what it is told apart by, for a duplicate
            if (controls.duplication_control && duplicated(risk.duplication_control, now, controls.duplication_control_seconds * 1000000000, key_fix_risk_duplicate)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_duplicate(out, m, order, now, reported()); }, "8"); return; }
            const auto asked = to_fix_new_order(m, Order{});   // what the engine would be told of it, which its client's exposure values
            const long double priced = (asked.price.get().has_value() ? static_cast<long double>(asked.price.get().value()) : listing_luld_reference(protocol::field(m, Tag::Symbol)));   // what its open shares are valued at by its client's exposure
            if (broken(risk, static_cast<long double>(asked.quantity.get().value()) * priced, 0)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_stopped(out, m, order, now, reported()); }, "8"); return; }   // admitted, it would breach a limit of its client's
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            Order order{ numbered(), std::string(protocol::field(m, Tag::ClOrdID)), 0, client, account_, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, 0, {}, 0, {}, {}, {}, 0, 0 };
            auto ipc = to_fix_new_order(m, order);
            if (clients_.at(client)->unextended) { ipc.extended_close.set(static_cast<std::remove_cvref_t<decltype(ipc.extended_close.get().value())>>('N')); }   // its port keeps its LOC Orders out of the Extended Trading Close
            protect(ipc, clients_.at(client)->protection_percent, clients_.at(client)->protection_amount);   // its port's limit on how far through the book's best opposite price an order is priced
            order.remaining = ipc.quantity.get().value();
            order.price = ipc.price.get();   // none for a market order
            order.display = static_cast<char>(ipc.display.get().value());
            order.valued = priced;
            order.owner = risk.username;   // the client that entered it
            order.quantity = order.remaining;
            order.requested = order.reference;
            order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
            order.entered_side = std::string(protocol::field(m, Tag::Side));
            order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
            order.entered_display_inst = std::string(protocol::field(m, Tag::DisplayInst));
            order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
            order.entered_max_floor = std::string(protocol::field(m, Tag::MaxFloor));
            order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
            order.entered_aiqstrategy = std::string(protocol::field(m, Tag::AIQStrategy));
            order.entered_aiqgroup_id = std::string(protocol::field(m, Tag::AIQGroupID));
            order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
            order.entered_price = std::string(protocol::field(m, Tag::Price));
            order.entered_group_id = std::string(protocol::field(m, Tag::GroupId));
            order.request = std::string(m);   // answered once the engine has it
            orders_[order.id] = order;
            references_[{ client, order.reference }] = order.id;
            detail_ipc::emit_framed(emit_, 'N', ipc);
            if (controls.duplication_control) risk.duplication_control.emplace_back(now, key_fix_risk_duplicate);   // DuplicationControl: an order it entered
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
                    order.id = gone->second.id;
                    order.status = gone->second.status;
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
            if (risk.controls.rate_thresholds_symbol) tallied(risk.rate_thresholds_symbol[std::string(orders_.at(found->second).entered_symbol)], now, risk.controls.rate_thresholds_symbol_milliseconds * 1000000);   // RateThresholds.Symbol: the messages it sent naming the instrument, within the window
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
                    order.id = gone->second.id;
                    order.status = gone->second.status;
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
            if (protocol::field(m, Tag::Side) != replaced.entered_side) {   // names what it must match otherwise than the order was entered with
                respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_unmatched(out, m, replaced, now); }, now);
                return;
            }
            if (risk.controls.rate_thresholds_symbol) tallied(risk.rate_thresholds_symbol[std::string(std::string_view{replaced.entered_symbol})], now, risk.controls.rate_thresholds_symbol_milliseconds * 1000000);   // RateThresholds.Symbol: the messages it sent naming the instrument, within the window
            if (busy()) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_busy(out, m, replaced, now); }, now); return; }   // past its backlog limit: busy, the order standing
            if (risk.stopped) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_stopped_replace(out, m, replaced, now); }, now); return; }   // a breach stopped its client for the day
            if (!(text_excludes(protocol::field(m, Tag::ExecInst), "I"))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_rejected_inav_peg(out, m, replaced, now); }, now); return; }
            const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
            if (controls.share_size_control && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > controls.share_size_control_shares) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_share_size_replace(out, m, replaced, now); }, now); return; }
            if (controls.maximum_single_order_notional && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > controls.maximum_single_order_notional_dollars * 10000) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_notional_replace(out, m, replaced, now); }, now); return; }
            if (controls.maximum_single_order_notional && protocol::field(m, Tag::OrdType) == "1" && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * listing_luld_reference(std::string_view{replaced.entered_symbol}) > controls.maximum_single_order_notional_dollars * 10000) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_notional_unpriced_replace(out, m, replaced, now); }, now); return; }
            if (controls.order_type_check_pre_market && (heard_phase_announced_message_announcement_ == 'O' || heard_phase_announced_message_announcement_ == 'S') && (std::string_view{replaced.entered_time_in_force} == "1" || std::string_view{replaced.entered_time_in_force} == "3" || std::string_view{replaced.entered_time_in_force} == "5" || std::string_view{replaced.entered_time_in_force} == "6" || std::string_view{replaced.entered_time_in_force} == "A")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_pre_market_replace(out, m, replaced, now); }, now); return; }
            if (controls.order_type_check_post_market && (heard_phase_announced_message_announcement_ == 'M' || heard_phase_announced_message_announcement_ == 'E') && (std::string_view{replaced.entered_time_in_force} == "1" || std::string_view{replaced.entered_time_in_force} == "3" || std::string_view{replaced.entered_time_in_force} == "5" || std::string_view{replaced.entered_time_in_force} == "6" || std::string_view{replaced.entered_time_in_force} == "A")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_post_market_replace(out, m, replaced, now); }, now); return; }
            if (controls.order_type_check_post_market && std::string_view{replaced.entered_time_in_force} == "E") { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_after_hours_replace(out, m, replaced, now); }, now); return; }
            if (controls.market_impact_check && std::string_view{replaced.entered_side} == "1" && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > listing_luld_upper(std::string_view{replaced.entered_symbol})) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_market_impact_buy_replace(out, m, replaced, now); }, now); return; }
            if (controls.market_impact_check && (std::string_view{replaced.entered_side} == "2" || std::string_view{replaced.entered_side} == "5" || std::string_view{replaced.entered_side} == "6") && !(protocol::field(m, Tag::OrdType) == "1") && static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) < listing_luld_lower(std::string_view{replaced.entered_symbol})) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_market_impact_sell_replace(out, m, replaced, now); }, now); return; }
            if (controls.average_daily_volume_check && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > std::max(listing_average_daily_volume(std::string_view{replaced.entered_symbol}), controls.average_daily_volume_check_minimum_shares) * controls.average_daily_volume_check_percent / 100) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_average_daily_volume_replace(out, m, replaced, now); }, now); return; }
            if (controls.rate_thresholds_port && static_cast<long double>(risk.rate_thresholds_port.size()) > controls.rate_thresholds_port_messages) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_port_rate_replace(out, m, replaced, now); }, now); return; }
            if (controls.rate_thresholds_symbol && static_cast<long double>(risk.rate_thresholds_symbol[std::string(std::string_view{replaced.entered_symbol})].size()) > controls.rate_thresholds_symbol_messages) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_symbol_rate_replace(out, m, replaced, now); }, now); return; }
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            std::string carried(m);   // the replace, with what it leaves out as the order was entered with it
            if (protocol::field(m, Tag::TimeInForce).empty() && !replaced.entered_time_in_force.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::TimeInForce))).append("=").append(replaced.entered_time_in_force).append("\x01");
            if (protocol::field(m, Tag::DisplayInst).empty() && !replaced.entered_display_inst.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::DisplayInst))).append("=").append(replaced.entered_display_inst).append("\x01");
            if (protocol::field(m, Tag::ExecInst).empty() && !replaced.entered_exec_inst.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::ExecInst))).append("=").append(replaced.entered_exec_inst).append("\x01");
            if (protocol::field(m, Tag::MaxFloor).empty() && !replaced.entered_max_floor.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::MaxFloor))).append("=").append(replaced.entered_max_floor).append("\x01");
            if (protocol::field(m, Tag::MinQty).empty() && !replaced.entered_min_qty.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::MinQty))).append("=").append(replaced.entered_min_qty).append("\x01");
            if (protocol::field(m, Tag::AIQStrategy).empty() && !replaced.entered_aiqstrategy.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::AIQStrategy))).append("=").append(replaced.entered_aiqstrategy).append("\x01");
            if (protocol::field(m, Tag::AIQGroupID).empty() && !replaced.entered_aiqgroup_id.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::AIQGroupID))).append("=").append(replaced.entered_aiqgroup_id).append("\x01");
            const auto asked = to_fix_replace_order(carried, replaced);   // what the engine would be told of it, which its client's exposure values
            const long double priced = (asked.price.get().has_value() ? static_cast<long double>(asked.price.get().value()) : listing_luld_reference(std::string_view{replaced.entered_symbol}));   // what its open shares are valued at by its client's exposure
            if (broken(risk, static_cast<long double>(asked.quantity.get().value()) * priced, static_cast<long double>(replaced.remaining) * replaced.valued)) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_stopped_replace(out, m, replaced, now); }, now); return; }   // admitted, it would breach a limit of its client's
            Order order = replaced;
            order.first_id = 0;   // a replacement is reported by its own id
            order.lowered.clear();   // the order's it replaces, not its own
            if (!protocol::field(m, Tag::TimeInForce).empty()) order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
            if (!protocol::field(m, Tag::DisplayInst).empty()) order.entered_display_inst = std::string(protocol::field(m, Tag::DisplayInst));
            if (!protocol::field(m, Tag::ExecInst).empty()) order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
            if (!protocol::field(m, Tag::MaxFloor).empty()) order.entered_max_floor = std::string(protocol::field(m, Tag::MaxFloor));
            if (!protocol::field(m, Tag::MinQty).empty()) order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
            if (!protocol::field(m, Tag::AIQStrategy).empty()) order.entered_aiqstrategy = std::string(protocol::field(m, Tag::AIQStrategy));
            if (!protocol::field(m, Tag::AIQGroupID).empty()) order.entered_aiqgroup_id = std::string(protocol::field(m, Tag::AIQGroupID));
            if (!protocol::field(m, Tag::Side).empty()) order.entered_side = std::string(protocol::field(m, Tag::Side));
            if (!protocol::field(m, Tag::OrdType).empty()) order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
            if (!protocol::field(m, Tag::Price).empty()) order.entered_price = std::string(protocol::field(m, Tag::Price));
            order.id = numbered();
            order.reference = std::string(protocol::field(m, Tag::ClOrdID));
            order.requested = order.reference;
            order.replaced_id = replaced.id;
            order.replaced_reference = replaced.reference;
            order.asked = carried;
            auto ipc = to_fix_replace_order(carried, order);
            if (clients_.at(client)->unextended) { ipc.extended_close.set(static_cast<std::remove_cvref_t<decltype(ipc.extended_close.get().value())>>('N')); }   // its port keeps its LOC Orders out of the Extended Trading Close
            protect(ipc, clients_.at(client)->protection_percent, clients_.at(client)->protection_amount);   // its port's limit on how far through the book's best opposite price an order is priced
            order.quantity = ipc.quantity.get().value() + (replaced.quantity - replaced.remaining);   // the whole, its executions included
            order.remaining = ipc.quantity.get().value();
            order.price = ipc.price.get();   // none for a market order
            order.display = static_cast<char>(ipc.display.get().value());
            order.valued = priced;
            replacing_[replaced.id] = order.id;
            orders_[order.id] = order;
            references_[{ client, order.reference }] = order.id;
            detail_ipc::emit_framed(emit_, 'M', ipc);
            return;
        }

        if (type == "PQ" && protocol::field(m, Tag::PurgeRequestType) == "1") {   // OrderPurgeRequest: fix_purge_orders
            if (protocol::field(m, Tag::PurgeRequestType) == "1") { respond(client, "PR", [&](protocol::Writer& out) { to_fix_purged(out, m, Order{}, now); }, now); }
            std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
            for (const auto& [id, held] : orders_) { if ((protocol::field(m, Tag::Symbol).empty() || held.entered_symbol == protocol::field(m, Tag::Symbol)) && (protocol::field(m, Tag::Side).empty() || held.entered_side == protocol::field(m, Tag::Side)) && (protocol::field(m, Tag::GroupId).empty() || held.entered_group_id == protocol::field(m, Tag::GroupId))) { taken.push_back(id); } }
            for (const auto id : taken) {
                const auto found = orders_.find(id);
                if (found == orders_.end()) { continue; }
                const Order& order = found->second;
                auto ipc = to_fix_purge_orders(m, order);
                detail_ipc::emit_framed(emit_, 'C', ipc);
            }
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

    // An order the engine lowered where it stands: its size and what is open, by the shares taken; one left with nothing is canceled.
    void lower(std::uint64_t id, std::uint64_t shares) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        const std::uint64_t taken = std::min(shares, found->second.remaining);
        found->second.remaining -= taken;
        found->second.quantity -= taken;
        if (found->second.remaining == 0) close(id);
    }

    // A reference an order was known by names it no more, unless another order has it now.
    void forget(const Order& order, const std::string& reference, std::uint64_t id) {
        if (const auto named = references_.find({ order.client, reference }); named != references_.end() && named->second == id) references_.erase(named);
    }

    // The engine's answer to the oldest replace lowering an order that it had not answered. Taken, the reference the
    // replace took from the order names it no more; refused, the one it gave never did. Either way each reference
    // kept names an order held: a request naming any other names none.
    void lowered(std::uint64_t id, const bool taken) {
        const auto found = orders_.find(id);
        if (found == orders_.end() || found->second.lowered.empty()) return;
        Order& order = found->second;
        const std::string gone = taken ? order.lowered.front() : order.lowered.size() > 1 ? order.lowered[1] : order.reference;   // refused, with another since: that one named it by a reference it never had
        if (taken) {
            order.lowered.erase(order.lowered.begin());
        } else if (order.lowered.size() > 1) {
            order.lowered.erase(order.lowered.begin() + 1);
        } else {
            order.reference = order.lowered.front();   // its reference as before
            order.requested = order.reference;
            order.lowered.clear();
        }
        if (gone != order.reference && std::find(order.lowered.begin(), order.lowered.end(), gone) == order.lowered.end()) forget(order, gone, id);   // unless a replace gave it the reference it had
    }

    // Shares executed on an order; a filled order is no longer open.
    void fill(std::uint64_t id, std::uint64_t shares) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        found->second.remaining -= std::min(shares, found->second.remaining);
        if (found->second.remaining == 0) close(id, '2');
    }

    void close(std::uint64_t id, const char status = '4') {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        closed_[{ found->second.client, found->second.reference }] = { id, status };
        references_.erase({ found->second.client, found->second.reference });
        for (const auto& former : found->second.lowered) forget(found->second, former, id);
        if (!found->second.fills.empty()) { traded_.insert(orders_.extract(found)); return; }   // kept the day, for a match broken's answer
        orders_.erase(found);
    }

    // An order the gateway holds open, or closed after it traded; none where it holds neither.
    const Order* traded(std::uint64_t id) const {
        if (const auto open = orders_.find(id); open != orders_.end()) return &open->second;
        if (const auto kept = traded_.find(id); kept != traded_.end()) return &kept->second;
        return nullptr;
    }

    // Is a value one of a list a client's risk control states?
    static bool listed_in(const std::vector<std::string_view>& list, std::string_view value) {
        return std::find(list.begin(), list.end(), value) != list.end();
    }

    // An instrument's <Listing><LuldReference>, as the store said it, by the instrument a request names: 0 for one not heard of.
    long double listing_luld_reference(const auto& instrument) const {
        const auto found = listed_.find(instrument);
        return found != listed_.end() ? found->second.luld_reference : 0;
    }

    // An instrument's <Listing><LuldUpper>, as the store said it, by the instrument a request names: 0 for one not heard of.
    long double listing_luld_upper(const auto& instrument) const {
        const auto found = listed_.find(instrument);
        return found != listed_.end() ? found->second.luld_upper : 0;
    }

    // An instrument's <Listing><LuldLower>, as the store said it, by the instrument a request names: 0 for one not heard of.
    long double listing_luld_lower(const auto& instrument) const {
        const auto found = listed_.find(instrument);
        return found != listed_.end() ? found->second.luld_lower : 0;
    }

    // An instrument's <Listing><AverageDailyVolume>, as the store said it, by the instrument a request names: 0 for one not heard of.
    long double listing_average_daily_volume(const auto& instrument) const {
        const auto found = listed_.find(instrument);
        return found != listed_.end() ? found->second.average_daily_volume : 0;
    }

    // A client's message tallied in a rolling window: when each within it came, this one last, those older let
    // go. How many there are.
    static std::size_t tallied(std::deque<std::int64_t>& times, std::int64_t now, long double window) {
        times.push_back(now);
        while (!times.empty() && times.front() <= now - static_cast<std::int64_t>(window)) times.pop_front();
        return times.size();
    }

    // Is an order a duplicate of one its client entered within the window, told apart by the same? Those older
    // are let go.
    static bool duplicated(std::deque<std::pair<std::int64_t, std::string>>& entered, std::int64_t now, long double window, const std::string& key) {
        while (!entered.empty() && entered.front().first <= now - static_cast<std::int64_t>(window)) entered.pop_front();
        return std::any_of(entered.begin(), entered.end(), [&](const auto& each) { return each.second == key; });
    }

    // What a client's open orders leave open: each one's open shares at the price it is valued at.
    long double opened(const Risk& risk) const {
        long double open = 0;
        for (const auto& held : orders_) if (held.second.owner == risk.username) open += static_cast<long double>(held.second.remaining) * held.second.valued;
        return open;
    }

    // An execution of an order a client entered, counted in what its orders have executed: the client, or none.
    Risk* exposed(std::uint64_t id, std::uint64_t shares, long double price) {
        const auto found = orders_.find(id);
        if (found == orders_.end() || found->second.owner.empty()) return nullptr;
        const auto risk = risks_.find(found->second.owner);
        if (risk == risks_.end()) return nullptr;
        risk->second.executed += static_cast<long double>(shares) * price;
        return &risk->second;
    }

    // Is a limit of a client's broken, were `entering` more left open and `leaving` less: what its orders have
    // executed, or leave open, past what it declares? Broken, the client is stopped for the rest of the day and
    // what that breach cancels is canceled. A client stopped stays so.
    bool broken(Risk& risk, long double entering, long double leaving) {
        if (risk.stopped) return true;
        const long double executed = risk.executed;
        const long double open = opened(risk) + entering - leaving;
        if (!risk.stopped && risk.controls.kill_switch_gross_executed_exposure && executed > risk.controls.kill_switch_gross_executed_exposure_dollars * 10000) { risk.stopped = true; canceled_fix_kill_switch_executed(risk); }   // KillSwitch.GrossExecutedExposure
        if (!risk.stopped && risk.controls.kill_switch_gross_notional_exposure && (executed + open) > risk.controls.kill_switch_gross_notional_exposure_dollars * 10000) { risk.stopped = true; canceled_fix_kill_switch_notional(risk); }   // KillSwitch.GrossNotionalExposure
        if (!risk.stopped && risk.controls.gross_exposure_check && listed_in(risk.controls.gross_exposure_check_measure, "Open") && open > risk.controls.gross_exposure_check_dollars * 10000) { risk.stopped = true; canceled_fix_gross_exposure_open(risk); }   // GrossExposureCheck
        if (!risk.stopped && risk.controls.gross_exposure_check && listed_in(risk.controls.gross_exposure_check_measure, "Executed") && executed > risk.controls.gross_exposure_check_dollars * 10000) { risk.stopped = true; canceled_fix_gross_exposure_executed(risk); }   // GrossExposureCheck
        if (!risk.stopped && risk.controls.gross_exposure_check && listed_in(risk.controls.gross_exposure_check_measure, "Notional") && (executed + open) > risk.controls.gross_exposure_check_dollars * 10000) { risk.stopped = true; canceled_fix_gross_exposure_notional(risk); }   // GrossExposureCheck
        return risk.stopped;
    }

    // The client's open orders fix_kill_switch_executed cancels (KillSwitch.GrossExecutedExposure), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_kill_switch_executed(const Risk& risk) {
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            std::string asked;   // the cancel its client would send of it, as it was entered: what fix_cancel_order reads
            asked.append("\x01").append(std::to_string(Tag::Symbol)).append("=").append(held->second.entered_symbol).append("\x01");
            auto ipc = to_fix_cancel_order(asked, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // The client's open orders fix_kill_switch_notional cancels (KillSwitch.GrossNotionalExposure), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_kill_switch_notional(const Risk& risk) {
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            std::string asked;   // the cancel its client would send of it, as it was entered: what fix_cancel_order reads
            asked.append("\x01").append(std::to_string(Tag::Symbol)).append("=").append(held->second.entered_symbol).append("\x01");
            auto ipc = to_fix_cancel_order(asked, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // The client's open orders fix_gross_exposure_open cancels (GrossExposureCheck), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_gross_exposure_open(const Risk& risk) {
        if (!(listed_in(risk.controls.gross_exposure_check_cancel_open_orders, "Yes"))) return;   // the client's choice
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            std::string asked;   // the cancel its client would send of it, as it was entered: what fix_cancel_order reads
            asked.append("\x01").append(std::to_string(Tag::Symbol)).append("=").append(held->second.entered_symbol).append("\x01");
            auto ipc = to_fix_cancel_order(asked, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // The client's open orders fix_gross_exposure_executed cancels (GrossExposureCheck), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_gross_exposure_executed(const Risk& risk) {
        if (!(listed_in(risk.controls.gross_exposure_check_cancel_open_orders, "Yes"))) return;   // the client's choice
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            std::string asked;   // the cancel its client would send of it, as it was entered: what fix_cancel_order reads
            asked.append("\x01").append(std::to_string(Tag::Symbol)).append("=").append(held->second.entered_symbol).append("\x01");
            auto ipc = to_fix_cancel_order(asked, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // The client's open orders fix_gross_exposure_notional cancels (GrossExposureCheck), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_gross_exposure_notional(const Risk& risk) {
        if (!(listed_in(risk.controls.gross_exposure_check_cancel_open_orders, "Yes"))) return;   // the client's choice
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('Z');
            std::string asked;   // the cancel its client would send of it, as it was entered: what fix_cancel_order reads
            asked.append("\x01").append(std::to_string(Tag::Symbol)).append("=").append(held->second.entered_symbol).append("\x01");
            auto ipc = to_fix_cancel_order(asked, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // The client's open orders fix_cancel_on_disconnect cancels (CancelOnDisconnect), each as fix_cancel_order cancels an order, marked 'L'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_cancel_on_disconnect(const Risk& risk) {
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username && !(held.second.entered_time_in_force == "2" || held.second.entered_time_in_force == "7")) taken.push_back(held.first);
        for (const auto id : taken) {
            const auto held = orders_.find(id);
            if (held == orders_.end()) continue;
            held->second.pending = static_cast<char>('L');
            std::string asked;   // the cancel its client would send of it, as it was entered: what fix_cancel_order reads
            asked.append("\x01").append(std::to_string(Tag::Symbol)).append("=").append(held->second.entered_symbol).append("\x01");
            auto ipc = to_fix_cancel_order(asked, held->second);
            detail_ipc::emit_framed(emit_, 'C', ipc);
        }
    }

    // A client's session ended other than by its logout: what each breach of its made so does.
    void disconnected(const Risk& risk) {
        if (risk.controls.cancel_on_disconnect) canceled_fix_cancel_on_disconnect(risk);   // CancelOnDisconnect
    }

    Emit emit_;
    // Does the port take new orders, as Omi.Gateways.EntryState says? Its one instance, held here: the gateway serves one port, whichever of its comp ids asks, so no lookup is made on any message.
    ::sim::gateway::entry_state::Machine entry_state_{};
    // Each fact of an instrument's listing the risk controls read, as the store said it.
    struct Known {
        long double luld_reference = 0;
        long double luld_upper = 0;
        long double luld_lower = 0;
        long double average_daily_volume = 0;
    };
    std::size_t listing_ = 0;   // how many instruments the venue's store lists, as each it says tells: none known before the first
    std::map<std::string, Known, std::less<>> listed_;   // every instrument heard, by what a request names it by
    std::vector<std::pair<std::size_t, std::string>> early_;   // what clients sent before every instrument was heard, in order
    Clock clock_;
    protocol::AcceptorConfig config_{};
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::size_t, Connection> connections_;
    std::size_t next_connection_ = 0;   // connection numbers, never reused
    std::map<std::string, std::size_t, std::less<>> comp_ids_;   // each comp id's session, by its number
    std::map<std::string, std::string, std::less<>> credentials_;
    std::int64_t heard_phase_announced_message_announcement_ = 0;   // the latest announcement of the engine's phase_announced_message, which a client risk control reads: 0 before it hears one
    std::map<std::string, Risk, std::less<>> risks_;   // what the gateway holds of each client for its risk controls, by the name it logs on with: kept the day
    std::size_t account_;   // the Account its port is bound to: the gateway's place among the venue's gateways
    // Is it busy? Past its backlog limit it is, and stays so until it holds fewer than half of it.
    bool busy() {
        if (backlog_limit_ == 0) { return false; }
        const std::size_t held = backlog_held_();
        if (!busy_ && held > backlog_limit_) { busy_ = true; }
        else if (busy_ && held < backlog_limit_ / 2) { busy_ = false; }
        return busy_;
    }
    std::size_t backlog_limit_ = 0;   // the most messages it holds unread before it is busy (its backlog rule); 0 where it is off
    std::function<std::size_t()> backlog_held_ = [] { return std::size_t{0}; };   // what it holds unread
    bool busy_ = false;   // past its limit, and not yet back under half of it
    std::map<std::uint64_t, Order> orders_;
    std::map<std::uint64_t, Order> traded_;   // orders that traded and have closed, kept the day: a match broken is told their owners
    std::map<std::pair<std::size_t, std::string>, std::uint64_t, std::less<>> references_;
    struct Closed { std::uint64_t id = 0; char status = 0; };   // an order that has left the book, and how it ended
    std::map<std::pair<std::size_t, std::string>, Closed, std::less<>> closed_;   // the day's orders that have left the book, which a late request is refused naming
    std::map<std::uint64_t, std::uint64_t> replacing_;   // an order a replace is asked of, and the number the gateway gave its replacement
    std::map<std::uint64_t, std::vector<Held>> held_;   // requests on a replacement the engine has not answered, by its number
    std::map<std::pair<std::size_t, std::string>, std::uint64_t, std::less<>> awaiting_;   // the references held replaces will give, and the queue each waits in

    // What it takes, written to its journal: not while it takes its journal in again, nor bytes it held for
    // an engine event, written as they came. A client's input reaches the system before anything it sends
    // the sequencer, so no order the sequencer holds is missing from it (JUDGEMENT: one written and not sent,
    // the gateway stopped between, is held as sent and never answered).
    void took(char kind, std::size_t connection, const char* bytes, std::size_t length) {
        if (!inputs_ || *quiet_ || in_event_) return;
        inputs_->write(kind, sim::clock::now_nanos(), connection, bytes, length);
        if (kind != 'E') inputs_->flush();   // an engine event in the pass's tick
    }

    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn

    // The number of the next order admitted, and the gateway's next after it.
    std::uint64_t numbered() {
        // Served, its turns are counted from those it keeps, and next_id_ stays its first: the k-th
        // turn kept is k - 1 steps past it, so one started again never gives a number twice.
        if (kept_) return next_id_ + (kept_->next() - 1) * step_;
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
    std::set<std::pair<std::size_t, std::string>> used_;   // every reference a session has given an order, which none may give again
    std::optional<sim::restart::Numbers> kept_;   // where a served venue's gateway keeps the numbers it gives
    std::optional<sim::restart::Inputs> inputs_;   // the journal of what it takes in, where it keeps one
    bool* quiet_ = nullptr;   // the loop's: set while it takes its journal in again
    bool in_event_ = false;   // taking an engine event
    std::vector<std::string> again_;   // the engine events its journal held, until the engine has made each again
    std::size_t made_again_ = 0;   // how many of them it has made again
    bool differed_ = false;   // has one made again differed from the one it took
};

}  // namespace sim::orderentry::fix
