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
#include "external/orders-ouch/v5.0/messages/application/EnterOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ModifyOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ReplaceOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/MassCancelRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/MassCancelResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/RejectedOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AccountQueryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ReplacedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderModifiedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderExecutedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/BrokenTradeMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderRestatedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderPriorityUpdateMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelPendingMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelRejectMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AiqCanceledMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CanceledMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AccountQueryMessage.hpp"
#include "external/orders-ouch/v5.0/structs/ServerPacketHeader.hpp"
#include "external/orders-ouch/v5.0/structs/ClientPacketHeader.hpp"
#include "external/orders-ouch/v5.0/messages/session/UnsequencedDataPacket.hpp"
#include "SoupBinSession.hpp"
#include "../ipc/IpcBus.hpp"
#include "../charts/EntryState.hpp"
#include "protocols/ipc/structs/NewOrderMessage.hpp"
#include "protocols/ipc/structs/CancelOrderMessage.hpp"
#include "protocols/ipc/structs/ReduceOrderMessage.hpp"
#include "protocols/ipc/structs/ReplaceOrderMessage.hpp"
#include "protocols/ipc/structs/TradeMessage.hpp"
#include "protocols/ipc/structs/TradeBrokenMessage.hpp"
#include "protocols/ipc/structs/OrderRestedMessage.hpp"
#include "protocols/ipc/structs/CancelPendingMessage.hpp"
#include "protocols/ipc/structs/ReduceRefusedMessage.hpp"
#include "protocols/ipc/structs/OrderCanceledMessage.hpp"
#include "protocols/ipc/structs/OrderReducedMessage.hpp"
#include "protocols/ipc/structs/OrderEliminatedMessage.hpp"
#include "protocols/ipc/structs/OrderRefusedMessage.hpp"
#include "protocols/ipc/structs/OrderAcceptedMessage.hpp"
#include "protocols/ipc/structs/OrderReplacedMessage.hpp"

namespace sim::orderentry {

namespace protocol = ::nasdaq::nsmequities::orders::ouch::v5_0;
namespace ipc_ns = ::nasdaq::nsmequities::openmatchingengine::ipc::v2026;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// One option of a message's appendage of options - each a length byte, counting what follows it, then
// the option's tag and its value - in the bytes the message's appendage length counts: the value of
// the option of this tag and size, big endian, or none where the message carries no such option.
inline std::optional<std::uint64_t> option(const std::byte* begin, const std::byte* end, std::uint8_t tag, std::size_t size) {
    for (const std::byte* at = begin; at + 2 <= end; ) {
        const std::size_t length = std::to_integer<std::uint8_t>(at[0]);
        if (length == 0 || at + 1 + length > end) return std::nullopt;
        if (std::to_integer<std::uint8_t>(at[1]) == tag && length - 1 == size) {
            std::uint64_t value = 0;
            for (std::size_t i = 0; i < size; ++i) value = (value << 8) | std::to_integer<std::uint8_t>(at[2 + i]);
            return value;
        }
        at += 1 + length;
    }
    return std::nullopt;
}

// Nanoseconds since the Unix epoch as nanoseconds since midnight in a time zone.
inline std::uint64_t nanoseconds_since_midnight(std::uint64_t unix_nanoseconds, const std::chrono::time_zone* zone) {
    const auto local = zone->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ unix_nanoseconds } });
    return static_cast<std::uint64_t>((local - std::chrono::floor<std::chrono::days>(local)).count());
}

// The America/New_York time zone a timestamp is counted in.
inline const std::chrono::time_zone* new_york() {
    static const auto* zone = std::chrono::locate_zone("America/New_York");
    return zone;
}

// A message's appendage of options as it arrived: the bytes its length counts, no further than
// the packet went.
template <typename Message>
std::string_view appendage(const Message& m, std::string_view packet) {
    const char* begin = reinterpret_cast<const char*>(m.tail);
    const char* end = packet.data() + packet.size();
    if (begin >= end) return {};
    return { begin, std::min<std::size_t>(m.fields.appendage_length.get().value(), static_cast<std::size_t>(end - begin)) };
}

// The options of an appendage a response echoes: each element - a length counting its tag and
// its value, the tag, the value - whose tag is one of those named, as it arrived. One a zero
// leaves unstated is left out where its value is zero.
inline std::string echoed(std::string_view options, std::initializer_list<std::uint8_t> tags, std::initializer_list<std::uint8_t> unset) {
    std::string out;
    for (std::size_t at = 0; at + 2 <= options.size(); ) {
        const std::size_t length = static_cast<std::uint8_t>(options[at]);
        if (length == 0 || at + 1 + length > options.size()) break;
        const auto tag = static_cast<std::uint8_t>(options[at + 1]);
        const bool zero = options.substr(at + 2, length - 1).find_first_not_of('\0') == std::string_view::npos;
        if (std::find(tags.begin(), tags.end(), tag) != tags.end() && !(zero && std::find(unset.begin(), unset.end(), tag) != unset.end()))
            out.append(options.substr(at, 1 + length));
        at += 1 + length;
    }
    return out;
}

// An option a response states of its own: its length, counting its tag and its value, the tag,
// and the value as a number of that many bytes, the first the most significant.
inline std::string stated(std::uint8_t tag, std::size_t size, std::uint64_t value) {
    std::string out;
    out.push_back(static_cast<char>(1 + size));
    out.push_back(static_cast<char>(tag));
    for (std::size_t at = size; at > 0; --at) out.push_back(static_cast<char>((value >> (8 * (at - 1))) & 0xff));
    return out;
}

// A replacement's options: those its replace gives, and every one of the order replaced that the
// replace leaves out - but for those a replace must give again.
inline std::string merged(std::string_view kept, std::string_view given, std::initializer_list<std::uint8_t> forgotten) {
    std::string out(given);
    for (std::size_t at = 0; at + 2 <= kept.size(); ) {
        const std::size_t length = static_cast<std::uint8_t>(kept[at]);
        if (length == 0 || at + 1 + length > kept.size()) break;
        const auto tag = static_cast<std::uint8_t>(kept[at + 1]);
        bool stated = std::find(forgotten.begin(), forgotten.end(), tag) != forgotten.end();
        for (std::size_t in = 0; !stated && in + 2 <= given.size(); ) {
            const std::size_t size = static_cast<std::uint8_t>(given[in]);
            if (size == 0 || in + 1 + size > given.size()) break;
            stated = static_cast<std::uint8_t>(given[in + 1]) == tag;
            in += 1 + size;
        }
        if (!stated) out.append(kept.substr(at, 1 + length));
        at += 1 + length;
    }
    return out;
}

// The bytes a message's fixed part takes: all of it, less the tail a variable-length one reserves.
template <typename Message>
constexpr std::size_t fixed_size() {
    if constexpr (requires { Message::tail_capacity; }) return sizeof(Message) - Message::tail_capacity;
    else return sizeof(Message);
}

// How many bytes of a message's options its packet holds: those the message counts, and no more than arrived past its
// fixed part, however many it counts. The packet's own length is its session's, which hands on only a packet whole.
template <typename Message>
std::size_t arrived(const Message& m, std::size_t counted) {
    const std::size_t whole = m.header.packet_length.get().value() + 2;
    return whole > fixed_size<Message>() ? std::min(counted, whole - fixed_size<Message>()) : 0;
}

