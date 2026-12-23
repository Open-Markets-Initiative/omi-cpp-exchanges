#pragma once

#include <algorithm>
#include <array>
#include <set>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <charconv>
#include <initializer_list>
#include <vector>
#include "FixAcceptor.hpp"
#include "../ipc/IpcBus.hpp"
#include "internal/matchingengine-ipc/v2026/structs/NewOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/ReplaceOrderMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/TradeBrokenMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderCanceledMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReducedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderEliminatedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderReplacedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/CancelRefusedMessage.hpp"
#include "internal/matchingengine-ipc/v2026/structs/OrderRestedMessage.hpp"

namespace sim::orderentry {

namespace protocol = ::iexequities::order_entry;
namespace ipc_ns = ::iex::iexequities::matchingengine::ipc::v2026;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The tags the gateway reads and writes, as Iex.IexEquities.OrderEntry.Fix.v3.12 numbers them.
struct Tag {
    static constexpr std::uint32_t Account = 1;
    static constexpr std::uint32_t AntiInternalizationQualifiersAIQID = 7928;
    static constexpr std::uint32_t AvgPrice = 6;
    static constexpr std::uint32_t ClOrdID = 11;
    static constexpr std::uint32_t ContraBroker = 375;
    static constexpr std::uint32_t CumQty = 14;
    static constexpr std::uint32_t CxlRejReason = 102;
    static constexpr std::uint32_t CxlRejResponseTo = 434;
    static constexpr std::uint32_t DisplayInst = 9140;
    static constexpr std::uint32_t DisplayRange = 8020;
    static constexpr std::uint32_t ExecID = 17;
    static constexpr std::uint32_t ExecInst = 18;
    static constexpr std::uint32_t ExecRefID = 19;
    static constexpr std::uint32_t ExecRestatementReason = 378;
    static constexpr std::uint32_t ExecTransType = 20;
    static constexpr std::uint32_t ExecType = 150;
    static constexpr std::uint32_t ExpireTime = 126;
    static constexpr std::uint32_t ExtendedExecInst = 9416;
    static constexpr std::uint32_t LastLiquidityInd = 851;
    static constexpr std::uint32_t LastMkt = 30;
    static constexpr std::uint32_t LastPx = 31;
    static constexpr std::uint32_t LastShares = 32;
    static constexpr std::uint32_t LeavesQty = 151;
    static constexpr std::uint32_t LocateReqd = 114;
    static constexpr std::uint32_t MaxFloor = 111;
    static constexpr std::uint32_t MinQty = 110;
    static constexpr std::uint32_t MinQtyInstruction = 9500;
    static constexpr std::uint32_t NoContraBrokers = 382;
    static constexpr std::uint32_t OrdRejReason = 103;
    static constexpr std::uint32_t OrdStatus = 39;
    static constexpr std::uint32_t OrdType = 40;
    static constexpr std::uint32_t OrderCapacity = 47;
    static constexpr std::uint32_t OrderID = 37;
    static constexpr std::uint32_t OrderQty = 38;
    static constexpr std::uint32_t OrigClOrdID = 41;
    static constexpr std::uint32_t OrigTime = 42;
    static constexpr std::uint32_t PegDifference = 211;
    static constexpr std::uint32_t Price = 44;
    static constexpr std::uint32_t RoutingInst = 9303;
    static constexpr std::uint32_t SecondaryOrderID = 198;
    static constexpr std::uint32_t SenderCompID = 49;
    static constexpr std::uint32_t Side = 54;
    static constexpr std::uint32_t Symbol = 55;
    static constexpr std::uint32_t Text = 58;
    static constexpr std::uint32_t TimeInForce = 59;
    static constexpr std::uint32_t TradeLiquidityIndicator = 9730;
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

// Does a field's text hold one of these values?
inline bool one_of(std::string_view text, std::initializer_list<std::string_view> values) {
    for (const std::string_view value : values) {
        if (text == value) {
            return true;
        }
    }
    return false;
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

// Is a code one of those allowed? A field the request leaves out holds no value to refuse.
inline bool code_holds(std::string_view text, std::initializer_list<std::string_view> codes) {
    return text.empty() || one_of(text, codes);
}

// Does a text hold none of these characters? A field the request leaves out holds none.
inline bool text_excludes(std::string_view text, std::string_view characters) {
    return text.find_first_of(characters) == std::string_view::npos;
}

// Has a text from low to high characters, both included? A field the request leaves out holds none.
inline bool text_length(std::string_view text, std::size_t low, std::size_t high) {
    return text.empty() || (text.size() >= low && text.size() <= high);
}

// How a client's port is set up for self-match prevention, as the venue declares its participants: who it is at a
// level, the level and who it is at it where the venue sets the port at one (Level), its default strategy
// (Strategy), its default identifier (Identifier). None where it declares nothing, so its orders are kept from
// no other at that level.
inline std::string_view port_self_match(std::string_view username, std::string_view setting) {
    if (username == "MAKER1" && setting == "Mpid") return "MKR1";
    if (username == "MAKER1" && setting == "Organization") return "ORGM";
    if (username == "MAKER1" && setting == "Member") return "MEMM";
    if (username == "MAKER1" && setting == "Level") return "Mpid:MKR1";
    if (username == "TAKER1" && setting == "Mpid") return "TKR1";
    if (username == "TAKER1" && setting == "Organization") return "ORGT";
    if (username == "TAKER1" && setting == "Member") return "MEMT";
    if (username == "TAKER1" && setting == "Level") return "Mpid:TKR1";
    if (username == "ARCLIM" && setting == "Mpid") return "ARCL";
    if (username == "ARCLIM" && setting == "Organization") return "ORGA";
    if (username == "ARCLIM" && setting == "Member") return "MEMA";
    if (username == "ARCLIM" && setting == "Level") return "Mpid:ARCL";
    if (username == "ARCNET" && setting == "Mpid") return "ARCN";
    if (username == "ARCNET" && setting == "Organization") return "ORGA";
    if (username == "ARCNET" && setting == "Member") return "MEMA";
    if (username == "ARCNET" && setting == "Level") return "Mpid:ARCN";
    if (username == "AIQMA1" && setting == "Mpid") return "AMA1";
    if (username == "AIQMA1" && setting == "Organization") return "ORGX";
    if (username == "AIQMA1" && setting == "Member") return "MEMX";
    if (username == "AIQMA1" && setting == "Level") return "Member:MEMX";
    if (username == "AIQMA2" && setting == "Mpid") return "AMA2";
    if (username == "AIQMA2" && setting == "Organization") return "ORGX";
    if (username == "AIQMA2" && setting == "Member") return "MEMX";
    if (username == "AIQMA2" && setting == "Level") return "Member:MEMX";
    if (username == "AIQOR1" && setting == "Mpid") return "AOR1";
    if (username == "AIQOR1" && setting == "Organization") return "ORGX";
    if (username == "AIQOR1" && setting == "Member") return "MEMY";
    if (username == "AIQOR1" && setting == "Level") return "Organization:ORGX";
    if (username == "AIQOR2" && setting == "Mpid") return "AOR2";
    if (username == "AIQOR2" && setting == "Organization") return "ORGX";
    if (username == "AIQOR2" && setting == "Member") return "MEMZ";
    if (username == "AIQOR2" && setting == "Level") return "Organization:ORGX";
    if (username == "AIQMP1" && setting == "Mpid") return "AMP1";
    if (username == "AIQMP1" && setting == "Organization") return "ORGX";
    if (username == "AIQMP1" && setting == "Member") return "MEMX";
    if (username == "AIQMP1" && setting == "Level") return "Mpid:AMP1";
    if (username == "AIQMP2" && setting == "Mpid") return "AMP2";
    if (username == "AIQMP2" && setting == "Organization") return "ORGX";
    if (username == "AIQMP2" && setting == "Member") return "MEMX";
    if (username == "AIQMP2" && setting == "Level") return "Mpid:AMP2";
    if (username == "AIQDF1" && setting == "Mpid") return "ADF1";
    if (username == "AIQDF1" && setting == "Organization") return "ORGW";
    if (username == "AIQDF1" && setting == "Member") return "MEMW";
    if (username == "AIQDF1" && setting == "Level") return "Member:MEMW";
    if (username == "AIQDF1" && setting == "Identifier") return "AB";
    if (username == "AIQDF2" && setting == "Mpid") return "ADF2";
    if (username == "AIQDF2" && setting == "Organization") return "ORGW";
    if (username == "AIQDF2" && setting == "Member") return "MEMW";
    if (username == "AIQDF2" && setting == "Level") return "Member:MEMW";
    if (username == "AIQDF2" && setting == "Identifier") return "AB";
    (void)username; (void)setting;
    return {};
}
// What a request states where its value may stand for its port's default: the default its port declares where it
// leaves the field out ('\0') or states the value standing for it - that value where the port declares none.
inline char port_default(char stated, char standing, std::string_view username, std::string_view setting) {
    if (stated != '\0' && stated != standing) return stated;
    const std::string_view declared = port_self_match(username, setting);
    if (declared.empty()) return standing;
    return declared.front();
}

// The choice a client's port took of an option its gateway declares, by the venue's own names: its own where
// its participant names one, the gateway's default where not; empty for an option the gateway declares none of.
inline std::string_view port_option(std::string_view username, std::string_view option) {
    if (username == "MAKER1" && option == "ReportAiqFields") return "On";
    if (username == "TAKER1" && option == "ReportAiqFields") return "On";
    if (username == "AIQDF1" && option == "ReportAiqFields") return "On";
    if (username == "AIQDF2" && option == "ReportAiqFields") return "On";
    if (option == "ReportAiqFields") return "Off";
    (void)username; (void)option;
    return {};
}

// An order the gateway admitted: its id, the client's reference to it, the shares still open,
// the comp id's session that entered it, which its reports go to, and the Account that owns it -
// its port's, whichever comp id entered it.
// It also keeps what the client entered it with that its reports name: ExecInst, ExtendedExecInst, MinQty, MaxFloor, OrdType, OrderCapacity, Side, Symbol, Account, ExpireTime, AntiInternalizationQualifiersAIQID, OrderQty, TimeInForce, DisplayRange, DisplayInst, RoutingInst.
struct Order {
    std::uint64_t id = 0;
    std::string reference;
    std::uint64_t remaining = 0;
    std::size_t client = 0;
    std::size_t account = 0;   // the Account that owns it: its port's
    std::string entered_exec_inst;
    std::string entered_extended_exec_inst;
    std::string entered_min_qty;
    std::string entered_max_floor;
    std::string entered_ord_type;
    std::string entered_order_capacity;
    std::string entered_side;
    std::string entered_symbol;
    std::string entered_account;
    std::string entered_expire_time;
    std::string entered_anti_internalization_qualifiers_aiqid;
    std::string entered_order_qty;
    std::string entered_time_in_force;
    std::string entered_display_range;
    std::string entered_display_inst;
    std::string entered_routing_inst;
    std::uint64_t quantity = 0;   // what it was admitted with, which its reports count executions against
    std::string requested;   // the ClOrdID the latest request naming it was sent under: its own until another names it
    std::uint64_t replaced_id = 0;   // the order it replaces, until the engine has replaced it
    std::string replaced_reference;   // and that order's reference, which its report names
    std::string asked;   // the replace's own text, until the engine has answered it: what a refusal of it answers
    std::string request;   // the request that admitted it, until the engine has taken or refused it: what that answer is written from
    char time_in_force = 0;   // how long the engine was told it lives, its own code
    char display = 0;   // whether the engine was told to show it, its own code
    std::uint64_t executed_value = 0;   // each execution's price times its shares, summed: what its average price is read from
    std::string port;   // the comp id its client logged on as, whose port's self-match settings it reads
    char status = 0;   // FIX's OrdStatus once it has left the book - 2 filled, 4 canceled, 8 rejected - and 0 while it is open
    std::string owner{};   // the username of the client that entered it, whose risk controls count it
    char side = 0;   // the side the engine was told, which its client's net limits count it on
    char pending = 0;   // the mark of the breach of its client's risk controls that canceled it, which tells the answer to that cancel apart; 0 until one does
    struct Fill { std::uint64_t report = 0; std::int64_t time = 0; };   // a fill told of it: the report it was told in, and when the match was made
    std::map<std::uint64_t, Fill> fills{};   // its fills, by the engine's number for the match: what a match broken names
    Fill busted{};   // the fill a match broken is answered about
    std::uint64_t first_id = 0;   // the id its reports name it by, where the engine has renamed it since; 0 where it is its id
};

// The quantity a replace leaves open. FIX's OrderQty is the order's total, executions included,
// which its replacement carries on; a replace may raise it, so what it leaves open is that less
// what the order chain has executed.
inline std::uint64_t liable(std::uint64_t size, const Order& order) {
    const std::uint64_t executed = order.quantity - order.remaining;
    return size > executed ? size - executed : 0;
}

// NewOrderSingle -> new_order_message  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_new_order)
inline ipc_ns::new_order_message to_fix_new_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'S'; case '6': return 'S'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>(protocol::field_char(m, Tag::Side)));
    out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 4)));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0)));
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>(protocol::field_char(m, Tag::OrdType)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](char value) { switch (value) { case '\0': return '0'; default: return value; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case 'P': return 'N'; default: return 'Y'; } }(protocol::field_char(m, Tag::OrdType))));
    if (!protocol::field(m, Tag::MaxFloor).empty()) out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case '0': return 'N'; default: return 'Y'; } }([](std::string_view text) { return text.size() == 1 ? text.front() : text.empty() ? '\0' : '\x01'; }(protocol::field(m, Tag::MaxFloor)))));
    out.max_floor.set(static_cast<value_of<decltype(out.max_floor)>>(protocol::field_scaled(m, Tag::MaxFloor, 0)));
    out.random_reserve.set(static_cast<value_of<decltype(out.random_reserve)>>(protocol::field_scaled(m, Tag::DisplayRange, 0)));
    out.peg.set(static_cast<value_of<decltype(out.peg)>>([](char value) { switch (value) { case 'M': return 'M'; case 'R': return 'R'; case 'd': return 'd'; case 'z': return 'z'; case 'Q': return 'Q'; case 'o': return 'o'; case 'P': return 'P'; case '\0': return 'N'; default: return 'N'; } }([](std::string_view text) { return text.size() == 1 ? text.front() : text.empty() ? '\0' : '\x01'; }(protocol::field(m, Tag::ExecInst)))));
    out.peg_difference.set(static_cast<value_of<decltype(out.peg_difference)>>(protocol::field_scaled(m, Tag::PegDifference, 4)));
    out.min_qty.set(static_cast<value_of<decltype(out.min_qty)>>(protocol::field_scaled(m, Tag::MinQty, 0)));
    out.post_only.set(static_cast<value_of<decltype(out.post_only)>>([](char value) { switch (value) { case 'P': return 'P'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'N': return 'Y'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::RoutingInst))));
    out.peg_fixing.set(static_cast<value_of<decltype(out.peg_fixing)>>([](char value) { switch (value) { case 'F': return 'F'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::ExtendedExecInst))));
    out.minimum_method.set(static_cast<value_of<decltype(out.minimum_method)>>([](char value) { switch (value) { case 'C': return 'C'; case 'M': return 'M'; case 'A': return 'A'; case '\0': return 'C'; default: return 'C'; } }(protocol::field_char(m, Tag::MinQtyInstruction))));
    out.self_match_modifier.set(static_cast<value_of<decltype(out.self_match_modifier)>>([](char value) { switch (value) { case 'D': return 'D'; case '\0': return 'O'; default: return value; } }([](std::string_view text) { return text.size() >= 3 ? text[2] : '\0'; }(protocol::field(m, Tag::AntiInternalizationQualifiersAIQID)))));
    out.instruction.set(static_cast<value_of<decltype(out.instruction)>>([](char value) { switch (value) { case 'i': return 'i'; case 'u': return 'u'; case 'r': return 'u'; case 's': return 'u'; case 't': return 'u'; case 'f': return 'f'; case 'y': return 'y'; case 'j': return 'j'; case 'M': return 'i'; case 'R': return 'i'; case 'd': return 'i'; case 'z': return 'i'; case 'Q': return 'i'; case 'o': return 'i'; case 'P': return 'i'; case '\0': return 'i'; default: return '?'; } }([](std::string_view text) { return text.size() == 1 ? text.front() : text.empty() ? '\0' : '\x01'; }(protocol::field(m, Tag::ExecInst)))));
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case '2': return 'O'; case '7': return 'C'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.expire_time.set(static_cast<value_of<decltype(out.expire_time)>>(utc_nanos(protocol::field(m, Tag::ExpireTime))));
    out.self_match_group.set(static_cast<value_of<decltype(out.self_match_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Level"); if (text.empty()) return 0; mix(text); } { const auto held = protocol::field(m, Tag::AntiInternalizationQualifiersAIQID); std::string_view text{held}; if (text.size() >= 1) text = text.substr(0, 2); else text = {}; if (held.empty()) text = port_self_match(order.port, "Identifier"); if (text.empty() || text == "--") return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelRequest -> cancel_order_message  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_cancel_order)
inline ipc_ns::cancel_order_message to_fix_cancel_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// OrderCancelReplaceRequest -> replace_order_message  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_order)
inline ipc_ns::replace_order_message to_fix_replace_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.display.set(static_cast<value_of<decltype(out.display)>>(order.display));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'S'; case '6': return 'S'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>(protocol::field_char(m, Tag::Side)));
    out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 4)));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(liable(static_cast<std::uint64_t>(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0))), order)));
    out.order_type.set(static_cast<value_of<decltype(out.order_type)>>(protocol::field_char(m, Tag::OrdType)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](char value) { switch (value) { case '\0': return '0'; default: return value; } }(protocol::field_char(m, Tag::TimeInForce))));
    { std::uint64_t kept = 0; std::from_chars(order.entered_max_floor.data(), order.entered_max_floor.data() + order.entered_max_floor.size(), kept); out.max_floor.set(static_cast<value_of<decltype(out.max_floor)>>(kept)); }
    { std::uint64_t kept = 0; std::from_chars(order.entered_display_range.data(), order.entered_display_range.data() + order.entered_display_range.size(), kept); out.random_reserve.set(static_cast<value_of<decltype(out.random_reserve)>>(kept)); }
    out.peg.set(static_cast<value_of<decltype(out.peg)>>([](char value) { switch (value) { case 'M': return 'M'; case 'R': return 'R'; case 'd': return 'd'; case 'z': return 'z'; case 'Q': return 'Q'; case 'o': return 'o'; case 'P': return 'P'; case '\0': return 'N'; default: return 'N'; } }([](std::string_view text) { return text.size() == 1 ? text.front() : text.empty() ? '\0' : '\x01'; }(protocol::field(m, Tag::ExecInst)))));
    out.peg_difference.set(static_cast<value_of<decltype(out.peg_difference)>>(protocol::field_scaled(m, Tag::PegDifference, 4)));
    out.min_qty.set(static_cast<value_of<decltype(out.min_qty)>>(protocol::field_scaled(m, Tag::MinQty, 0)));
    out.post_only.set(static_cast<value_of<decltype(out.post_only)>>([](char value) { switch (value) { case 'P': return 'P'; case '\0': return 'N'; default: return 'N'; } }((order.entered_display_inst.empty() ? '\0' : order.entered_display_inst.front()))));
    out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'N': return 'Y'; case '\0': return 'N'; default: return 'N'; } }((order.entered_routing_inst.empty() ? '\0' : order.entered_routing_inst.front()))));
    out.peg_fixing.set(static_cast<value_of<decltype(out.peg_fixing)>>([](char value) { switch (value) { case 'F': return 'F'; case '\0': return 'N'; default: return 'N'; } }((order.entered_extended_exec_inst.empty() ? '\0' : order.entered_extended_exec_inst.front()))));
    out.self_match_modifier.set(static_cast<value_of<decltype(out.self_match_modifier)>>([](char value) { switch (value) { case 'D': return 'S'; case '\0': return 'O'; default: return value; } }([](std::string_view text) { return text.size() >= 3 ? text[2] : '\0'; }(std::string_view{order.entered_anti_internalization_qualifiers_aiqid}))));
    out.instruction.set(static_cast<value_of<decltype(out.instruction)>>([](char value) { switch (value) { case 'i': return 'i'; case 'u': return 'u'; case 'r': return 'u'; case 's': return 'u'; case 't': return 'u'; case 'f': return 'f'; case 'y': return 'y'; case 'j': return 'j'; case 'M': return 'i'; case 'R': return 'i'; case 'd': return 'i'; case 'z': return 'i'; case 'Q': return 'i'; case 'o': return 'i'; case 'P': return 'i'; case '\0': return 'i'; default: return '?'; } }([](std::string_view text) { return text.size() == 1 ? text.front() : text.empty() ? '\0' : '\x01'; }(protocol::field(m, Tag::ExecInst)))));
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case '2': return 'O'; case '7': return 'C'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.self_match_group.set(static_cast<value_of<decltype(out.self_match_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Level"); if (text.empty()) return 0; mix(text); } { const auto held = std::string_view{order.entered_anti_internalization_qualifiers_aiqid}; std::string_view text{held}; if (text.size() >= 1) text = text.substr(0, 2); else text = {}; if (held.empty()) text = port_self_match(order.port, "Identifier"); if (text.empty() || text == "--") return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_order_new)
inline void to_fix_order_new(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!protocol::field(m, Tag::Price).empty()) { out.put(Tag::Price, protocol::field(m, Tag::Price)); }
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"0"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_clordid)
inline void to_fix_invalid_clordid(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_clordid_text)
inline void to_fix_invalid_clordid_text(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_account)
inline void to_fix_invalid_account(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_quantity)
inline void to_fix_invalid_quantity(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"InvalidOrderQty"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_busy)
inline void to_fix_rejected_busy(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"Gateway busy"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_side)
inline void to_fix_invalid_side(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_peg_difference)
inline void to_fix_invalid_peg_difference(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_max_floor)
inline void to_fix_invalid_max_floor(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_min_qty)
inline void to_fix_invalid_min_qty(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidTagCombinationForMinQty"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_display_inst)
inline void to_fix_invalid_display_inst(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidTagCombinationForPostOnlyOrder"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_routing_inst)
inline void to_fix_invalid_routing_inst(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidTradeNowInstruction"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_extended_exec_inst)
inline void to_fix_invalid_extended_exec_inst(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidTagCombinationForMidpointPeg"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_symbol)
inline void to_fix_invalid_symbol(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"1"});
    out.put(Tag::Text, std::string_view{"UnknownSymbol"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_price)
inline void to_fix_invalid_price(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidPrice"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_market_price)
inline void to_fix_invalid_market_price(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidTagCombinationForMarketOrder"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_locate_short)
inline void to_fix_invalid_locate_short(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"MissingLocate"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_invalid_locate_exempt)
inline void to_fix_invalid_locate_exempt(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"MissingLocate"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_p)
inline void to_fix_rejected_p(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"ExchangeClosed"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_h)
inline void to_fix_rejected_h(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"SymbolHalted"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_t)
inline void to_fix_rejected_t(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"OrderInvalidInCurrentMarketSession"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_l)
inline void to_fix_rejected_l(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"OrderInvalidInCurrentMarketSession"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_c)
inline void to_fix_rejected_c(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidAuctionOrder"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_q)
inline void to_fix_rejected_q(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidOrderQty"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_rejected_i)
inline void to_fix_rejected_i(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"InvalidPrice"});
}

// trade_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_filled_resting)
inline void to_fix_filled_resting(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXG"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::TradeLiquidityIndicator, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "ML"; case ('N' << 8 | 'N'): return "MI"; case ('O' << 8 | 'Y'): return "O"; case ('O' << 8 | 'N'): return "O"; case ('I' << 8 | 'Y'): return "H"; case ('I' << 8 | 'N'): return "H"; case ('C' << 8 | 'Y'): return "C"; case ('C' << 8 | 'N'): return "C"; default: return "ML"; } }(static_cast<unsigned char>(m.auction.get().value()), static_cast<unsigned char>(m.resting_display.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put(Tag::ContraBroker, std::string_view{"IEXG"});
    out.put(Tag::NoContraBrokers, std::string_view{"1"});
    out.put(Tag::LastLiquidityInd, [](char value) { switch (value) { case 'N': return '1'; default: return '4'; } }(static_cast<char>(m.auction.get().value())));
}

// trade_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_partially_filled_resting)
inline void to_fix_partially_filled_resting(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXG"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::TradeLiquidityIndicator, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "ML"; case ('N' << 8 | 'N'): return "MI"; case ('O' << 8 | 'Y'): return "O"; case ('O' << 8 | 'N'): return "O"; case ('I' << 8 | 'Y'): return "H"; case ('I' << 8 | 'N'): return "H"; case ('C' << 8 | 'Y'): return "C"; case ('C' << 8 | 'N'): return "C"; default: return "ML"; } }(static_cast<unsigned char>(m.auction.get().value()), static_cast<unsigned char>(m.resting_display.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put(Tag::ContraBroker, std::string_view{"IEXG"});
    out.put(Tag::NoContraBrokers, std::string_view{"1"});
    out.put(Tag::LastLiquidityInd, [](char value) { switch (value) { case 'N': return '1'; default: return '4'; } }(static_cast<char>(m.auction.get().value())));
}

// trade_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_filled_aggressor)
inline void to_fix_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXG"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::TradeLiquidityIndicator, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "TL"; case ('N' << 8 | 'N'): return "TI"; case ('O' << 8 | 'Y'): return "O"; case ('O' << 8 | 'N'): return "O"; case ('I' << 8 | 'Y'): return "H"; case ('I' << 8 | 'N'): return "H"; case ('C' << 8 | 'Y'): return "C"; case ('C' << 8 | 'N'): return "C"; default: return "TL"; } }(static_cast<unsigned char>(m.auction.get().value()), static_cast<unsigned char>(m.resting_display.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put(Tag::ContraBroker, std::string_view{"IEXG"});
    out.put(Tag::NoContraBrokers, std::string_view{"1"});
    out.put(Tag::LastLiquidityInd, [](char value) { switch (value) { case 'N': return '2'; default: return '4'; } }(static_cast<char>(m.auction.get().value())));
}

// trade_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_partially_filled_aggressor)
inline void to_fix_partially_filled_aggressor(protocol::Writer& out, const ipc_ns::trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::LastMkt, std::string_view{"IEXG"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::TradeLiquidityIndicator, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('N' << 8 | 'Y'): return "TL"; case ('N' << 8 | 'N'): return "TI"; case ('O' << 8 | 'Y'): return "O"; case ('O' << 8 | 'N'): return "O"; case ('I' << 8 | 'Y'): return "H"; case ('I' << 8 | 'N'): return "H"; case ('C' << 8 | 'Y'): return "C"; case ('C' << 8 | 'N'): return "C"; default: return "TL"; } }(static_cast<unsigned char>(m.auction.get().value()), static_cast<unsigned char>(m.resting_display.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put(Tag::ContraBroker, std::string_view{"IEXG"});
    out.put(Tag::NoContraBrokers, std::string_view{"1"});
    out.put(Tag::LastLiquidityInd, [](char value) { switch (value) { case 'N': return '2'; default: return '4'; } }(static_cast<char>(m.auction.get().value())));
}

// trade_broken_message -> IEXTradeBust  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_trade_bust_resting)
inline void to_fix_trade_bust_resting(protocol::Writer& out, const ipc_ns::trade_broken_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put_time(Tag::OrigTime, order.busted.time);
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ContraBroker, std::string_view{"IEXG"});
    out.put(Tag::NoContraBrokers, std::string_view{"1"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
}

// trade_broken_message -> IEXTradeBust  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_trade_bust_aggressor)
inline void to_fix_trade_bust_aggressor(protocol::Writer& out, const ipc_ns::trade_broken_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put_time(Tag::OrigTime, order.busted.time);
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    out.put(Tag::ContraBroker, std::string_view{"IEXG"});
    out.put(Tag::NoContraBrokers, std::string_view{"1"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
}

// order_canceled_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_aiq_canceled_reported)
inline void to_fix_aiq_canceled_reported(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::SecondaryOrderID, static_cast<std::int64_t>(m.prevented_against.get().value()));
    if (!order.entered_anti_internalization_qualifiers_aiqid.empty()) { out.put(Tag::AntiInternalizationQualifiersAIQID, std::string_view{order.entered_anti_internalization_qualifiers_aiqid}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::TradeLiquidityIndicator, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('A' << 8 | 'Y'): return "ML"; case ('A' << 8 | 'N'): return "MI"; case ('R' << 8 | 'Y'): return "TL"; case ('R' << 8 | 'N'): return "TI"; default: return "ML"; } }(static_cast<unsigned char>(m.prevented_liquidity.get().value()), static_cast<unsigned char>(m.prevented_display.get().value())));
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.prevented_quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.prevented_price.get().value()), 4);
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, std::string_view{"SelfTradePrevention"});
}

// order_canceled_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_aiq_canceled)
inline void to_fix_aiq_canceled(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::SecondaryOrderID, static_cast<std::int64_t>(m.prevented_against.get().value()));
    if (!order.entered_anti_internalization_qualifiers_aiqid.empty()) { out.put(Tag::AntiInternalizationQualifiersAIQID, std::string_view{order.entered_anti_internalization_qualifiers_aiqid}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, std::string_view{"SelfTradePrevention"});
}

// order_reduced_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_aiq_restated_reported)
inline void to_fix_aiq_restated_reported(protocol::Writer& out, const ipc_ns::order_reduced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"D"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::SecondaryOrderID, static_cast<std::int64_t>(m.prevented_against.get().value()));
    if (!order.entered_anti_internalization_qualifiers_aiqid.empty()) { out.put(Tag::AntiInternalizationQualifiersAIQID, std::string_view{order.entered_anti_internalization_qualifiers_aiqid}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::TradeLiquidityIndicator, [](unsigned first, unsigned second) -> std::string_view { switch (first << 8 | second) { case ('A' << 8 | 'Y'): return "ML"; case ('A' << 8 | 'N'): return "MI"; case ('R' << 8 | 'Y'): return "TL"; case ('R' << 8 | 'N'): return "TI"; default: return "ML"; } }(static_cast<unsigned char>(m.prevented_liquidity.get().value()), static_cast<unsigned char>(m.prevented_display.get().value())));
    out.put(Tag::ExecRestatementReason, std::string_view{"4"});
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.prevented_quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.prevented_price.get().value()), 4);
}

// order_reduced_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_aiq_restated)
inline void to_fix_aiq_restated(protocol::Writer& out, const ipc_ns::order_reduced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"D"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::SecondaryOrderID, static_cast<std::int64_t>(m.prevented_against.get().value()));
    if (!order.entered_anti_internalization_qualifiers_aiqid.empty()) { out.put(Tag::AntiInternalizationQualifiersAIQID, std::string_view{order.entered_anti_internalization_qualifiers_aiqid}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
}

// order_canceled_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_canceled)
inline void to_fix_canceled(protocol::Writer& out, const ipc_ns::order_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
}

// order_eliminated_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_eliminated)
inline void to_fix_eliminated(protocol::Writer& out, const ipc_ns::order_eliminated_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
}

// order_eliminated_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_unmatched_ioc)
inline void to_fix_unmatched_ioc(protocol::Writer& out, const ipc_ns::order_eliminated_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, std::string_view{"UnmatchedIOC"});
}

// order_replaced_message -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replaced)
inline void to_fix_replaced(protocol::Writer& out, const ipc_ns::order_replaced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"5"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_scaled(Tag::Price, static_cast<std::int64_t>(m.price.get().value()), 4);
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, static_cast<std::int64_t>(m.timestamp.get().value()));
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"5"});
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// OrderCancelRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_cancel_unknown)
inline void to_fix_cancel_unknown(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, std::string_view{"NONE"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::CxlRejReason, std::string_view{"1"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    out.put(Tag::Text, std::string_view{"Unknown order"});
}

// OrderCancelRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_cancel_too_late)
inline void to_fix_cancel_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::CxlRejReason, std::string_view{"0"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    out.put(Tag::Text, std::string_view{"Too late to cancel"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_unknown)
inline void to_fix_replace_unknown(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, std::string_view{"NONE"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::CxlRejReason, std::string_view{"1"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"Unknown order"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_too_late)
inline void to_fix_replace_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::CxlRejReason, std::string_view{"0"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"Too late to cancel"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_unmatched)
inline void to_fix_replace_unmatched(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"Must match original order"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_busy)
inline void to_fix_replace_busy(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"Gateway busy"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_pending)
inline void to_fix_replace_pending(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"3"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"Already Pending Cancel or Pending Replace"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_below_executed)
inline void to_fix_replace_below_executed(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"InvalidOrderQty"});
}

// OrderCancelRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_cancel_unmatched)
inline void to_fix_cancel_unmatched(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"Must match original order"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_price_removed)
inline void to_fix_replace_price_removed(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"InvalidPrice"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_market_refused)
inline void to_fix_replace_market_refused(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"Market orders may not be amended"});
}

// OrderCancelRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_cancel_invalid_clordid)
inline void to_fix_cancel_invalid_clordid(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_invalid_clordid)
inline void to_fix_replace_invalid_clordid(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_invalid_account)
inline void to_fix_replace_invalid_account(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_invalid_quantity)
inline void to_fix_replace_invalid_quantity(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"InvalidOrderQty"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_replace_invalid_peg_difference)
inline void to_fix_replace_invalid_peg_difference(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"BrokerOption"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_risk_share_size)
inline void to_fix_risk_share_size(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"ExceededMaxSharesPerOrder"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_risk_notional)
inline void to_fix_risk_notional(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"3"});
    out.put(Tag::Text, std::string_view{"ExceededMaxNotionalPerOrder"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_risk_share_size_replace)
inline void to_fix_risk_share_size_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"ExceededMaxSharesPerOrder"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_risk_notional_replace)
inline void to_fix_risk_notional_replace(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"2"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"ExceededMaxNotionalPerOrder"});
}