// How a client's port is set up for self-match prevention, as the venue declares its participants: who it is at a
// level, the level and who it is at it where the venue sets the port at one (Level), its default strategy
// (Strategy). None where it declares nothing, so its orders are kept from no other at that level.
inline std::string_view port_self_match(std::string_view username, std::string_view setting) {
    if (username == "MAKER1" && setting == "Mpid") return "MKR1";
    if (username == "MAKER1" && setting == "Organization") return "ORGM";
    if (username == "MAKER1" && setting == "Affiliate") return "AFFM";
    if (username == "TAKER1" && setting == "Mpid") return "TKR1";
    if (username == "TAKER1" && setting == "Organization") return "ORGT";
    if (username == "TAKER1" && setting == "Affiliate") return "AFFT";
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

// The firm a client's port is tied to, as the venue declares its participants: none where it declares none.
inline std::string_view port_firm(std::string_view username) {
    if (username == "MAKER1") return "MKR1";
    if (username == "TAKER1") return "TKR1";
    return {};
}

// An option of text an order carries, its bytes as text; what one carrying none, or a blank, is read as where not.
inline std::string carried_text(const std::string& options, std::uint8_t tag, std::size_t size, std::string_view absent) {
    const auto held = option(reinterpret_cast<const std::byte*>(options.data()), reinterpret_cast<const std::byte*>(options.data()) + options.size(), tag, size);
    std::string text;
    if (held) { for (std::size_t at = size; at > 0; --at) text.push_back(static_cast<char>((*held >> (8 * (at - 1))) & 0xff)); }
    if (text.find_first_not_of(' ') == std::string::npos) text = std::string(absent.substr(0, size));
    return text;
}

// An order the gateway admitted: its id, the client's reference to it, the shares still open,
// and the Account that owns it - its port's, whichever connection entered it.
struct Order {
    std::uint64_t id = 0;
    std::uint64_t reference = 0;
    std::uint64_t remaining = 0;
    std::size_t account = 0;
    std::uint64_t channel = 0;   // the order flow channel it was entered on, within which its reference names it
    bool traded = false;   // has it traded, so that once closed it is kept for a broken trade's answer
    protocol::enter_order_message::fields_type entered{};   // what the client entered it with, which a response restates
    protocol::enter_order_message request{};   // the request that admitted it, answered once the engine has it
    std::string options{};   // the options it was entered with, as they arrived, less those a replace changed: what a response echoes
    std::string firm{};   // the firm its client was admitted under, which the engine is told
    std::string port{};   // the client whose port entered it, whose port's self-match settings it reads
    std::int64_t price = 0;   // the price the engine took it at, as its acceptance says: the venue may reprice it on entry
    std::uint64_t executed = 0;   // the shares it has executed, which an intended size counts
    char pending = 0;   // the code of the request last acting on it, which tells its answers apart
    std::uint32_t told = 0;   // the responses told at most once of it, a bit each, those told set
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

// enter_order_message -> new_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_enter_order)
inline ipc_ns::new_order_message to_ouch_enter_order(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::new_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.late_limit.set(static_cast<value_of<decltype(out.late_limit)>>('R'));
    out.extended_close.set(static_cast<value_of<decltype(out.extended_close)>>('N'));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case 'T': return 'S'; case 'E': return 'S'; default: return value; } }(static_cast<char>(m.fields.side.get().value()))));
    out.quantity.set(m.fields.quantity.get().value());
    out.symbol.set(m.fields.symbol.get().value());
    out.price.set(static_cast<long long>(m.fields.price.get().value()) == 2147483647 || static_cast<long long>(m.fields.price.get().value()) == 2000000000 ? std::nullopt : std::make_optional<value_of<decltype(out.price)>>(static_cast<value_of<decltype(out.price)>>(m.fields.price.get().value())));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.expire_time.set(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 15, 4).value_or(0));
    out.peg.set(static_cast<value_of<decltype(out.peg)>>(static_cast<char>(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 6, 1).value_or(static_cast<std::uint64_t>('L'))))));
    out.peg_offset.set(static_cast<std::int32_t>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 7, 4).value_or(0)));
    out.min_qty.set(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 3, 4).value_or(0));
    out.post_only.set(static_cast<value_of<decltype(out.post_only)>>(static_cast<char>(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 12, 1).value_or(static_cast<std::uint64_t>('N'))))));
    out.imbalance_only.set(static_cast<value_of<decltype(out.imbalance_only)>>([](char value) { switch (value) { case 'I': return 'Y'; case 'O': return 'N'; case 'T': return 'N'; case 'Q': return 'N'; case 'B': return 'N'; case 'D': return 'N'; default: return value; } }(static_cast<char>(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 17, 1).value_or(static_cast<std::uint64_t>('N')))))));
    out.extended_life_book.set(static_cast<value_of<decltype(out.extended_life_book)>>([](char value) { switch (value) { case 'I': return 'N'; case 'O': return 'N'; case 'T': return 'N'; case 'Q': return 'N'; case 'B': return 'B'; case 'D': return 'N'; default: return value; } }(static_cast<char>(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 17, 1).value_or(static_cast<std::uint64_t>('N')))))));
    out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>(static_cast<char>(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 16, 1).value_or(static_cast<std::uint64_t>('N'))))));
    out.max_floor.set(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 5, 4).value_or(0));
    out.random_reserve.set(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 13, 4).value_or(0));
    out.discretion_price.set(static_cast<value_of<decltype(out.discretion_price)>>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 9, 8).value_or(0)));
    out.discretion_type.set(static_cast<value_of<decltype(out.discretion_type)>>(static_cast<char>(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 10, 1).value_or(static_cast<std::uint64_t>('L'))))));
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>(static_cast<char>(m.fields.side.get().value())));
    out.instruction.set(static_cast<value_of<decltype(out.instruction)>>([](char value) { switch (value) { case 'Y': return 'Y'; default: return 'N'; } }(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value()))));
    out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case 'Z': return 'Y'; default: return value; } }(static_cast<char>(m.fields.display.get().value()))));
    { const std::optional<std::uint64_t> held = option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 2, 4); std::string text; if (held) { for (int at = 3; at >= 0; --at) text.push_back(static_cast<char>((*held >> (8 * at)) & 0xff)); } if (text.find_first_not_of(' ') == std::string::npos) text = order.firm.substr(0, 4); out.attribution.set(std::string_view{text}); }
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>(static_cast<char>(m.fields.cross_type.get().value())));
    out.self_match_strategy.set(static_cast<value_of<decltype(out.self_match_strategy)>>([](char value) { switch (value) { case 'Y': return 'D'; case 'D': return 'D'; case 'O': return 'O'; case 'W': return 'W'; case 'R': return 'R'; case 'y': return 'D'; case 'd': return 'D'; case 'o': return 'O'; case 'w': return 'W'; case 'r': return 'R'; case 'Z': return 'D'; case 'E': return 'D'; case 'P': return 'O'; case 'X': return 'W'; case 'S': return 'R'; case '0': return 'D'; case '1': return 'D'; case '2': return 'O'; case '4': return 'W'; case '5': return 'R'; case '*': return 'N'; default: return value; } }(static_cast<char>(port_default(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1).value_or(static_cast<std::uint64_t>('\0'))), '*', order.port, "Strategy")))));
    out.self_match_level.set(static_cast<value_of<decltype(out.self_match_level)>>([](char value) { switch (value) { case 'Y': return 'F'; case 'D': return 'F'; case 'O': return 'F'; case 'W': return 'F'; case 'R': return 'F'; case 'y': return 'O'; case 'd': return 'O'; case 'o': return 'O'; case 'w': return 'O'; case 'r': return 'O'; case 'Z': return 'A'; case 'E': return 'A'; case 'P': return 'A'; case 'X': return 'A'; case 'S': return 'A'; case '0': return 'M'; case '1': return 'M'; case '2': return 'M'; case '4': return 'M'; case '5': return 'M'; case '*': return 'N'; default: return value; } }(static_cast<char>(port_default(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1).value_or(static_cast<std::uint64_t>('\0'))), '*', order.port, "Strategy")))));
    out.aiq_strategy.set(static_cast<value_of<decltype(out.aiq_strategy)>>(static_cast<char>(port_default(static_cast<char>(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1).value_or(static_cast<std::uint64_t>('\0'))), '*', order.port, "Strategy"))));
    out.self_match_group.set(static_cast<value_of<decltype(out.self_match_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::optional<std::uint64_t> held = option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 30, 2); mix(std::to_string(held.value_or(8224ull))); } return key == 0 ? 1 : key; }()));
    out.self_match_mpid.set(static_cast<value_of<decltype(out.self_match_mpid)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Mpid"); if (text.empty()) return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.self_match_organization.set(static_cast<value_of<decltype(out.self_match_organization)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Organization"); if (text.empty()) return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.self_match_affiliate.set(static_cast<value_of<decltype(out.self_match_affiliate)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Affiliate"); if (text.empty()) return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// cancel_order_message -> cancel_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_cancel_order)
inline ipc_ns::cancel_order_message to_ouch_cancel_order(const protocol::cancel_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(order.entered.symbol.get().value());
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// cancel_order_message -> reduce_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_reduce_order)
inline ipc_ns::reduce_order_message to_ouch_reduce_order(const protocol::cancel_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::reduce_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(order.entered.symbol.get().value());
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>(static_cast<char>(order.entered.side.get().value())));
    out.quantity.set(intended(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// modify_order_message -> reduce_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_modify_order)
inline ipc_ns::reduce_order_message to_ouch_modify_order(const protocol::modify_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::reduce_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(order.entered.symbol.get().value());
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>(static_cast<char>(m.fields.side.get().value())));
    out.quantity.set(intended(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// replace_order_message -> replace_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_replace_order)
inline ipc_ns::replace_order_message to_ouch_replace_order(const protocol::replace_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::replace_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.replaced_id));
    out.replacement_id.set(static_cast<value_of<decltype(out.replacement_id)>>(order.id));
    out.symbol.set(order.entered.symbol.get().value());
    out.short_sale.set(static_cast<value_of<decltype(out.short_sale)>>(static_cast<char>(order.entered.side.get().value())));
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>(static_cast<char>(order.entered.cross_type.get().value())));
    out.extended_close.set(static_cast<value_of<decltype(out.extended_close)>>('N'));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case 'T': return 'S'; case 'E': return 'S'; default: return value; } }(static_cast<char>(order.entered.side.get().value()))));
    out.quantity.set(liable(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.price.set(static_cast<long long>(m.fields.price.get().value()) == 2147483647 || static_cast<long long>(m.fields.price.get().value()) == 2000000000 ? std::nullopt : std::make_optional<value_of<decltype(out.price)>>(static_cast<value_of<decltype(out.price)>>(m.fields.price.get().value())));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.expire_time.set(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 15, 4).value_or(0));
    out.peg.set(static_cast<value_of<decltype(out.peg)>>(static_cast<char>(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 6, 1).value_or(static_cast<std::uint64_t>('L'))))));
    out.peg_offset.set(static_cast<std::int32_t>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 7, 4).value_or(0)));
    out.min_qty.set(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 3, 4).value_or(0));
    out.post_only.set(static_cast<value_of<decltype(out.post_only)>>(static_cast<char>(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 12, 1).value_or(static_cast<std::uint64_t>('N'))))));
    out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>(static_cast<char>(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 16, 1).value_or(static_cast<std::uint64_t>('N'))))));
    out.max_floor.set(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 5, 4).value_or(0));
    out.random_reserve.set(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 13, 4).value_or(0));
    out.discretion_price.set(static_cast<value_of<decltype(out.discretion_price)>>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 9, 8).value_or(0)));
    out.discretion_type.set(static_cast<value_of<decltype(out.discretion_type)>>(static_cast<char>(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 10, 1).value_or(static_cast<std::uint64_t>('L'))))));
    out.instruction.set(static_cast<value_of<decltype(out.instruction)>>([](char value) { switch (value) { case 'Y': return 'Y'; default: return 'N'; } }(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value()))));
    out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case 'Z': return 'Y'; default: return value; } }(static_cast<char>(order.entered.display.get().value()))));
    { const std::optional<std::uint64_t> held = option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 2, 4); std::string text; if (held) { for (int at = 3; at >= 0; --at) text.push_back(static_cast<char>((*held >> (8 * at)) & 0xff)); } out.attribution.set(std::string_view{text}); }
    out.imbalance_only.set(static_cast<value_of<decltype(out.imbalance_only)>>([](char value) { switch (value) { case 'I': return 'Y'; case 'O': return 'N'; case 'T': return 'N'; case 'Q': return 'N'; case 'B': return 'N'; case 'D': return 'N'; default: return value; } }(static_cast<char>(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 17, 1).value_or(static_cast<std::uint64_t>('N')))))));
    out.extended_life_book.set(static_cast<value_of<decltype(out.extended_life_book)>>([](char value) { switch (value) { case 'I': return 'N'; case 'O': return 'N'; case 'T': return 'N'; case 'Q': return 'N'; case 'B': return 'B'; case 'D': return 'N'; default: return value; } }(static_cast<char>(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 17, 1).value_or(static_cast<std::uint64_t>('N')))))));
    out.self_match_strategy.set(static_cast<value_of<decltype(out.self_match_strategy)>>([](char value) { switch (value) { case 'Y': return 'D'; case 'D': return 'D'; case 'O': return 'O'; case 'W': return 'W'; case 'R': return 'R'; case 'y': return 'D'; case 'd': return 'D'; case 'o': return 'O'; case 'w': return 'W'; case 'r': return 'R'; case 'Z': return 'D'; case 'E': return 'D'; case 'P': return 'O'; case 'X': return 'W'; case 'S': return 'R'; case '0': return 'D'; case '1': return 'D'; case '2': return 'O'; case '4': return 'W'; case '5': return 'R'; case '*': return 'N'; default: return value; } }(static_cast<char>(port_default(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 29, 1).value_or(static_cast<std::uint64_t>('\0'))), '*', order.port, "Strategy")))));
    out.self_match_level.set(static_cast<value_of<decltype(out.self_match_level)>>([](char value) { switch (value) { case 'Y': return 'F'; case 'D': return 'F'; case 'O': return 'F'; case 'W': return 'F'; case 'R': return 'F'; case 'y': return 'O'; case 'd': return 'O'; case 'o': return 'O'; case 'w': return 'O'; case 'r': return 'O'; case 'Z': return 'A'; case 'E': return 'A'; case 'P': return 'A'; case 'X': return 'A'; case 'S': return 'A'; case '0': return 'M'; case '1': return 'M'; case '2': return 'M'; case '4': return 'M'; case '5': return 'M'; case '*': return 'N'; default: return value; } }(static_cast<char>(port_default(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 29, 1).value_or(static_cast<std::uint64_t>('\0'))), '*', order.port, "Strategy")))));
    out.aiq_strategy.set(static_cast<value_of<decltype(out.aiq_strategy)>>(static_cast<char>(port_default(static_cast<char>(option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 29, 1).value_or(static_cast<std::uint64_t>('\0'))), '*', order.port, "Strategy"))));
    out.self_match_group.set(static_cast<value_of<decltype(out.self_match_group)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::optional<std::uint64_t> held = option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 30, 2); mix(held ? std::to_string(*held) : std::string{}); } return key == 0 ? 1 : key; }()));
    out.self_match_mpid.set(static_cast<value_of<decltype(out.self_match_mpid)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Mpid"); if (text.empty()) return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.self_match_organization.set(static_cast<value_of<decltype(out.self_match_organization)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Organization"); if (text.empty()) return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.self_match_affiliate.set(static_cast<value_of<decltype(out.self_match_affiliate)>>([&]() -> std::uint64_t { std::uint64_t key = 14695981039346656037ull; const auto mix = [&key](std::string_view text) { for (const char c : text) { key ^= static_cast<unsigned char>(c); key *= 1099511628211ull; } key ^= 0x1f; key *= 1099511628211ull; }; { const std::string_view text = port_self_match(order.port, "Affiliate"); if (text.empty()) return 0; mix(text); } return key == 0 ? 1 : key; }()));
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// mass_cancel_request_message -> cancel_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_mass_cancel)
inline ipc_ns::cancel_order_message to_ouch_mass_cancel(const protocol::mass_cancel_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    ipc_ns::cancel_order_message out{};
    out.order_id.set(static_cast<value_of<decltype(out.order_id)>>(order.id));
    out.symbol.set(order.entered.symbol.get().value());
    out.timestamp.set(static_cast<value_of<decltype(out.timestamp)>>(send_time_nanos()));
    return out;
}

// mass_cancel_request_message -> mass_cancel_response_message  (NsmEquities.Ipc.Transforms.xml: ouch_mass_canceled)
inline protocol::mass_cancel_response_message to_ouch_mass_canceled(const protocol::mass_cancel_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::mass_cancel_response_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.firm.set(m.fields.firm.get().value());
    out.fields.symbol.set(m.fields.symbol.get().value());
    return out;
}

// disable_order_entry_request_message -> disable_order_entry_response_message  (NsmEquities.Ipc.Transforms.xml: ouch_disabled)
inline protocol::disable_order_entry_response_message to_ouch_disabled(const protocol::disable_order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::disable_order_entry_response_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.firm.set(m.fields.firm.get().value());
    return out;
}

// enable_order_entry_request_message -> enable_order_entry_response_message  (NsmEquities.Ipc.Transforms.xml: ouch_enabled)
inline protocol::enable_order_entry_response_message to_ouch_enabled(const protocol::enable_order_entry_request_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::enable_order_entry_response_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.firm.set(m.fields.firm.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_disabled)
inline protocol::rejected_order_message to_ouch_rejected_disabled(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(12));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// account_query_message -> account_query_response_message  (NsmEquities.Ipc.Transforms.xml: ouch_account_query)
inline protocol::account_query_response_message to_ouch_account_query(const protocol::account_query_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::account_query_response_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.next_user_ref_num.set(static_cast<value_of<decltype(out.fields.next_user_ref_num)>>(order.reference));
    return out;
}

// enter_order_message -> order_accepted_message  (NsmEquities.Ipc.Transforms.xml: ouch_order_accepted)
inline protocol::order_accepted_message to_ouch_order_accepted(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_accepted_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(order.price));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('L'));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(m.fields.side.get().value())));
    out.fields.quantity.set(m.fields.quantity.get().value());
    out.fields.symbol.set(m.fields.symbol.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(m.fields.capacity.get().value())));
    out.fields.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.fields.inter_market_sweep_eligibility)>>(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value())));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(m.fields.cross_type.get().value())));
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> order_accepted_message  (NsmEquities.Ipc.Transforms.xml: ouch_order_accepted_done)
inline protocol::order_accepted_message to_ouch_order_accepted_done(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_accepted_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(order.price));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('D'));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(m.fields.side.get().value())));
    out.fields.quantity.set(m.fields.quantity.get().value());
    out.fields.symbol.set(m.fields.symbol.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(m.fields.capacity.get().value())));
    out.fields.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.fields.inter_market_sweep_eligibility)>>(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value())));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(m.fields.cross_type.get().value())));
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// replace_order_message -> replaced_message  (NsmEquities.Ipc.Transforms.xml: ouch_replaced)
inline protocol::replaced_message to_ouch_replaced(const protocol::replace_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::replaced_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(order.entered.side.get().value())));
    out.fields.symbol.set(order.entered.symbol.get().value());
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(order.entered.display.get().value())));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(order.id));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(order.entered.capacity.get().value())));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(order.entered.cross_type.get().value())));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('L'));
    out.fields.orig_user_ref_num.set(m.fields.orig_user_ref_num.get().value());
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.quantity.set(liable(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.fields.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.fields.inter_market_sweep_eligibility)>>(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value())));
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// replace_order_message -> replaced_message  (NsmEquities.Ipc.Transforms.xml: ouch_replaced_done)
inline protocol::replaced_message to_ouch_replaced_done(const protocol::replace_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::replaced_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(order.entered.side.get().value())));
    out.fields.symbol.set(order.entered.symbol.get().value());
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(order.entered.display.get().value())));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(order.id));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(order.entered.capacity.get().value())));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(order.entered.cross_type.get().value())));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('D'));
    out.fields.orig_user_ref_num.set(m.fields.orig_user_ref_num.get().value());
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.quantity.set(liable(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.fields.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.fields.inter_market_sweep_eligibility)>>(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value())));
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// modify_order_message -> order_modified_message  (NsmEquities.Ipc.Transforms.xml: ouch_modified)
inline protocol::order_modified_message to_ouch_modified(const protocol::modify_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_modified_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(m.fields.side.get().value())));
    out.fields.quantity.set(intended(static_cast<std::uint64_t>(m.fields.quantity.get().value()), order));
    return out;
}