// NewOrderSingle -> ExecutionReport  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_arc_stopped)
inline void to_fix_arc_stopped(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put_scaled(Tag::AvgPrice, order.quantity == order.remaining ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.quantity - order.remaining)), 4 + 4);
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.quantity - order.remaining));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    if (!order.entered_exec_inst.empty()) { out.put(Tag::ExecInst, std::string_view{order.entered_exec_inst}); }
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    if (!order.entered_order_capacity.empty()) { out.put(Tag::OrderCapacity, std::string_view{order.entered_order_capacity}); }
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::TimeInForce, order.time_in_force);
    out.put_time(Tag::TransactTime, now_ns);
    if (!order.entered_expire_time.empty()) { out.put(Tag::ExpireTime, std::string_view{order.entered_expire_time}); }
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::LeavesQty, std::string_view{"0"});
    if (!order.entered_min_qty.empty()) { out.put(Tag::MinQty, std::string_view{order.entered_min_qty}); }
    if (!order.entered_max_floor.empty()) { out.put(Tag::MaxFloor, std::string_view{order.entered_max_floor}); }
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    if (!order.entered_extended_exec_inst.empty()) { out.put(Tag::ExtendedExecInst, std::string_view{order.entered_extended_exec_inst}); }
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::OrdRejReason, std::string_view{"0"});
    out.put(Tag::Text, std::string_view{"Aggregate risk limit exceeded"});
}

// cancel_refused_message -> OrderCancelReject  (Iex.IexEquities.Equities.Fix.Transforms.xml: fix_cancel_refused)
inline void to_fix_cancel_refused(protocol::Writer& out, const ipc_ns::cancel_refused_message& m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.first_id != 0 ? order.first_id : order.id)));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.remaining == 0 ? '2' : order.remaining < order.quantity ? '1' : '0');
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::CxlRejReason, std::string_view{"0"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    if (!order.entered_account.empty()) { out.put(Tag::Account, std::string_view{order.entered_account}); }
    out.put(Tag::Text, std::string_view{"Too late to cancel"});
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
        config_.comp_id = "IEXG";
        next_report_ = first;
    }

    // A login the gateway accepts, by the SenderCompID a client logs on with; the model's Logon carries no password, so none is checked.
    // With none registered, any login is accepted.
    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }
    // Its backlog rule: past `limit` messages held unread - `held` measures them - it answers new orders and replaces
    // itself, as busy, and takes them again once it holds fewer than half the limit. A limit of 0 turns the rule off.
    void backlog(const std::size_t limit, std::function<std::size_t()> held) { backlog_limit_ = limit; backlog_held_ = std::move(held); }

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
            if (client.risk != nullptr && !client.logged_out) disconnected(*client.risk);   // its session ended without its logout: what a breach of that cancels
        }
        connections_.erase(found);
    }

    // Bytes from a connection, in whatever pieces they came. Until its first whole message it carries
    // no session: that message names the comp id it is from, whose session it takes up - kept from
    // its last connection, or new. A comp id already carried on another connection is not taken up twice.
    void on_bytes(std::size_t connection, const char* data, std::size_t length) {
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
            if (answered.remaining == 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_filled_resting(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()) }; }
            if (answered.remaining != 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_partially_filled_resting(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()) }; }
        }
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) {
            found->second.executed_value += static_cast<std::uint64_t>(m.price.get().value()) * m.quantity.get().value();
            Order answered = found->second;
            answered.remaining -= std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining);
            if (answered.remaining == 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_filled_aggressor(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()) }; }
            if (answered.remaining != 0) { const std::uint64_t report = reported(); respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_partially_filled_aggressor(out, m, answered, now, report); }, now); found->second.fills[m.execution_id.get().value()] = Order::Fill{ report, static_cast<std::int64_t>(m.timestamp.get().value()) }; }
        }
        { Risk* exposed_by = exposed(m.resting_order_id.get().value(), m.quantity.get().value(), static_cast<long double>(m.price.get().value())); fill(m.resting_order_id.get().value(), m.quantity.get().value()); if (exposed_by != nullptr) broken(*exposed_by, 0, 0); }
        { Risk* exposed_by = exposed(m.aggressor_order_id.get().value(), m.quantity.get().value(), static_cast<long double>(m.price.get().value())); fill(m.aggressor_order_id.get().value(), m.quantity.get().value()); if (exposed_by != nullptr) broken(*exposed_by, 0, 0); }
    }

    // The engine's trade_broken_message: a match broken, answered to the client owning each order it names about the fill it breaks.
    void on_event(const ipc_ns::trade_broken_message& m) {
        const auto now = clock_();
        if (const Order* found = traded(m.resting_order_id.get().value()); found != nullptr) {
            if (const auto fill = found->fills.find(m.execution_id.get().value()); fill != found->fills.end()) {
                Order answered = *found;
                answered.busted = fill->second;
                respond(answered.client, "UCC", [&](protocol::Writer& out) { to_fix_trade_bust_resting(out, m, answered, now, reported()); }, now);
            }
        }
        if (const Order* found = traded(m.aggressor_order_id.get().value()); found != nullptr) {
            if (const auto fill = found->fills.find(m.execution_id.get().value()); fill != found->fills.end()) {
                Order answered = *found;
                answered.busted = fill->second;
                respond(answered.client, "UCC", [&](protocol::Writer& out) { to_fix_trade_bust_aggressor(out, m, answered, now, reported()); }, now);
            }
        }
    }

    // The engine's order_canceled_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_canceled_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            if (port_option(answered.port, "ReportAiqFields") == "On" && static_cast<char>(m.prevented.get().value()) != 'N') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_aiq_canceled_reported(out, m, answered, now, reported()); }, now);
            if (static_cast<char>(m.prevented.get().value()) == 'Y' && port_option(answered.port, "ReportAiqFields") != "On") respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_aiq_canceled(out, m, answered, now, reported()); }, now);
            if (static_cast<char>(m.prevented.get().value()) == 'N') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_canceled(out, m, answered, now, reported()); }, now);
        }
        close(m.order_id.get().value());
    }

    // The engine's order_reduced_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_reduced_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            { const std::uint64_t taken = std::min<std::uint64_t>(m.quantity.get().value(), answered.remaining); answered.remaining -= taken; answered.quantity -= taken; }
            if (port_option(answered.port, "ReportAiqFields") == "On") respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_aiq_restated_reported(out, m, answered, now, reported()); }, now);
            if (port_option(answered.port, "ReportAiqFields") != "On") respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_aiq_restated(out, m, answered, now, reported()); }, now);
        }
        lower(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            if (static_cast<char>(m.time_in_force.get().value()) != '3') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_eliminated(out, m, answered, now, reported()); }, now);
            if (static_cast<char>(m.time_in_force.get().value()) == '3') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_unmatched_ioc(out, m, answered, now, reported()); }, now);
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

    // The engine's cancel_refused_message: answered to the session that entered each order it names, as the event leaves it.
    void on_event(const ipc_ns::cancel_refused_message& m) {
        const auto now = clock_();

        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) {
            Order answered = found->second;
            if (answered.pending != static_cast<char>('Z')) respond(answered.client, "9", [&](protocol::Writer& out) { to_fix_cancel_refused(out, m, answered, now); }, now);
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
        if (static_cast<char>(m.refusal_reason.get().value()) == 'P') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_p(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'H') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_h(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'T') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_t(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'L') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_l(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'C') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_c(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'Q') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_q(out, answered.request, answered, now, reported()); }, now);
        if (static_cast<char>(m.refusal_reason.get().value()) == 'I') respond(answered.client, "8", [&](protocol::Writer& out) { to_fix_rejected_i(out, answered.request, answered, now, reported()); }, now);
        close(m.order_id.get().value(), '8');   // refused: it never stood in the book
    }

    // The engine's order_rested_message: an order it renames, kept by its new id; its client is told nothing.
    void on_event(const ipc_ns::order_rested_message& m) {
        if (m.refreshed_from.get().value() != 0) { if (auto found = orders_.find(m.refreshed_from.get().value()); found != orders_.end()) { auto held = orders_.extract(found); if (held.mapped().first_id == 0) held.mapped().first_id = held.key(); held.key() = m.order_id.get().value(); held.mapped().id = held.key(); references_[{ held.mapped().client, held.mapped().reference }] = held.key(); orders_.insert(std::move(held)); } }
    }

    // An instrument the venue's store said, as the engine said it on: kept, with each fact the risk controls read of
    // its listing. Once every instrument the venue lists is heard, what its clients sent meanwhile is taken, in order.
    void on_event(const ipc_ns::instrument_message& m) {
        listing_ = static_cast<std::size_t>(m.listed.get().value());   // how many the store lists
        listed_[std::string(m.symbol.get_trimmed().value())];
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
        bool max_order_share_size = false;   // MaxOrderShareSize
        long double max_order_share_size_shares = 0;   // its Shares
        bool max_order_notional_value = false;   // MaxOrderNotionalValue
        long double max_order_notional_value_dollars = 0;   // its Dollars
        bool aggregate_risk_control_gross_notional_exposure = false;   // AggregateRiskControl.GrossNotionalExposure
        long double aggregate_risk_control_gross_notional_exposure_dollars = 0;   // its Dollars
        bool aggregate_risk_control_net_notional_exposure = false;   // AggregateRiskControl.NetNotionalExposure
        long double aggregate_risk_control_net_notional_exposure_dollars = 0;   // its Dollars
        bool cancel_on_disconnect = false;   // CancelOnDisconnect
        std::vector<std::string_view> cancel_on_disconnect_orders{};   // its Orders list
    };

    static Controls controlled(std::string_view username) {
        Controls controls{};
        controls.max_order_share_size = true;   // by default
        controls.max_order_share_size_shares = 1000000;
        controls.max_order_notional_value = true;   // by default
        controls.max_order_notional_value_dollars = 30000000;
        if (username == "MAKER1") {
            controls.cancel_on_disconnect = true;
            controls.cancel_on_disconnect_orders = { "All" };
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "TAKER1") {
            controls.cancel_on_disconnect = true;
            controls.cancel_on_disconnect_orders = { "AllExcludingOnOpenOnClose" };
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "ARCLIM") {
            controls.aggregate_risk_control_gross_notional_exposure = true;
            controls.aggregate_risk_control_gross_notional_exposure_dollars = 150;
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "ARCNET") {
            controls.aggregate_risk_control_net_notional_exposure = true;
            controls.aggregate_risk_control_net_notional_exposure_dollars = 150;
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQMA1") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQMA2") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQOR1") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQOR2") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQMP1") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQMP2") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQDF1") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        if (username == "AIQDF2") {
            controls.max_order_share_size = true;
            controls.max_order_share_size_shares = 1000000;
            controls.max_order_notional_value = true;
            controls.max_order_notional_value_dollars = 30000000;
        }
        return controls;
    }

    // What the gateway holds of a client for its risk controls, by the username it logs in as: kept the day,
    // across every connection it logs in on, as the port's Account is. Its orders are those it entered.
    struct Risk {
        std::string username{};   // the client's
        Controls controls{};   // its risk controls, as the venue declares them
        long double executed = 0;   // what its orders have executed: shares times the price, in the Ipc's price units, each side counted positive
        long double executed_buy = 0;   // what its buys have executed, so
        long double executed_sell = 0;   // and its sells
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

        Client(Gateway& owner, std::size_t at)
            : gateway(owner), index(at), send([this](const char* data, std::size_t length) { gateway.write(connection, data, length); }),
              session(owner.config_, send, *this) {}

        bool login(std::string_view, std::string_view text, std::string& refusal) {
            const bool accepted = gateway.login(text, refusal);
            if (accepted) controls = controlled(protocol::field(text, Tag::SenderCompID));   // the risk controls the venue declares of it
            if (accepted) { risk = &gateway.risks_[std::string(protocol::field(text, Tag::SenderCompID))]; risk->username = std::string(protocol::field(text, Tag::SenderCompID)); risk->controls = controls; }   // what the gateway holds of the client, kept the day across its sessions
            logged_out = !accepted;
            return accepted;
        }
        void message(std::string_view type, std::string_view text) { gateway.message(index, type, text); }
        void logout() { logged_out = true; }   // the session ended by its logout, no disruption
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
        if (clients_.at(client)->risk == nullptr) return;   // not logged in: nothing it sends is taken
        Risk& risk = *clients_.at(client)->risk;   // what the gateway holds of the client, for its risk controls

        if (type == "D") {   // NewOrderSingle: fix_new_order
            const auto rejected = [&](auto&& report, std::string_view kind) {
                Order order{};
                order.id = numbered();
                order.reference = std::string(protocol::field(m, Tag::ClOrdID));
                order.client = client;
                order.account = account_;
                order.requested = order.reference;
                order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
                order.entered_extended_exec_inst = std::string(protocol::field(m, Tag::ExtendedExecInst));
                order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
                order.entered_max_floor = std::string(protocol::field(m, Tag::MaxFloor));
                order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
                order.entered_order_capacity = std::string(protocol::field(m, Tag::OrderCapacity));
                order.entered_side = std::string(protocol::field(m, Tag::Side));
                order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
                order.entered_account = std::string(protocol::field(m, Tag::Account));
                order.entered_expire_time = std::string(protocol::field(m, Tag::ExpireTime));
                order.entered_anti_internalization_qualifiers_aiqid = std::string(protocol::field(m, Tag::AntiInternalizationQualifiersAIQID));
                order.entered_order_qty = std::string(protocol::field(m, Tag::OrderQty));
                order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
                order.entered_display_range = std::string(protocol::field(m, Tag::DisplayRange));
                order.entered_display_inst = std::string(protocol::field(m, Tag::DisplayInst));
                order.entered_routing_inst = std::string(protocol::field(m, Tag::RoutingInst));
                const auto ipc = to_fix_new_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.time_in_force = static_cast<char>(ipc.time_in_force.get().value());
                order.display = static_cast<char>(ipc.display.get().value());
                order.quantity = order.remaining;
                respond(client, kind, [&](protocol::Writer& out) { report(out, order); }, now);
            };
            if (busy()) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_rejected_busy(out, m, order, now, reported()); }, "8"); return; }   // past its backlog limit: busy
            if (risk.stopped) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_arc_stopped(out, m, order, now, reported()); }, "8"); return; }   // a breach stopped its client for the day
            if (!(!used_.contains({ client, std::string(protocol::field(m, Tag::ClOrdID)) }))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_clordid(out, m, order, now, reported()); }, "8"); return; }
            if (!(text_excludes(protocol::field(m, Tag::ClOrdID), "@,\"|") && text_length(protocol::field(m, Tag::ClOrdID), 1, 20))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_clordid_text(out, m, order, now, reported()); }, "8"); return; }
            if (!text_length(protocol::field(m, Tag::Account), 1, 16)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_account(out, m, order, now, reported()); }, "8"); return; }
            if (!number_in(protocol::field(m, Tag::OrderQty), 1, 10000000)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_quantity(out, m, order, now, reported()); }, "8"); return; }
            if (!(protocol::field(m, Tag::Side) == "1" || protocol::field(m, Tag::Side) == "2" || protocol::field(m, Tag::Side) == "5" || protocol::field(m, Tag::Side) == "6")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_side(out, m, order, now, reported()); }, "8"); return; }
            if (!number_in(protocol::field(m, Tag::PegDifference), -100, 100)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_peg_difference(out, m, order, now, reported()); }, "8"); return; }
            if ((protocol::field(m, Tag::OrdType) == "1" || one_of(protocol::field(m, Tag::TimeInForce), { "2", "3", "4", "7" }) || one_of(protocol::field(m, Tag::ExecInst), { "f", "y" })) && !number_in(protocol::field(m, Tag::MaxFloor), 0, 0)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_max_floor(out, m, order, now, reported()); }, "8"); return; }
            if ((one_of(protocol::field(m, Tag::ExecInst), { "u", "r", "s", "t", "f", "y" }) || (protocol::field(m, Tag::ExecInst) == "j" && protocol::field(m, Tag::MaxFloor) != "0") || one_of(protocol::field(m, Tag::TimeInForce), { "4", "2", "7" }) || (protocol::field(m, Tag::OrdType) == "2" && protocol::field(m, Tag::MaxFloor) != "0") || protocol::field(m, Tag::ExtendedExecInst) == "F") && !number_in(protocol::field(m, Tag::MinQty), 0, 0)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_min_qty(out, m, order, now, reported()); }, "8"); return; }
            if ((one_of(protocol::field(m, Tag::ExecInst), { "M", "o", "P", "R", "d", "z", "Q", "u", "r", "s", "t", "f", "y", "1" }) || protocol::field(m, Tag::OrdType) != "2" || one_of(protocol::field(m, Tag::TimeInForce), { "2", "3", "4", "7" })) && !!one_of(protocol::field(m, Tag::DisplayInst), { "P" })) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_display_inst(out, m, order, now, reported()); }, "8"); return; }
            if ((protocol::field(m, Tag::OrdType) != "P" || (protocol::field(m, Tag::ExecInst) != "o" && protocol::field(m, Tag::ExecInst) != "P" && protocol::field(m, Tag::ExecInst) != "M")) && !!one_of(protocol::field(m, Tag::RoutingInst), { "N" })) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_routing_inst(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::ExecInst) != "M" && !!one_of(protocol::field(m, Tag::ExtendedExecInst), { "F" })) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_extended_exec_inst(out, m, order, now, reported()); }, "8"); return; }
            if (!(listed_.contains(protocol::field(m, Tag::Symbol)))) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_symbol(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::OrdType) == "2" && !(!protocol::field(m, Tag::Price).empty())) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_price(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::OrdType) == "1" && !number_in(protocol::field(m, Tag::Price), 0, 0)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_market_price(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::Side) == "5" && !(protocol::field(m, Tag::LocateReqd) == "N")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_locate_short(out, m, order, now, reported()); }, "8"); return; }
            if (protocol::field(m, Tag::Side) == "6" && !(protocol::field(m, Tag::LocateReqd) == "N")) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_invalid_locate_exempt(out, m, order, now, reported()); }, "8"); return; }
            const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
            if (controls.max_order_share_size && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > controls.max_order_share_size_shares) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_share_size(out, m, order, now, reported()); }, "8"); return; }
            if (controls.max_order_notional_value && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > controls.max_order_notional_value_dollars * 10000) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_risk_notional(out, m, order, now, reported()); }, "8"); return; }
            if (broken(risk, 0, 0)) { rejected([&](protocol::Writer& out, const Order& order) { to_fix_arc_stopped(out, m, order, now, reported()); }, "8"); return; }   // admitted, it would breach a limit of its client's
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            Order order{ numbered(), std::string(protocol::field(m, Tag::ClOrdID)), 0, client, account_, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, 0, {}, 0, {}, {}, {}, 0, 0 };
            order.port = port_of(client);
            auto ipc = to_fix_new_order(m, order);
            order.remaining = ipc.quantity.get().value();
            order.time_in_force = static_cast<char>(ipc.time_in_force.get().value());
            order.display = static_cast<char>(ipc.display.get().value());
            order.side = static_cast<char>(ipc.side.get().value());   // the side its client's net limits count it on
            order.owner = risk.username;   // the client that entered it
            order.quantity = order.remaining;
            order.requested = order.reference;
            order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
            order.entered_extended_exec_inst = std::string(protocol::field(m, Tag::ExtendedExecInst));
            order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
            order.entered_max_floor = std::string(protocol::field(m, Tag::MaxFloor));
            order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
            order.entered_order_capacity = std::string(protocol::field(m, Tag::OrderCapacity));
            order.entered_side = std::string(protocol::field(m, Tag::Side));
            order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
            order.entered_account = std::string(protocol::field(m, Tag::Account));
            order.entered_expire_time = std::string(protocol::field(m, Tag::ExpireTime));
            order.entered_anti_internalization_qualifiers_aiqid = std::string(protocol::field(m, Tag::AntiInternalizationQualifiersAIQID));
            order.entered_order_qty = std::string(protocol::field(m, Tag::OrderQty));
            order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
            order.entered_display_range = std::string(protocol::field(m, Tag::DisplayRange));
            order.entered_display_inst = std::string(protocol::field(m, Tag::DisplayInst));
            order.entered_routing_inst = std::string(protocol::field(m, Tag::RoutingInst));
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
            if (protocol::field(m, Tag::OrderQty) != orders_.at(found->second).entered_order_qty || (protocol::field(m, Tag::Side) != orders_.at(found->second).entered_side && !((protocol::field(m, Tag::Side) == "2" || protocol::field(m, Tag::Side) == "5" || protocol::field(m, Tag::Side) == "6") && (orders_.at(found->second).entered_side == "2" || orders_.at(found->second).entered_side == "5" || orders_.at(found->second).entered_side == "6"))) || protocol::field(m, Tag::Symbol) != orders_.at(found->second).entered_symbol) {   // names what it must match otherwise than the order was entered with
                respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_unmatched(out, m, orders_.at(found->second), now); }, now);
                return;
            }
            Order& order = orders_.at(found->second);
            order.requested = std::string(protocol::field(m, Tag::ClOrdID));
            if (!(text_excludes(protocol::field(m, Tag::ClOrdID), "@,\"|") && text_length(protocol::field(m, Tag::ClOrdID), 1, 20))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_invalid_clordid(out, m, order, now); }, now); return; }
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
            if (replacing_.contains(found->second) || orders_.at(found->second).replaced_id != 0) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_pending(out, m, orders_.at(found->second), now); }, now); return; }   // a replace of it pending: refused, as the venue does
            if (orders_.at(found->second).replaced_id != 0) {
                Held waiting{ std::string(type), std::string(m), std::string(protocol::field(m, Tag::ClOrdID)) };
                if (!waiting.introduces.empty()) awaiting_[{ client, waiting.introduces }] = found->second;
                held_[found->second].push_back(std::move(waiting));
                return;
            }
            const Order& replaced = orders_.at(found->second);
            if ((!protocol::field(m, Tag::ExecInst).empty() && protocol::field(m, Tag::ExecInst) != replaced.entered_exec_inst) || protocol::field(m, Tag::OrdType) != replaced.entered_ord_type || (!protocol::field(m, Tag::OrderCapacity).empty() && protocol::field(m, Tag::OrderCapacity) != replaced.entered_order_capacity) || protocol::field(m, Tag::Side) != replaced.entered_side || protocol::field(m, Tag::Symbol) != replaced.entered_symbol || (!protocol::field(m, Tag::TimeInForce).empty() && protocol::field(m, Tag::TimeInForce) != replaced.entered_time_in_force)) {   // names what it must match otherwise than the order was entered with
                respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_unmatched(out, m, replaced, now); }, now);
                return;
            }
            if (busy()) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_busy(out, m, replaced, now); }, now); return; }   // past its backlog limit: busy, the order standing
            if (!([&](std::string_view text) { std::uint64_t value = 0; const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value); return text.empty() || error != std::errc{} || end != text.data() + text.size() || value >= replaced.quantity - replaced.remaining; }(protocol::field(m, Tag::OrderQty)))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_below_executed(out, m, replaced, now); }, now); return; }
            if (protocol::field(m, Tag::OrdType) == "2" && !(!protocol::field(m, Tag::Price).empty())) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_price_removed(out, m, replaced, now); }, now); return; }
            if (!(protocol::field(m, Tag::OrdType) == "2" || protocol::field(m, Tag::OrdType) == "P")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_market_refused(out, m, replaced, now); }, now); return; }
            if (!(text_excludes(protocol::field(m, Tag::ClOrdID), "@,\"|") && text_length(protocol::field(m, Tag::ClOrdID), 1, 20))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_invalid_clordid(out, m, replaced, now); }, now); return; }
            if (!text_length(protocol::field(m, Tag::Account), 1, 16)) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_invalid_account(out, m, replaced, now); }, now); return; }
            if (!number_in(protocol::field(m, Tag::OrderQty), 1, 10000000)) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_invalid_quantity(out, m, replaced, now); }, now); return; }
            if (!number_in(protocol::field(m, Tag::PegDifference), -100, 100)) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_invalid_peg_difference(out, m, replaced, now); }, now); return; }
            const auto& controls = clients_.at(client)->controls;   // the risk controls the venue declares of the client
            if (controls.max_order_share_size && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) > controls.max_order_share_size_shares) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_share_size_replace(out, m, replaced, now); }, now); return; }
            if (controls.max_order_notional_value && static_cast<long double>(protocol::field_scaled(m, Tag::OrderQty, 0)) * static_cast<long double>(protocol::field_scaled(m, Tag::Price, 4)) > controls.max_order_notional_value_dollars * 10000) { respond(client, "9", [&](protocol::Writer& out) { to_fix_risk_notional_replace(out, m, replaced, now); }, now); return; }
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            std::string carried(m);   // the replace, with what it leaves out as the order was entered with it
            if (protocol::field(m, Tag::ExecInst).empty() && !replaced.entered_exec_inst.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::ExecInst))).append("=").append(replaced.entered_exec_inst).append("\x01");
            if (protocol::field(m, Tag::OrderCapacity).empty() && !replaced.entered_order_capacity.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::OrderCapacity))).append("=").append(replaced.entered_order_capacity).append("\x01");
            if (protocol::field(m, Tag::TimeInForce).empty() && !replaced.entered_time_in_force.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::TimeInForce))).append("=").append(replaced.entered_time_in_force).append("\x01");
            if (protocol::field(m, Tag::MinQty).empty() && !replaced.entered_min_qty.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::MinQty))).append("=").append(replaced.entered_min_qty).append("\x01");
            Order order = replaced;
            order.first_id = 0;   // a replacement is reported by its own id
            if (!protocol::field(m, Tag::ExecInst).empty()) order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
            if (!protocol::field(m, Tag::OrderCapacity).empty()) order.entered_order_capacity = std::string(protocol::field(m, Tag::OrderCapacity));
            if (!protocol::field(m, Tag::TimeInForce).empty()) order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
            if (!protocol::field(m, Tag::MinQty).empty()) order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
            order.entered_account = std::string(protocol::field(m, Tag::Account));
            order.entered_order_qty = std::string(protocol::field(m, Tag::OrderQty));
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
            order.display = static_cast<char>(ipc.display.get().value());
            order.side = static_cast<char>(ipc.side.get().value());   // the side its client's net limits count it on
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

    // An order the engine lowered where it stands: its size and what is open, by the shares taken; one left with nothing is canceled.
    void lower(std::uint64_t id, std::uint64_t shares) {
        auto found = orders_.find(id);
        if (found == orders_.end()) return;
        const std::uint64_t taken = std::min(shares, found->second.remaining);
        found->second.remaining -= taken;
        found->second.quantity -= taken;
        if (found->second.remaining == 0) close(id);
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

    // An execution of an order a client entered, counted in what its orders have executed: the client, or none.
    Risk* exposed(std::uint64_t id, std::uint64_t shares, long double price) {
        const auto found = orders_.find(id);
        if (found == orders_.end() || found->second.owner.empty()) return nullptr;
        const auto risk = risks_.find(found->second.owner);
        if (risk == risks_.end()) return nullptr;
        risk->second.executed += static_cast<long double>(shares) * price;
        if (found->second.side == 'B') risk->second.executed_buy += static_cast<long double>(shares) * price; else risk->second.executed_sell += static_cast<long double>(shares) * price;
        return &risk->second;
    }

    // Is a limit of a client's broken, were `entering` more left open and `leaving` less: what its orders have
    // executed, or leave open, past what it declares? Broken, the client is stopped for the rest of the day and
    // what that breach cancels is canceled. A client stopped stays so.
    bool broken(Risk& risk, long double entering, long double leaving) {
        if (risk.stopped) return true;
        const long double executed = risk.executed;
        (void)entering;
        (void)leaving;
        const long double net_executed = risk.executed_buy > risk.executed_sell ? risk.executed_buy - risk.executed_sell : risk.executed_sell - risk.executed_buy;   // its buys executed netted against its sells, whichever way it stands
        if (!risk.stopped && risk.controls.aggregate_risk_control_gross_notional_exposure && executed > risk.controls.aggregate_risk_control_gross_notional_exposure_dollars * 10000) { risk.stopped = true; canceled_fix_arc_gross_notional(risk); }   // AggregateRiskControl.GrossNotionalExposure
        if (!risk.stopped && risk.controls.aggregate_risk_control_net_notional_exposure && net_executed > risk.controls.aggregate_risk_control_net_notional_exposure_dollars * 10000) { risk.stopped = true; canceled_fix_arc_net_notional(risk); }   // AggregateRiskControl.NetNotionalExposure
        return risk.stopped;
    }

    // The client's open orders fix_arc_gross_notional cancels (AggregateRiskControl.GrossNotionalExposure), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_arc_gross_notional(const Risk& risk) {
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

    // The client's open orders fix_arc_net_notional cancels (AggregateRiskControl.NetNotionalExposure), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_arc_net_notional(const Risk& risk) {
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

    // The client's open orders fix_cancel_on_disconnect_all cancels (CancelOnDisconnect), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_cancel_on_disconnect_all(const Risk& risk) {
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

    // The client's open orders fix_cancel_on_disconnect_continuous cancels (CancelOnDisconnect), each as fix_cancel_order cancels an order, marked 'Z'
    // as the request last acting on it, which tells the answer to its cancel apart.
    void canceled_fix_cancel_on_disconnect_continuous(const Risk& risk) {
        std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
        for (const auto& held : orders_) if (held.second.owner == risk.username && !(held.second.entered_time_in_force == "2" || held.second.entered_time_in_force == "7")) taken.push_back(held.first);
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

    // A client's session ended other than by its logout: what each breach of its made so does.
    void disconnected(const Risk& risk) {
        if (risk.controls.cancel_on_disconnect && listed_in(risk.controls.cancel_on_disconnect_orders, "All")) canceled_fix_cancel_on_disconnect_all(risk);   // CancelOnDisconnect
        if (risk.controls.cancel_on_disconnect && listed_in(risk.controls.cancel_on_disconnect_orders, "AllExcludingOnOpenOnClose")) canceled_fix_cancel_on_disconnect_continuous(risk);   // CancelOnDisconnect
    }

    Emit emit_;
    // Each fact of an instrument's listing the risk controls read, as the store said it.
    struct Known {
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

    // The comp id a session logged on as: the client whose port's self-match settings its orders read.
    std::string port_of(std::size_t client) const {
        for (const auto& [comp_id, at] : comp_ids_) { if (at == client) { return comp_id; } }
        return {};
    }
    std::map<std::string, std::string, std::less<>> credentials_;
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
    std::set<std::pair<std::size_t, std::string>> used_;   // every reference a session has given an order, which none may give again
};

}  // namespace sim::orderentry