// modify_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_modify_side)
inline protocol::rejected_order_message to_ouch_rejected_modify_side(const protocol::modify_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(9));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    return out;
}

// enter_order_message -> order_accepted_message  (NsmEquities.Ipc.Transforms.xml: ouch_order_accepted_closed)
inline protocol::order_accepted_message to_ouch_order_accepted_closed(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_accepted_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('D'));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(m.fields.side.get().value())));
    out.fields.quantity.set(m.fields.quantity.get().value());
    out.fields.symbol.set(m.fields.symbol.get().value());
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(m.fields.capacity.get().value())));
    out.fields.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.fields.inter_market_sweep_eligibility)>>(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value())));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(m.fields.cross_type.get().value())));
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> order_accepted_message  (NsmEquities.Ipc.Transforms.xml: ouch_order_accepted_slid)
inline protocol::order_accepted_message to_ouch_order_accepted_slid(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_accepted_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.order_reference_number.set(static_cast<value_of<decltype(out.fields.order_reference_number)>>(order.id));
    out.fields.order_state.set(static_cast<value_of<decltype(out.fields.order_state)>>('D'));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>(static_cast<char>(m.fields.side.get().value())));
    out.fields.quantity.set(m.fields.quantity.get().value());
    out.fields.symbol.set(m.fields.symbol.get().value());
    out.fields.price.set(m.fields.price.get().value());
    out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(static_cast<char>(m.fields.time_in_force.get().value())));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.fields.display.get().value())));
    out.fields.capacity.set(static_cast<value_of<decltype(out.fields.capacity)>>(static_cast<char>(m.fields.capacity.get().value())));
    out.fields.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.fields.inter_market_sweep_eligibility)>>(static_cast<char>(m.fields.inter_market_sweep_eligibility.get().value())));
    out.fields.cross_type.set(static_cast<value_of<decltype(out.fields.cross_type)>>(static_cast<char>(m.fields.cross_type.get().value())));
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_resting)
inline protocol::order_executed_message to_ouch_executed_resting(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'P': return '2'; case 'R': return 'A'; case 'A': return 'A'; case 'C': return 'A'; default: return value; } }(static_cast<char>(m.market_session.get().value()))));
    if (static_cast<char>(m.auction.get().value()) == 'A' || static_cast<char>(m.auction.get().value()) == 'E' || static_cast<char>(m.auction.get().value()) == 'O' || static_cast<char>(m.auction.get().value()) == 'I' || static_cast<char>(m.auction.get().value()) == 'R' || static_cast<char>(m.auction.get().value()) == 'C' || static_cast<char>(m.auction.get().value()) == 'M' || static_cast<char>(m.auction.get().value()) == 'L') out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'A': return 'i'; case 'E': return 'n'; case 'O': return 'O'; case 'I': return 'K'; case 'R': return 'H'; case 'C': return 'C'; case 'M': return 'M'; case 'L': return 'L'; default: return 'i'; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_resting_improving)
inline protocol::order_executed_message to_ouch_executed_resting_improving(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'P': return '5'; case 'R': return '7'; case 'A': return 'A'; case 'C': return 'A'; default: return value; } }(static_cast<char>(m.market_session.get().value()))));
    if (static_cast<char>(m.auction.get().value()) == 'A' || static_cast<char>(m.auction.get().value()) == 'E' || static_cast<char>(m.auction.get().value()) == 'O' || static_cast<char>(m.auction.get().value()) == 'I' || static_cast<char>(m.auction.get().value()) == 'R' || static_cast<char>(m.auction.get().value()) == 'C' || static_cast<char>(m.auction.get().value()) == 'M' || static_cast<char>(m.auction.get().value()) == 'L') out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'A': return 'i'; case 'E': return 'n'; case 'O': return 'O'; case 'I': return 'K'; case 'R': return 'H'; case 'C': return 'C'; case 'M': return 'M'; case 'L': return 'L'; default: return 'i'; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_resting_retail)
inline protocol::order_executed_message to_ouch_executed_resting_retail(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'P': return '2'; case 'R': return 'e'; case 'A': return 'e'; case 'C': return 'e'; default: return value; } }(static_cast<char>(m.market_session.get().value()))));
    if (static_cast<char>(m.auction.get().value()) == 'A' || static_cast<char>(m.auction.get().value()) == 'E' || static_cast<char>(m.auction.get().value()) == 'O' || static_cast<char>(m.auction.get().value()) == 'I' || static_cast<char>(m.auction.get().value()) == 'R' || static_cast<char>(m.auction.get().value()) == 'C' || static_cast<char>(m.auction.get().value()) == 'M' || static_cast<char>(m.auction.get().value()) == 'L') out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'A': return 'i'; case 'E': return 'n'; case 'O': return 'O'; case 'I': return 'K'; case 'R': return 'H'; case 'C': return 'C'; case 'M': return 'M'; case 'L': return 'L'; default: return 'i'; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_hidden)
inline protocol::order_executed_message to_ouch_executed_hidden(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'P': return '9'; case 'R': return 'J'; case 'A': return 'J'; case 'C': return 'J'; default: return value; } }(static_cast<char>(m.market_session.get().value()))));
    if (static_cast<char>(m.auction.get().value()) == 'A' || static_cast<char>(m.auction.get().value()) == 'E' || static_cast<char>(m.auction.get().value()) == 'O' || static_cast<char>(m.auction.get().value()) == 'I' || static_cast<char>(m.auction.get().value()) == 'R' || static_cast<char>(m.auction.get().value()) == 'C' || static_cast<char>(m.auction.get().value()) == 'M' || static_cast<char>(m.auction.get().value()) == 'L') out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'A': return 'i'; case 'E': return 'n'; case 'O': return 'O'; case 'I': return 'K'; case 'R': return 'H'; case 'C': return 'C'; case 'M': return 'M'; case 'L': return 'L'; default: return 'i'; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_reserve)
inline protocol::order_executed_message to_ouch_executed_reserve(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'P': return '9'; case 'R': return 'u'; case 'A': return 'u'; case 'C': return 'u'; default: return value; } }(static_cast<char>(m.market_session.get().value()))));
    if (static_cast<char>(m.auction.get().value()) == 'A' || static_cast<char>(m.auction.get().value()) == 'E' || static_cast<char>(m.auction.get().value()) == 'O' || static_cast<char>(m.auction.get().value()) == 'I' || static_cast<char>(m.auction.get().value()) == 'R' || static_cast<char>(m.auction.get().value()) == 'C' || static_cast<char>(m.auction.get().value()) == 'M' || static_cast<char>(m.auction.get().value()) == 'L') out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'A': return 'i'; case 'E': return 'n'; case 'O': return 'O'; case 'I': return 'K'; case 'R': return 'H'; case 'C': return 'C'; case 'M': return 'M'; case 'L': return 'L'; default: return 'i'; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_midpoint)
inline protocol::order_executed_message to_ouch_executed_midpoint(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'N': return 'k'; case 'A': return 'i'; case 'E': return 'n'; default: return value; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_aggressor)
inline protocol::order_executed_message to_ouch_executed_aggressor(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'P': return '3'; case 'R': return 'R'; case 'A': return 'R'; case 'C': return 'R'; default: return value; } }(static_cast<char>(m.market_session.get().value()))));
    if (static_cast<char>(m.auction.get().value()) == 'A' || static_cast<char>(m.auction.get().value()) == 'E' || static_cast<char>(m.auction.get().value()) == 'O' || static_cast<char>(m.auction.get().value()) == 'I' || static_cast<char>(m.auction.get().value()) == 'R' || static_cast<char>(m.auction.get().value()) == 'C' || static_cast<char>(m.auction.get().value()) == 'M' || static_cast<char>(m.auction.get().value()) == 'L') out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'A': return 'i'; case 'E': return 'n'; case 'O': return 'O'; case 'I': return 'K'; case 'R': return 'H'; case 'C': return 'C'; case 'M': return 'O'; case 'L': return 'C'; default: return 'i'; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.aggressor_execution_id.get().value());
    return out;
}

// trade_message -> order_executed_message  (NsmEquities.Ipc.Transforms.xml: ouch_executed_aggressor_midpoint)
inline protocol::order_executed_message to_ouch_executed_aggressor_midpoint(const ipc_ns::trade_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_executed_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>([](char value) { switch (value) { case 'N': return 'm'; case 'A': return 'i'; case 'E': return 'n'; default: return value; } }(static_cast<char>(m.auction.get().value()))));
    out.fields.match_number.set(m.aggressor_execution_id.get().value());
    return out;
}

// trade_broken_message -> broken_trade_message  (NsmEquities.Ipc.Transforms.xml: ouch_broken_resting)
inline protocol::broken_trade_message to_ouch_broken_resting(const ipc_ns::trade_broken_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::broken_trade_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.clordid.set((order.replaced_id != 0 ? order.replace.fields.clordid.get().value() : order.entered.clordid.get().value()));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.match_number.set(m.execution_id.get().value());
    out.fields.broken_trade_reason.set(static_cast<value_of<decltype(out.fields.broken_trade_reason)>>(static_cast<char>(m.break_reason.get().value())));
    return out;
}

// trade_broken_message -> broken_trade_message  (NsmEquities.Ipc.Transforms.xml: ouch_broken_aggressor)
inline protocol::broken_trade_message to_ouch_broken_aggressor(const ipc_ns::trade_broken_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::broken_trade_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.clordid.set((order.replaced_id != 0 ? order.replace.fields.clordid.get().value() : order.entered.clordid.get().value()));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.match_number.set(m.aggressor_execution_id.get().value());
    out.fields.broken_trade_reason.set(static_cast<value_of<decltype(out.fields.broken_trade_reason)>>(static_cast<char>(m.break_reason.get().value())));
    return out;
}

// order_rested_message -> order_restated_message  (NsmEquities.Ipc.Transforms.xml: ouch_restated)
inline protocol::order_restated_message to_ouch_restated(const ipc_ns::order_rested_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_restated_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.order_restated_reason.set(static_cast<value_of<decltype(out.fields.order_restated_reason)>>('R'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_rested_message -> order_priority_update_message  (NsmEquities.Ipc.Transforms.xml: ouch_priority_update)
inline protocol::order_priority_update_message to_ouch_priority_update(const ipc_ns::order_rested_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::order_priority_update_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(m.price.get().value_or(2147483647)));
    out.fields.display.set(static_cast<value_of<decltype(out.fields.display)>>(static_cast<char>(m.display.get().value())));
    out.fields.order_reference_number.set(m.order_id.get().value());
    return out;
}

// cancel_pending_message -> cancel_pending_message  (NsmEquities.Ipc.Transforms.xml: ouch_cancel_pending)
inline protocol::cancel_pending_message to_ouch_cancel_pending(const ipc_ns::cancel_pending_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::cancel_pending_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// reduce_refused_message -> cancel_reject_message  (NsmEquities.Ipc.Transforms.xml: ouch_cancel_reject)
inline protocol::cancel_reject_message to_ouch_cancel_reject(const ipc_ns::reduce_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::cancel_reject_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_canceled_message -> aiq_canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_aiq_canceled)
inline protocol::aiq_canceled_message to_ouch_aiq_canceled(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::aiq_canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.decrement_shares.set(static_cast<value_of<decltype(out.fields.decrement_shares)>>(order.remaining));
    out.fields.order_cancel_reason.set(static_cast<value_of<decltype(out.fields.order_cancel_reason)>>('Q'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity_prevented_from_trading.set(m.prevented_quantity.get().value());
    out.fields.execution_price.set(static_cast<value_of<decltype(out.fields.execution_price)>>(m.prevented_price.get().value()));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>(static_cast<char>(m.prevented_liquidity.get().value())));
    out.fields.aiq_strategy.set(static_cast<value_of<decltype(out.fields.aiq_strategy)>>(static_cast<char>(m.prevented_strategy.get().value())));
    return out;
}

// order_reduced_message -> aiq_canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_aiq_reduced)
inline protocol::aiq_canceled_message to_ouch_aiq_reduced(const ipc_ns::order_reduced_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::aiq_canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.order_cancel_reason.set(static_cast<value_of<decltype(out.fields.order_cancel_reason)>>('Q'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.decrement_shares.set(m.quantity.get().value());
    out.fields.quantity_prevented_from_trading.set(m.prevented_quantity.get().value());
    out.fields.execution_price.set(static_cast<value_of<decltype(out.fields.execution_price)>>(m.prevented_price.get().value()));
    out.fields.liquidity_flag.set(static_cast<value_of<decltype(out.fields.liquidity_flag)>>(static_cast<char>(m.prevented_liquidity.get().value())));
    out.fields.aiq_strategy.set(static_cast<value_of<decltype(out.fields.aiq_strategy)>>(static_cast<char>(m.prevented_strategy.get().value())));
    return out;
}

// order_canceled_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_canceled)
inline protocol::canceled_message to_ouch_canceled(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(order.remaining));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('U'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_canceled_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_canceled_protected)
inline protocol::canceled_message to_ouch_canceled_protected(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(order.remaining));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('X'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_canceled_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_canceled_restricted)
inline protocol::canceled_message to_ouch_canceled_restricted(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(order.remaining));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('D'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_canceled_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_canceled_system)
inline protocol::canceled_message to_ouch_canceled_system(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(order.remaining));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('Z'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_canceled_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_canceled_supervisory)
inline protocol::canceled_message to_ouch_canceled_supervisory(const ipc_ns::order_canceled_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.quantity.set(static_cast<value_of<decltype(out.fields.quantity)>>(order.remaining));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('S'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_reduced_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_reduced)
inline protocol::canceled_message to_ouch_reduced(const ipc_ns::order_reduced_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('U'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    return out;
}

// order_eliminated_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_eliminated_halted)
inline protocol::canceled_message to_ouch_eliminated_halted(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('H'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    return out;
}

// order_eliminated_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_eliminated)
inline protocol::canceled_message to_ouch_eliminated(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>('I'));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    return out;
}

// order_eliminated_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_eliminated_market)
inline protocol::canceled_message to_ouch_eliminated_market(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>([](char value) { switch (value) { case 'D': return 'D'; default: return 'Z'; } }(static_cast<char>(m.elimination_reason.get().value()))));
    return out;
}

// order_eliminated_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_expired)
inline protocol::canceled_message to_ouch_expired(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>([](char value) { switch (value) { case 'D': return 'D'; default: return 'T'; } }(static_cast<char>(m.elimination_reason.get().value()))));
    return out;
}

// order_eliminated_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_expired_extended)
inline protocol::canceled_message to_ouch_expired_extended(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>([](char value) { switch (value) { case 'D': return 'D'; default: return 'T'; } }(static_cast<char>(m.elimination_reason.get().value()))));
    return out;
}

// order_eliminated_message -> canceled_message  (NsmEquities.Ipc.Transforms.xml: ouch_expired_timed)
inline protocol::canceled_message to_ouch_expired_timed(const ipc_ns::order_eliminated_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::canceled_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    out.fields.quantity.set(m.quantity.get().value());
    out.fields.cancel_order_reason.set(static_cast<value_of<decltype(out.fields.cancel_order_reason)>>([](char value) { switch (value) { case 'D': return 'D'; default: return 'T'; } }(static_cast<char>(m.elimination_reason.get().value()))));
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_quantity)
inline protocol::rejected_order_message to_ouch_rejected_quantity(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(19));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_price)
inline protocol::rejected_order_message to_ouch_rejected_price(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(29));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_min_qty)
inline protocol::rejected_order_message to_ouch_rejected_min_qty(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(13));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_max_floor)
inline protocol::rejected_order_message to_ouch_rejected_max_floor(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(4));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_side)
inline protocol::rejected_order_message to_ouch_rejected_side(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(9));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_aiq)
inline protocol::rejected_order_message to_ouch_rejected_aiq(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(64));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_display)
inline protocol::rejected_order_message to_ouch_rejected_display(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(3));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// enter_order_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_symbol)
inline protocol::rejected_order_message to_ouch_rejected_symbol(const protocol::enter_order_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.timestamp.set(static_cast<value_of<decltype(out.fields.timestamp)>>(nanoseconds_since_midnight(static_cast<std::uint64_t>(send_time_nanos()), new_york())));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(23));
    out.fields.user_ref_num.set(m.fields.user_ref_num.get().value());
    out.fields.clordid.set(m.fields.clordid.get().value());
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_replace_rejected)
inline protocol::rejected_order_message to_ouch_replace_rejected(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(16));
    out.fields.clordid.set(order.replace.fields.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected)
inline protocol::rejected_order_message to_ouch_rejected(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(15));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_peg)
inline protocol::rejected_order_message to_ouch_rejected_peg(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(5));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_pegging)
inline protocol::rejected_order_message to_ouch_rejected_pegging(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(17));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_halted)
inline protocol::rejected_order_message to_ouch_rejected_halted(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(7));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_midpoint_post_only)
inline protocol::rejected_order_message to_ouch_rejected_midpoint_post_only(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(27));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_type)
inline protocol::rejected_order_message to_ouch_rejected_type(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(44));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_cross)
inline protocol::rejected_order_message to_ouch_rejected_cross(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(20));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_unreferenced)
inline protocol::rejected_order_message to_ouch_rejected_unreferenced(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(14));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_aggressive)
inline protocol::rejected_order_message to_ouch_rejected_aggressive(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(25));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_fat_finger)
inline protocol::rejected_order_message to_ouch_rejected_fat_finger(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(38));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_limit_protection)
inline protocol::rejected_order_message to_ouch_rejected_limit_protection(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(6));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_tick)
inline protocol::rejected_order_message to_ouch_rejected_tick(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(29));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
    return out;
}

// order_refused_message -> rejected_order_message  (NsmEquities.Ipc.Transforms.xml: ouch_rejected_no_midpoint)
inline protocol::rejected_order_message to_ouch_rejected_no_midpoint(const ipc_ns::order_refused_message& m, const Order& order) {
    (void)m;
    (void)order;
    protocol::rejected_order_message out{};
    out.fields.user_ref_num.set(static_cast<value_of<decltype(out.fields.user_ref_num)>>(order.reference));
    out.fields.rejected_order_reason.set(static_cast<value_of<decltype(out.fields.rejected_order_reason)>>(1));
    out.fields.clordid.set(order.entered.clordid.get().value());
    out.fields.timestamp.set(nanoseconds_since_midnight(m.timestamp.get().value(), new_york()));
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
        if (listing_ == 0 || listed_.size() < listing_) { early_.emplace_back(client, std::string(data, length)); return; }   // nothing is taken of a client before every instrument is heard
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

    // The engine's trade_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_message& m) {
        if (static_cast<char>(m.resting_display.get().value()) != 'N' && static_cast<char>(m.resting_improved.get().value()) != 'Y') if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end() && static_cast<char>((option(reinterpret_cast<const std::byte*>(found->second.options.data()), reinterpret_cast<const std::byte*>(found->second.options.data()) + found->second.options.size(), 4, 1)).value_or(0)) != 'R') respond(to_ouch_executed_resting(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_improved.get().value()) == 'Y' && static_cast<char>(m.resting_display.get().value()) != 'N') if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end() && static_cast<char>((option(reinterpret_cast<const std::byte*>(found->second.options.data()), reinterpret_cast<const std::byte*>(found->second.options.data()) + found->second.options.size(), 4, 1)).value_or(0)) != 'R') respond(to_ouch_executed_resting_improving(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_display.get().value()) != 'N') if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end() && static_cast<char>((option(reinterpret_cast<const std::byte*>(found->second.options.data()), reinterpret_cast<const std::byte*>(found->second.options.data()) + found->second.options.size(), 4, 1)).value_or(0)) == 'R') respond(to_ouch_executed_resting_retail(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_display.get().value()) == 'N' && static_cast<char>(m.resting_midpoint.get().value()) != 'Y' && static_cast<char>(m.resting_reserve.get().value()) != 'Y') if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_hidden(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_reserve.get().value()) == 'Y') if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_reserve(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_midpoint.get().value()) == 'Y') if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_midpoint(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_midpoint.get().value()) != 'Y') if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_aggressor(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.resting_midpoint.get().value()) == 'Y') if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) respond(to_ouch_executed_aggressor_midpoint(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (auto found = orders_.find(m.resting_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.resting_order_id.get().value(), m.quantity.get().value());
        if (auto found = orders_.find(m.aggressor_order_id.get().value()); found != orders_.end()) found->second.executed += m.quantity.get().value();
        fill(m.aggressor_order_id.get().value(), m.quantity.get().value());
    }

    // The engine's trade_broken_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::trade_broken_message& m) {
        if (const Order* found = traded(m.resting_order_id.get().value()); found != nullptr) respond(to_ouch_broken_resting(m, *found), echoed(found->options, { 28 }, { 28 }));
        if (const Order* found = traded(m.aggressor_order_id.get().value()); found != nullptr) respond(to_ouch_broken_aggressor(m, *found), echoed(found->options, { 28 }, { 28 }));
    }

    // The engine's order_rested_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_rested_message& m) {
        if (static_cast<char>(m.repriced.get().value()) == 'N' && static_cast<long long>(m.refreshed_from.get().value()) != 0) if (auto found = orders_.find(m.refreshed_from.get().value()); found != orders_.end()) respond(to_ouch_restated(m, found->second), stated(1, 8, static_cast<std::uint64_t>(m.order_id.get().value())) + stated(22, 4, static_cast<std::uint64_t>(m.quantity.get().value())) + echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.repriced.get().value()) == 'Y') if (auto found = orders_.find(m.refreshed_from.get().value()); found != orders_.end()) respond(to_ouch_priority_update(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (auto found = orders_.find(m.refreshed_from.get().value()); found != orders_.end()) { auto held = orders_.extract(found); held.key() = m.order_id.get().value(); held.mapped().id = held.key(); references_[Named{ held.mapped().channel, held.mapped().reference }] = held.key(); orders_.insert(std::move(held)); }
    }

    // The engine's cancel_pending_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::cancel_pending_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_cancel_pending(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
    }

    // The engine's reduce_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::reduce_refused_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && !(found->second.told & 1u)) { found->second.told |= 1u; respond(to_ouch_cancel_reject(m, found->second), echoed(found->second.options, { 28 }, { 28 })); }
    }

    // The engine's order_canceled_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_canceled_message& m) {
        if (static_cast<char>(m.prevented.get().value()) == 'Y') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_aiq_canceled(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.elimination_reason.get().value()) == 'N' && static_cast<char>(m.prevented.get().value()) != 'Y') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('M')) respond(to_ouch_canceled(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.elimination_reason.get().value()) == 'X') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_canceled_protected(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.elimination_reason.get().value()) == 'D') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_canceled_restricted(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.elimination_reason.get().value()) == 'Z') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_canceled_system(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.elimination_reason.get().value()) == 'S') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_canceled_supervisory(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        close(m.order_id.get().value());
    }

    // The engine's order_reduced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_reduced_message& m) {
        if (static_cast<char>(m.prevented.get().value()) == 'Y') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_aiq_reduced(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.prevented.get().value()) != 'Y') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<char>('X')) respond(to_ouch_reduced(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_eliminated_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_eliminated_message& m) {
        if (static_cast<char>(m.elimination_reason.get().value()) == 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_eliminated_halted(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.time_in_force.get().value()) == '3' && static_cast<char>(m.elimination_reason.get().value()) != 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_eliminated(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (!m.price.get().has_value() && static_cast<char>(m.time_in_force.get().value()) != '3' && static_cast<char>(m.elimination_reason.get().value()) != 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_eliminated_market(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.time_in_force.get().value()) == '0' && m.price.get().has_value() && static_cast<char>(m.elimination_reason.get().value()) != 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_expired(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.time_in_force.get().value()) == '5' && m.price.get().has_value() && static_cast<char>(m.elimination_reason.get().value()) != 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_expired_extended(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.time_in_force.get().value()) == '6' && m.price.get().has_value() && static_cast<char>(m.elimination_reason.get().value()) != 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_expired_timed(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        fill(m.order_id.get().value(), m.quantity.get().value());
    }

    // The engine's order_refused_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_refused_message& m) {
        if (static_cast<char>(m.refusal_reason.get().value()) == 'E') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) { respond(to_ouch_order_accepted_closed(found->second.request, found->second), echoed(found->second.options, { 2, 3, 4, 5, 13, 9, 10, 6, 12, 15, 16, 24, 29, 30, 28 }, { 28 })); close(m.order_id.get().value()); }
        if (static_cast<char>(m.refusal_reason.get().value()) == 'G') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) { respond(to_ouch_order_accepted_slid(found->second.request, found->second), echoed(found->second.options, { 2, 3, 4, 5, 13, 9, 10, 6, 12, 15, 16, 24, 29, 30, 28 }, { 28 })); close(m.order_id.get().value()); }
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending == static_cast<char>('U')) respond(to_ouch_replace_rejected(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'O') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'P') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_peg(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'W') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_pegging(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'H') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_halted(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'M') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_midpoint_post_only(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'T') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_type(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'C') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_cross(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'N') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_unreferenced(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'A') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_aggressive(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'F') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_fat_finger(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'L') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_limit_protection(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'I') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_tick(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        if (static_cast<char>(m.refusal_reason.get().value()) == 'Q') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end() && found->second.pending != static_cast<char>('U')) respond(to_ouch_rejected_no_midpoint(m, found->second), echoed(found->second.options, { 28 }, { 28 }));
        close(m.order_id.get().value());
    }

    // The engine's order_accepted_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_accepted_message& m) {
        if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) found->second.price = m.price.get().value_or(2147483647);
        if (static_cast<char>(m.order_state.get().value()) == 'L') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) respond(to_ouch_order_accepted(found->second.request, found->second), echoed(found->second.options, { 2, 3, 4, 5, 13, 9, 10, 11, 6, 7, 12, 15, 16, 17, 24, 25, 29, 30, 28 }, { 28 }));
        if (static_cast<char>(m.order_state.get().value()) == 'D') if (auto found = orders_.find(m.order_id.get().value()); found != orders_.end()) { respond(to_ouch_order_accepted_done(found->second.request, found->second), echoed(found->second.options, { 2, 3, 4, 5, 13, 9, 10, 11, 6, 7, 12, 15, 16, 17, 24, 25, 29, 30, 28 }, { 28 })); close(m.order_id.get().value()); }
    }

    // The engine's order_replaced_message: answered to the client owning each order it names.
    void on_event(const ipc_ns::order_replaced_message& m) {
        if (static_cast<char>(m.order_state.get().value()) == 'L') if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) respond(to_ouch_replaced(found->second.replace, found->second), echoed(found->second.options, { 2, 3, 5, 6, 12, 15, 16, 17, 29, 30, 28 }, { 28 }));
        if (static_cast<char>(m.order_state.get().value()) == 'D') if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) { respond(to_ouch_replaced_done(found->second.replace, found->second), echoed(found->second.options, { 2, 3, 5, 6, 12, 15, 16, 17, 29, 30, 28 }, { 28 })); close(m.replacement_id.get().value()); }
        if (auto found = orders_.find(m.replacement_id.get().value()); found != orders_.end()) found->second.remaining = m.open_quantity.get().value();
        if (m.order_id.get().value() != m.replacement_id.get().value()) close(m.order_id.get().value());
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
    struct Client {
        Gateway& gateway;
        std::size_t index;
        Send send;
        std::string firm{};   // the firm it was admitted under, none until it is
        std::string port{};   // the client it logged in as, whose port's self-match settings its orders read: none until it does
        soupbin::Session<Send, Client, sim::clock::Nanos> session;

        Client(Gateway& owner, std::size_t at, Send writer) : gateway(owner), index(at), send(std::move(writer)), session("NSMOUCH001", send, *this) {}

        std::optional<soupbin::status> login(auto username, auto password, auto requested, auto) {
            session.resume_from(gateway.told_.size() + 1);   // numbered from where the Account's stream is; a number asked for is resumed from by the session
            port = std::string(username);   // whose port's self-match settings its orders read
            const auto refused = gateway.login(username, password);
            if (!refused) firm = std::string(port_firm(username));   // the firm its port is tied to
            if (!refused && firm.empty()) firm = std::string(username);   // none declared: its username stands in for one
            return refused;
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
        if (packet.size() <= sizeof(protocol::client_packet_header)) return;
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        auto selector = protocol::unsequenced_data_packet::parse(bytes)->fields.unsequenced_message_type.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>('O'): {
                if (packet.size() < fixed_size<protocol::enter_order_message>()) return;
                const auto& m = *protocol::enter_order_message::parse(bytes);
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                if (auto& last = last_reference_[channel]; static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()) <= last) return;   // a retransmission
                else last = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                if (entry_state_.message_enter() == ::sim::gateway::entry_state::Refusal::Blocked) { respond(to_ouch_rejected_disabled(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!((static_cast<long long>(m.fields.quantity.get().value()) >= 1 && static_cast<long long>(m.fields.quantity.get().value()) <= 999999))) { respond(to_ouch_rejected_quantity(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!((static_cast<long long>(m.fields.price.get().value()) >= 0 && static_cast<long long>(m.fields.price.get().value()) <= 1999999900) || static_cast<long long>(m.fields.price.get().value()) == 2000000000 || static_cast<long long>(m.fields.price.get().value()) == 2147483647)) { respond(to_ouch_rejected_price(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!(true && static_cast<long long>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 3, 4)).value_or(0)) % 100 == 0)) { respond(to_ouch_rejected_min_qty(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!(true && static_cast<long long>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 5, 4)).value_or(0)) % 100 == 0)) { respond(to_ouch_rejected_max_floor(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!(static_cast<char>(m.fields.side.get().value()) == 'B' || static_cast<char>(m.fields.side.get().value()) == 'S' || static_cast<char>(m.fields.side.get().value()) == 'T' || static_cast<char>(m.fields.side.get().value()) == 'E')) { respond(to_ouch_rejected_side(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!((!(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).has_value() || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == '*' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'N' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'Y' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'D' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'O' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'W' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'R' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'y' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'd' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'o' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'w' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'r' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'Z' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'E' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'P' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'X' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == 'S' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == '0' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == '1' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == '2' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == '4' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 29, 1)).value_or(0)) == '5'))) { respond(to_ouch_rejected_aiq(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!(static_cast<char>(m.fields.display.get().value()) == 'Y' || static_cast<char>(m.fields.display.get().value()) == 'N' || static_cast<char>(m.fields.display.get().value()) == 'A')) { respond(to_ouch_rejected_display(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                if (!([this](std::string_view named) { while (!named.empty() && named.back() == ' ') named.remove_suffix(1); return listed_.contains(named); }(m.fields.symbol.get().value()))) { respond(to_ouch_rejected_symbol(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 })); return; }
                Order order{ numbered(), static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ };
                order.channel = channel;
                order.firm = clients_.at(client)->firm;
                order.port = clients_.at(client)->port;
                auto ipc = to_ouch_enter_order(m, order);
                order.remaining = ipc.quantity.get().value();
                order.entered = m.fields;
                order.options.assign(appendage(m, packet));
                std::memcpy(&order.request, packet.data(), std::min(packet.size(), sizeof order.request));   // as much of it as arrived
                orders_[order.id] = order;
                references_[Named{ order.channel, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'N', ipc);
                return;
            }
            case static_cast<decltype(selector)>('X'): {
                if (packet.size() < fixed_size<protocol::cancel_order_message>() - 2) return;   // its last 2 bytes may be left out
                const auto& m = *protocol::cancel_order_message::parse(bytes);
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                if (m.fields.quantity.get().value() == 0) {
                    const auto key = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                    const auto found = references_.find(Named{ channel, key });
                    if (found == references_.end()) return;
                    Order& order = orders_.at(found->second);
                    order.pending = static_cast<char>('X');
                    auto ipc = to_ouch_cancel_order(m, order);
                    detail_ipc::emit_framed(emit_, 'C', ipc);
                    return;
                }
                if (m.fields.quantity.get().value() != 0) {
                    const auto key = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                    const auto found = references_.find(Named{ channel, key });
                    if (found == references_.end()) return;
                    Order& order = orders_.at(found->second);
                    order.pending = static_cast<char>('X');
                    auto ipc = to_ouch_reduce_order(m, order);
                    detail_ipc::emit_framed(emit_, 'D', ipc);
                    return;
                }
                return;   // a message none of its requests takes
            }
            case static_cast<decltype(selector)>('M'): {
                if (packet.size() < fixed_size<protocol::modify_order_message>() - 2) return;   // its last 2 bytes may be left out
                const auto& m = *protocol::modify_order_message::parse(bytes);
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                const auto key = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                const auto found = references_.find(Named{ channel, key });
                if (found == references_.end()) return;
                Order& order = orders_.at(found->second);
                if (static_cast<char>(m.fields.side.get().value()) != static_cast<char>(order.entered.side.get().value()) && !((static_cast<char>(order.entered.side.get().value()) == 'S' && static_cast<char>(m.fields.side.get().value()) == 'T') || (static_cast<char>(order.entered.side.get().value()) == 'S' && static_cast<char>(m.fields.side.get().value()) == 'E') || (static_cast<char>(order.entered.side.get().value()) == 'T' && static_cast<char>(m.fields.side.get().value()) == 'S') || (static_cast<char>(order.entered.side.get().value()) == 'T' && static_cast<char>(m.fields.side.get().value()) == 'E') || (static_cast<char>(order.entered.side.get().value()) == 'E' && static_cast<char>(m.fields.side.get().value()) == 'S') || (static_cast<char>(order.entered.side.get().value()) == 'E' && static_cast<char>(m.fields.side.get().value()) == 'T'))) { respond(to_ouch_rejected_modify_side(m, order), echoed(appendage(m, packet), { 28 }, { 28 })); return; }   // a change of Entered.fields.side it does not allow: the order stands
                order.pending = static_cast<char>('M');
                order.entered.side.set(static_cast<value_of<decltype(order.entered.side)>>(static_cast<char>(m.fields.side.get().value())));   // Entered.fields.side as fields.side restates it
                order.options = merged(order.options, appendage(m, packet), {});   // its options laid over the order's
                auto ipc = to_ouch_modify_order(m, order);
                respond(to_ouch_modified(m, order), echoed(order.options, { 28, 25, 26 }, { 28 }));
                detail_ipc::emit_framed(emit_, 'D', ipc);
                return;
            }
            case static_cast<decltype(selector)>('U'): {
                if (packet.size() < fixed_size<protocol::replace_order_message>()) return;
                const auto& m = *protocol::replace_order_message::parse(bytes);
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                const auto key = static_cast<std::uint64_t>(m.fields.orig_user_ref_num.get().value());
                const auto found = references_.find(Named{ channel, key });
                if (found == references_.end()) return;
                if (static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()) <= last_reference_[channel]) return;   // a retransmission, or a number already used
                const Order& replaced = orders_.at(found->second);
                if (!((static_cast<long long>(m.fields.quantity.get().value()) >= 1 && static_cast<long long>(m.fields.quantity.get().value()) <= 999999))) {   // ouch_rejected_replace_quantity: its order is canceled as ouch_cancel_order cancels one, and the replace is answered by nothing else
                    Order& canceled = orders_.at(found->second);
                    canceled.pending = static_cast<char>('X');
                    auto ipc = to_ouch_cancel_order(protocol::cancel_order_message{}, canceled);
                    detail_ipc::emit_framed(emit_, 'C', ipc);
                    return;
                }
                if (!((!(option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 27, 1)).has_value() || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 27, 1)).value_or(0)) == 'B' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 27, 1)).value_or(0)) == 'S' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 27, 1)).value_or(0)) == 'T' || static_cast<char>((option(m.tail_begin(), m.tail_begin() + arrived(m, m.fields.appendage_length.get().value()), 27, 1)).value_or(0)) == 'E'))) {   // ouch_rejected_replace_side: its order is canceled as ouch_cancel_order cancels one, and the replace is answered by nothing else
                    Order& canceled = orders_.at(found->second);
                    canceled.pending = static_cast<char>('X');
                    auto ipc = to_ouch_cancel_order(protocol::cancel_order_message{}, canceled);
                    detail_ipc::emit_framed(emit_, 'C', ipc);
                    return;
                }
                if (!(static_cast<char>(m.fields.display.get().value()) == 'Y' || static_cast<char>(m.fields.display.get().value()) == 'N' || static_cast<char>(m.fields.display.get().value()) == 'A')) {   // ouch_rejected_replace_display: its order is canceled as ouch_cancel_order cancels one, and the replace is answered by nothing else
                    Order& canceled = orders_.at(found->second);
                    canceled.pending = static_cast<char>('X');
                    auto ipc = to_ouch_cancel_order(protocol::cancel_order_message{}, canceled);
                    detail_ipc::emit_framed(emit_, 'C', ipc);
                    return;
                }
                last_reference_[channel] = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                Order order = replaced;
                if (const auto given = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 27, 1)) order.entered.side.set(static_cast<value_of<decltype(order.entered.side)>>(static_cast<char>(static_cast<char>(*given))));   // Entered.fields.side as options.side restates it, where it is given
                order.entered.display.set(static_cast<value_of<decltype(order.entered.display)>>(static_cast<char>(m.fields.display.get().value())));   // Entered.fields.display as fields.display restates it
                order.id = numbered();
                order.reference = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                order.replaced_id = replaced.id;
                order.options = merged(replaced.options, appendage(m, packet), { 3, 5, 6, 12, 15, 16, 17, 13, 7, 9, 10, 11, 25, 26, 29, 30 });
                order.replaced_reference = replaced.reference;
                std::memcpy(&order.replace, packet.data(), std::min(packet.size(), sizeof order.replace));   // as much of it as arrived
                order.pending = static_cast<char>('U');
                auto ipc = to_ouch_replace_order(m, order);
                order.remaining = ipc.quantity.get().value();
                orders_[order.id] = order;
                references_[Named{ order.channel, order.reference }] = order.id;
                detail_ipc::emit_framed(emit_, 'M', ipc);
                return;
            }
            case static_cast<decltype(selector)>('C'): {
                if (packet.size() < fixed_size<protocol::mass_cancel_request_message>()) return;
                const auto& m = *protocol::mass_cancel_request_message::parse(bytes);
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                if (auto& last = last_reference_[channel]; static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()) <= last) return;   // a retransmission
                else last = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                respond(to_ouch_mass_canceled(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 27, 24, 28 }, { 28 }));
                std::vector<std::uint64_t> taken;   // found first: an order the engine answers at once may close as it is handed over
                for (const auto& [id, order] : orders_) if ((std::string_view(m.fields.symbol.get().value()).find_first_not_of(' ') == std::string_view::npos || std::string_view(m.fields.symbol.get().value()) == std::string_view(order.entered.symbol.get().value())) && (std::string_view(m.fields.firm.get().value()).find_first_not_of(' ') == std::string_view::npos || std::string_view(m.fields.firm.get().value()) == carried_text(order.options, 2, 4, order.firm)) && (!option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 27, 1) || static_cast<char>(*option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 27, 1)) == static_cast<char>(order.entered.side.get().value())) && (!option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 24, 2) || *option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 24, 2) == option(reinterpret_cast<const std::byte*>(order.options.data()), reinterpret_cast<const std::byte*>(order.options.data()) + order.options.size(), 24, 2).value_or(0))) taken.push_back(id);
                for (const auto id : taken) {
                    const auto held = orders_.find(id);
                    if (held == orders_.end()) continue;
                    held->second.pending = static_cast<char>('C');
                    auto ipc = to_ouch_mass_cancel(m, held->second);
                    detail_ipc::emit_framed(emit_, 'C', ipc);
                }
                return;
            }
            case static_cast<decltype(selector)>('D'): {
                if (packet.size() < fixed_size<protocol::disable_order_entry_request_message>()) return;
                const auto& m = *protocol::disable_order_entry_request_message::parse(bytes);
                (void)m;
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                if (auto& last = last_reference_[channel]; static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()) <= last) return;   // a retransmission
                else last = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                respond(to_ouch_disabled(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 }));
                entry_state_.message_blocks();   // it takes no new orders
                return;
            }
            case static_cast<decltype(selector)>('E'): {
                if (packet.size() < fixed_size<protocol::enable_order_entry_request_message>()) return;
                const auto& m = *protocol::enable_order_entry_request_message::parse(bytes);
                (void)m;
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                if (auto& last = last_reference_[channel]; static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()) <= last) return;   // a retransmission
                else last = static_cast<std::uint64_t>(m.fields.user_ref_num.get().value());
                respond(to_ouch_enabled(m, Order{ 0, static_cast<std::uint64_t>(m.fields.user_ref_num.get().value()), 0, account_ }), echoed(appendage(m, packet), { 28 }, { 28 }));
                entry_state_.message_unblocks();   // it takes new orders again
                return;
            }
            case static_cast<decltype(selector)>('Q'): {
                if (packet.size() < fixed_size<protocol::account_query_message>() - 2) return;   // its last 2 bytes may be left out
                const auto& m = *protocol::account_query_message::parse(bytes);
                (void)m;
                const std::uint64_t channel = option(m.tail_begin(), m.tail_begin() + appendage(m, packet).size(), 28, 1).value_or(0);   // the order flow channel it names, 0 where it names none
                respond(to_ouch_account_query(m, Order{ 0, last_reference_[channel] + 1, 0, account_ }), echoed((packet.size() >= fixed_size<protocol::account_query_message>() ? appendage(m, packet) : std::string_view{}), { 28 }, { 28 }));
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

    // A response with options in its appendage: written after its fixed part, as much as its
    // message has room for, and counted by its appendage's length and by its packet's.
    template <typename Response>
    void respond(Response response, std::string_view options) {
        const std::size_t size = std::min<std::size_t>(options.size(), Response::tail_capacity);
        std::memcpy(response.tail, options.data(), size);
        response.fields.appendage_length.set(static_cast<std::remove_cvref_t<decltype(response.fields.appendage_length.get().value())>>(size));
        response.header.packet_length.set(static_cast<std::remove_cvref_t<decltype(response.header.packet_length.get().value())>>(response.header.packet_length.get().value() + size));
        respond(response);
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
        references_.erase(Named{ found->second.channel, found->second.reference });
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
        const std::uint64_t id = next_id_;
        next_id_ += step_;
        return id;
    }

    Emit emit_;
    // Each fact of an instrument's listing the risk controls read, as the store said it.
    struct Known {
    };
    std::size_t listing_ = 0;   // how many instruments the venue's store lists, as each it says tells: none known before the first
    std::map<std::string, Known, std::less<>> listed_;   // every instrument heard, by what a request names it by
    std::vector<std::pair<std::size_t, std::string>> early_;   // what clients sent before every instrument was heard, in order
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::vector<std::string> told_;   // what the port's Account was told today, in order: its session's stream, numbered from 1
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::string, std::string, std::less<>> credentials_;
    std::size_t account_;   // the Account its port is bound to: the gateway's place among the venue's gateways
    // Does the Account take new orders, as Omi.Gateways.EntryState says? Its one instance, held here: the gateway serves one port, so no lookup is made on any message.
    ::sim::gateway::entry_state::Machine entry_state_{};
    std::map<std::uint64_t, std::uint64_t> last_reference_;   // the last reference a request of the Account admitted or replaced an order under, on each order flow channel
    // The states both ways reach, one writing: each kept by the one thread that owns this gateway and runs both ways, so none needs a lock or a fence.
    // Orders: in by Store, FindOrder, MarkOrder, SelectOrders; out by Respond; read In and Out, written In and Out.
    // Listing: in by Fields, RiskControls; out by Respond; read In, written Out.
    std::map<std::uint64_t, Order> orders_;
    std::map<std::uint64_t, Order> traded_;   // orders that traded and have closed, kept the day: a broken trade is told their owners
    using Named = std::pair<std::uint64_t, std::uint64_t>;   // what names an order: the order flow channel it was entered on, and its reference there
    std::map<Named, std::uint64_t> references_;   // each open order, by the channel and the reference the Account entered it under
    std::uint64_t next_id_;   // the number the next order admitted is given
    std::uint64_t step_;      // how many gateways number in turn
};

}
