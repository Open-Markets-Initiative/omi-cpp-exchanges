#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
#include "FixAcceptor.hpp"
#include "../../../run/Clock.hpp"
#include "../../../restart/Restart.hpp"
#include "../SoupBinClient.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnterOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ReplaceOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/MassCancelRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ReplacedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderExecutedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/BrokenTradeMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CanceledMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AiqCanceledMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/RejectedOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelRejectMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelPendingMessage.hpp"
#include "external/orders-ouch/v5.0/messages/session/SequencedDataPacket.hpp"
#include "external/orders-ouch/v5.0/types/AiqGroupId.hpp"
#include "external/orders-ouch/v5.0/types/AiqStrategy.hpp"
#include "external/orders-ouch/v5.0/types/CustomerType.hpp"
#include "external/orders-ouch/v5.0/types/DiscretionPegOffset.hpp"
#include "external/orders-ouch/v5.0/types/DiscretionPrice.hpp"
#include "external/orders-ouch/v5.0/types/DiscretionPriceType.hpp"
#include "external/orders-ouch/v5.0/types/ExpireTime.hpp"
#include "external/orders-ouch/v5.0/types/Firm.hpp"
#include "external/orders-ouch/v5.0/types/GroupId.hpp"
#include "external/orders-ouch/v5.0/types/HandleInst.hpp"
#include "external/orders-ouch/v5.0/types/LocateBroker.hpp"
#include "external/orders-ouch/v5.0/types/MaxFloor.hpp"
#include "external/orders-ouch/v5.0/types/MinQty.hpp"
#include "external/orders-ouch/v5.0/types/PegOffset.hpp"
#include "external/orders-ouch/v5.0/types/PostOnly.hpp"
#include "external/orders-ouch/v5.0/types/PriceType.hpp"
#include "external/orders-ouch/v5.0/types/RandomReserves.hpp"
#include "external/orders-ouch/v5.0/types/SharesLocated.hpp"
#include "external/orders-ouch/v5.0/types/Side.hpp"
#include "external/orders-ouch/v5.0/types/TradeNow.hpp"
#include "external/orders-ouch/v5.0/types/UserRefIdx.hpp"

namespace sim::orderentry::fix {

namespace protocol = ::nsmequities::order_entry;
namespace target = ::nasdaq::nsmequities::orders::ouch::v5_0;
namespace carrier = ::sim::orderentry::soupbin;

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

// The tags the router reads and writes, as Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 numbers them.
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
    static constexpr std::uint32_t Rule80A = 47;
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

// A request on an order the target has not answered: which it is, its text, the reference it was sent
// under, and whether that is the order's own once it is answered.
struct Ask {
    std::string_view name;
    std::string text;
    std::string reference;
    bool renames = false;
    bool waits = false;   // has its client been told it waits?
};

// A request held until the target has answered the replace entering the order it names.
struct Held {
    std::string type;
    std::string text;
};

// A replace on its way to the target: the order it enters, and its text.
struct Replacing {
    std::uint64_t id = 0;
    std::string text;
};

// An order the router entered at its target: the reference it gave it there, the number the target gave it,
// its client's own reference, and how it stands as the target's answers leave it. Kept once it has ended.
struct Order {
    struct Fill { std::uint64_t report = 0; std::int64_t time = 0; std::uint64_t shares = 0; std::int64_t price = 0; };   // a fill told of it: the report it was told in, when, its shares and price
    std::uint64_t id = 0;
    std::uint64_t number = 0;   // 0 until the target has given it one
    std::string reference;
    std::size_t client = 0;
    std::uint64_t quantity = 0;   // its whole size, its executions included
    std::uint64_t remaining = 0;
    std::uint64_t executed = 0;
    std::uint64_t executed_value = 0;   // each execution's price times its shares, summed
    std::optional<std::int64_t> price;   // none for a market order
    char status = 0;   // FIX's OrdStatus once it has ended, 0 while it stands or is being entered
    std::string requested;   // the reference of the latest request naming it
    std::uint64_t replaced_id = 0;   // the order it replaces, until the target has answered the replace
    std::string replaced_reference;
    std::map<std::uint64_t, Fill> fills;   // by the target's number for the match
    Fill busted;   // the fill a broken match is told of
    std::deque<Ask> asks;   // what the target has not answered, the oldest first
    std::vector<Held> held;   // what waits for the replace entering it
    std::vector<Replacing> replacing;   // the replaces asked of it, until it has ended
    std::string entered_symbol;
    std::string entered_side;
    std::string entered_ord_type;
    std::string entered_price;
    std::string entered_time_in_force;
    std::string entered_display_inst;
    std::string entered_exec_inst;
    std::string entered_max_floor;
    std::string entered_min_qty;
    std::string entered_aiqstrategy;
    std::string entered_aiqgroup_id;
};

// What a size counting an order's executions leaves open of it.
[[maybe_unused]] inline std::uint64_t liable(std::uint64_t size, const Order& order) {
    return size > order.executed ? size - order.executed : 0;
}

// An option of a request's appendage, written only once set: a length byte counting what follows, its tag, its value.
template <typename Field>
struct Option {
    std::optional<Field> stated;
    void set(auto value) { stated.emplace(); stated->set(value); }
    auto get() const { return stated.value_or(Field{}).get(); }
    void append(std::string& options, const std::uint8_t tag) const {
        if (!stated) { return; }
        options.push_back(static_cast<char>(1 + sizeof(Field)));
        options.push_back(static_cast<char>(tag));
        options.append(reinterpret_cast<const char*>(&*stated), sizeof(Field));
    }
};

struct asked_enter_order_message : target::enter_order_message::fields_type {
    using Message = target::enter_order_message;
    Option<target::firm> firm;
    Option<target::min_qty> min_qty;
    Option<target::customer_type> customer_type;
    Option<target::max_floor> max_floor;
    Option<target::price_type> price_type;
    Option<target::peg_offset> peg_offset;
    Option<target::discretion_price> discretion_price;
    Option<target::discretion_price_type> discretion_price_type;
    Option<target::discretion_peg_offset> discretion_peg_offset;
    Option<target::post_only> post_only;
    Option<target::random_reserves> random_reserves;
    Option<target::expire_time> expire_time;
    Option<target::trade_now> trade_now;
    Option<target::handle_inst> handle_inst;
    Option<target::group_id> group_id;
    Option<target::shares_located> shares_located;
    Option<target::locate_broker> locate_broker;
    Option<target::user_ref_idx> user_ref_idx;
    Option<target::aiq_strategy> aiq_strategy;
    Option<target::aiq_group_id> aiq_group_id;
    std::string options() const {
        std::string written;
        firm.append(written, 2);
        min_qty.append(written, 3);
        customer_type.append(written, 4);
        max_floor.append(written, 5);
        price_type.append(written, 6);
        peg_offset.append(written, 7);
        discretion_price.append(written, 9);
        discretion_price_type.append(written, 10);
        discretion_peg_offset.append(written, 11);
        post_only.append(written, 12);
        random_reserves.append(written, 13);
        expire_time.append(written, 15);
        trade_now.append(written, 16);
        handle_inst.append(written, 17);
        group_id.append(written, 24);
        shares_located.append(written, 25);
        locate_broker.append(written, 26);
        user_ref_idx.append(written, 28);
        aiq_strategy.append(written, 29);
        aiq_group_id.append(written, 30);
        return written;
    }

};

struct asked_cancel_order_message : target::cancel_order_message::fields_type {
    using Message = target::cancel_order_message;
    Option<target::user_ref_idx> user_ref_idx;
    std::string options() const {
        std::string written;
        user_ref_idx.append(written, 28);
        return written;
    }

};

struct asked_replace_order_message : target::replace_order_message::fields_type {
    using Message = target::replace_order_message;
    Option<target::min_qty> min_qty;
    Option<target::max_floor> max_floor;
    Option<target::price_type> price_type;
    Option<target::post_only> post_only;
    Option<target::expire_time> expire_time;
    Option<target::trade_now> trade_now;
    Option<target::handle_inst> handle_inst;
    Option<target::random_reserves> random_reserves;
    Option<target::peg_offset> peg_offset;
    Option<target::discretion_price> discretion_price;
    Option<target::discretion_price_type> discretion_price_type;
    Option<target::discretion_peg_offset> discretion_peg_offset;
    Option<target::shares_located> shares_located;
    Option<target::locate_broker> locate_broker;
    Option<target::user_ref_idx> user_ref_idx;
    Option<target::side> side;
    Option<target::aiq_strategy> aiq_strategy;
    Option<target::aiq_group_id> aiq_group_id;
    std::string options() const {
        std::string written;
        min_qty.append(written, 3);
        max_floor.append(written, 5);
        price_type.append(written, 6);
        post_only.append(written, 12);
        expire_time.append(written, 15);
        trade_now.append(written, 16);
        handle_inst.append(written, 17);
        random_reserves.append(written, 13);
        peg_offset.append(written, 7);
        discretion_price.append(written, 9);
        discretion_price_type.append(written, 10);
        discretion_peg_offset.append(written, 11);
        shares_located.append(written, 25);
        locate_broker.append(written, 26);
        user_ref_idx.append(written, 28);
        side.append(written, 27);
        aiq_strategy.append(written, 29);
        aiq_group_id.append(written, 30);
        return written;
    }

};

struct asked_mass_cancel_request_message : target::mass_cancel_request_message::fields_type {
    using Message = target::mass_cancel_request_message;
    Option<target::side> side;
    Option<target::group_id> group_id;
    Option<target::user_ref_idx> user_ref_idx;
    std::string options() const {
        std::string written;
        side.append(written, 27);
        group_id.append(written, 24);
        user_ref_idx.append(written, 28);
        return written;
    }

};

struct asked_disable_order_entry_request_message : target::disable_order_entry_request_message::fields_type {
    using Message = target::disable_order_entry_request_message;
    Option<target::user_ref_idx> user_ref_idx;
    std::string options() const {
        std::string written;
        user_ref_idx.append(written, 28);
        return written;
    }

};

struct asked_enable_order_entry_request_message : target::enable_order_entry_request_message::fields_type {
    using Message = target::enable_order_entry_request_message;
    Option<target::user_ref_idx> user_ref_idx;
    std::string options() const {
        std::string written;
        user_ref_idx.append(written, 28);
        return written;
    }

};

struct heard_order_accepted_message : target::order_accepted_message::fields_type {
    Option<target::post_only> post_only;
};
struct heard_replaced_message : target::replaced_message::fields_type {};
struct heard_order_executed_message : target::order_executed_message::fields_type {};
struct heard_broken_trade_message : target::broken_trade_message::fields_type {};
struct heard_canceled_message : target::canceled_message::fields_type {};
struct heard_aiq_canceled_message : target::aiq_canceled_message::fields_type {};
struct heard_rejected_order_message : target::rejected_order_message::fields_type {};
struct heard_cancel_reject_message : target::cancel_reject_message::fields_type {};
struct heard_cancel_pending_message : target::cancel_pending_message::fields_type {};

// NewOrderSingle -> enter_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_new_order)
inline asked_enter_order_message to_fix_new_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_enter_order_message out{};
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.price.set(static_cast<value_of<decltype(out.price)>>(2147483647));
    out.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.inter_market_sweep_eligibility)>>('N'));
    out.clordid.set(protocol::field(m, Tag::ClOrdID));
    out.symbol.set(protocol::field(m, Tag::Symbol));
    out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'T'; case '6': return 'E'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0)));
    if (!protocol::field(m, Tag::Price).empty()) out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 4)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](char value) { switch (value) { case '1': return '5'; case 'A': return '5'; case '2': return '0'; case '7': return '0'; case '\0': return '0'; default: return value; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case '2': return 'O'; case '7': return 'C'; case 'E': return 'A'; case '\0': return 'N'; default: return 'N'; } }(protocol::field_char(m, Tag::TimeInForce))));
    if (const std::string_view listed = protocol::field(m, Tag::CrossTradeFlag); listed == "O" || listed == "C" || listed == "E" || listed == "A") out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case 'O': return 'O'; case 'C': return 'C'; case 'E': return 'E'; case 'A': return 'A'; default: return value; } }(protocol::field_char(m, Tag::CrossTradeFlag))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "B") out.cross_type.set(static_cast<value_of<decltype(out.cross_type)>>([](char value) { switch (value) { case 'B': return 'E'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    out.capacity.set(static_cast<value_of<decltype(out.capacity)>>([](char value) { switch (value) { case 'A': return 'A'; case 'P': return 'P'; case 'R': return 'R'; case '\0': return 'A'; default: return 'O'; } }(protocol::field_char(m, Tag::Rule80A))));
    out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case 'A': return 'A'; case 'N': return 'N'; case 'L': return 'A'; case 'M': return 'N'; case 'm': return 'N'; case 'n': return 'N'; case 'W': return 'N'; case 'B': return 'N'; case '\0': return 'Y'; default: return 'Y'; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "P" || listed == "L" || listed == "W") out.post_only.set(static_cast<value_of<decltype(out.post_only)>>([](char value) { switch (value) { case 'P': return 'P'; case 'L': return 'P'; case 'W': return 'P'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "I" || listed == "B") out.handle_inst.set(static_cast<value_of<decltype(out.handle_inst)>>([](char value) { switch (value) { case 'I': return 'I'; case 'B': return 'B'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (!protocol::field(m, Tag::MinQty).empty()) out.min_qty.set(static_cast<value_of<decltype(out.min_qty)>>(protocol::field_scaled(m, Tag::MinQty, 0)));
    if (!protocol::field(m, Tag::ClientID).empty()) out.firm.set(protocol::field(m, Tag::ClientID));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"MNPQR"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.price_type.set(static_cast<value_of<decltype(out.price_type)>>([](char value) { switch (value) { case 'M': return 'M'; case 'N': return 'L'; case 'P': return 'P'; case 'Q': return 'Q'; case 'R': return 'R'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "M" || listed == "m" || listed == "W" || listed == "B") out.price_type.set(static_cast<value_of<decltype(out.price_type)>>([](char value) { switch (value) { case 'M': return 'M'; case 'm': return 'M'; case 'W': return 'M'; case 'B': return 'M'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (!protocol::field(m, Tag::PegDifference).empty()) out.peg_offset.set(static_cast<value_of<decltype(out.peg_offset)>>(protocol::field_scaled(m, Tag::PegDifference, 4)));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"Bb"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'B': return 'Y'; case 'b': return 'N'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "m" || listed == "n") out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'm': return 'Y'; case 'n': return 'Y'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (!protocol::field(m, Tag::MaxFloor).empty()) out.max_floor.set(static_cast<value_of<decltype(out.max_floor)>>(protocol::field_scaled(m, Tag::MaxFloor, 0)));
    if (!protocol::field(m, Tag::DisplayRange).empty()) out.random_reserves.set(static_cast<value_of<decltype(out.random_reserves)>>(protocol::field_scaled(m, Tag::DisplayRange, 0)));
    if (!protocol::field(m, Tag::AIQStrategy).empty()) out.aiq_strategy.set(static_cast<value_of<decltype(out.aiq_strategy)>>(protocol::field_char(m, Tag::AIQStrategy)));
    if (!protocol::field(m, Tag::AIQGroupID).empty()) out.aiq_group_id.set(protocol::field(m, Tag::AIQGroupID));
    if (!protocol::field(m, Tag::GroupId).empty()) out.group_id.set(static_cast<value_of<decltype(out.group_id)>>(protocol::field_scaled(m, Tag::GroupId, 0)));
    if (!protocol::field(m, Tag::ExpireTime).empty()) out.expire_time.set(static_cast<value_of<decltype(out.expire_time)>>(seconds_until(utc_nanos(protocol::field(m, Tag::ExpireTime)))));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"f"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.inter_market_sweep_eligibility)>>([](char value) { switch (value) { case 'f': return 'Y'; default: return value; } }(token)));
    return out;
}

// OrderCancelReplaceRequest -> cancel_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_lowered)
inline asked_cancel_order_message to_fix_replace_lowered(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_cancel_order_message out{};
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0)));
    return out;
}

// OrderCancelRequest -> cancel_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_order)
inline asked_cancel_order_message to_fix_cancel_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_cancel_order_message out{};
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(0));
    return out;
}

// OrderCancelReplaceRequest -> replace_order_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_order)
inline asked_replace_order_message to_fix_replace_order(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_replace_order_message out{};
    out.orig_user_ref_num.set(static_cast<value_of<decltype(out.orig_user_ref_num)>>(order.replaced_id));
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.price.set(static_cast<value_of<decltype(out.price)>>(2147483647));
    out.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.inter_market_sweep_eligibility)>>('N'));
    out.clordid.set(protocol::field(m, Tag::ClOrdID));
    out.quantity.set(static_cast<value_of<decltype(out.quantity)>>(protocol::field_scaled(m, Tag::OrderQty, 0)));
    if (!protocol::field(m, Tag::Price).empty()) out.price.set(static_cast<value_of<decltype(out.price)>>(protocol::field_scaled(m, Tag::Price, 4)));
    out.time_in_force.set(static_cast<value_of<decltype(out.time_in_force)>>([](char value) { switch (value) { case '1': return '5'; case 'A': return '5'; case '2': return '0'; case '7': return '0'; case '\0': return '0'; default: return value; } }(protocol::field_char(m, Tag::TimeInForce))));
    out.display.set(static_cast<value_of<decltype(out.display)>>([](char value) { switch (value) { case 'A': return 'A'; case 'N': return 'N'; case 'L': return 'A'; case 'M': return 'N'; case 'm': return 'N'; case 'n': return 'N'; case 'W': return 'N'; case 'B': return 'N'; case '\0': return 'Y'; default: return 'Y'; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "P" || listed == "L" || listed == "W") out.post_only.set(static_cast<value_of<decltype(out.post_only)>>([](char value) { switch (value) { case 'P': return 'P'; case 'L': return 'P'; case 'W': return 'P'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "I" || listed == "B") out.handle_inst.set(static_cast<value_of<decltype(out.handle_inst)>>([](char value) { switch (value) { case 'I': return 'I'; case 'B': return 'B'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (!protocol::field(m, Tag::MinQty).empty()) out.min_qty.set(static_cast<value_of<decltype(out.min_qty)>>(protocol::field_scaled(m, Tag::MinQty, 0)));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"MNPQR"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.price_type.set(static_cast<value_of<decltype(out.price_type)>>([](char value) { switch (value) { case 'M': return 'M'; case 'N': return 'L'; case 'P': return 'P'; case 'Q': return 'Q'; case 'R': return 'R'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "M" || listed == "m" || listed == "W" || listed == "B") out.price_type.set(static_cast<value_of<decltype(out.price_type)>>([](char value) { switch (value) { case 'M': return 'M'; case 'm': return 'M'; case 'W': return 'M'; case 'B': return 'M'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"Bb"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'B': return 'Y'; case 'b': return 'N'; default: return value; } }(token)));
    if (const std::string_view listed = protocol::field(m, Tag::DisplayInst); listed == "m" || listed == "n") out.trade_now.set(static_cast<value_of<decltype(out.trade_now)>>([](char value) { switch (value) { case 'm': return 'Y'; case 'n': return 'Y'; default: return value; } }(protocol::field_char(m, Tag::DisplayInst))));
    if (!protocol::field(m, Tag::MaxFloor).empty()) out.max_floor.set(static_cast<value_of<decltype(out.max_floor)>>(protocol::field_scaled(m, Tag::MaxFloor, 0)));
    if (!protocol::field(m, Tag::AIQStrategy).empty()) out.aiq_strategy.set(static_cast<value_of<decltype(out.aiq_strategy)>>(protocol::field_char(m, Tag::AIQStrategy)));
    if (!protocol::field(m, Tag::AIQGroupID).empty()) out.aiq_group_id.set(protocol::field(m, Tag::AIQGroupID));
    if (const char token = [](std::string_view text) { for (std::size_t at = 0; at < text.size();) { const std::size_t end = std::min(text.find(' ', at), text.size()); if (end == at + 1 && std::string_view{"f"}.find(text[at]) != std::string_view::npos) return text[at]; at = end + 1; } return '\0'; }(protocol::field(m, Tag::ExecInst)); token != '\0') out.inter_market_sweep_eligibility.set(static_cast<value_of<decltype(out.inter_market_sweep_eligibility)>>([](char value) { switch (value) { case 'f': return 'Y'; default: return value; } }(token)));
    return out;
}

// OrderPurgeRequest -> mass_cancel_request_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_purge_orders)
inline asked_mass_cancel_request_message to_fix_purge_orders(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_mass_cancel_request_message out{};
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.firm.set(protocol::field(m, Tag::ClientID));
    if (!protocol::field(m, Tag::Symbol).empty()) out.symbol.set(protocol::field(m, Tag::Symbol));
    if (const std::string_view listed = protocol::field(m, Tag::Side); listed == "1" || listed == "2" || listed == "5" || listed == "6") out.side.set(static_cast<value_of<decltype(out.side)>>([](char value) { switch (value) { case '1': return 'B'; case '2': return 'S'; case '5': return 'T'; case '6': return 'E'; default: return value; } }(protocol::field_char(m, Tag::Side))));
    if (!protocol::field(m, Tag::GroupId).empty()) out.group_id.set(static_cast<value_of<decltype(out.group_id)>>(protocol::field_scaled(m, Tag::GroupId, 0)));
    return out;
}

// OrderPurgeRequest -> disable_order_entry_request_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_disable_orders)
inline asked_disable_order_entry_request_message to_fix_disable_orders(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_disable_order_entry_request_message out{};
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.firm.set(protocol::field(m, Tag::ClientID));
    return out;
}

// OrderPurgeRequest -> enable_order_entry_request_message  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_enable_orders)
inline asked_enable_order_entry_request_message to_fix_enable_orders(std::string_view m, const Order& order) {
    (void)m;
    (void)order;
    asked_enable_order_entry_request_message out{};
    out.user_ref_num.set(static_cast<value_of<decltype(out.user_ref_num)>>(order.id));
    out.firm.set(protocol::field(m, Tag::ClientID));
    return out;
}

// order_accepted_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_new)
inline void to_fix_order_new(protocol::Writer& out, const heard_order_accepted_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"0"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (!order.entered_price.empty()) { out.put(Tag::Price, std::string_view{order.entered_price}); }
    if (!order.entered_display_inst.empty()) { out.put(Tag::DisplayInst, std::string_view{order.entered_display_inst}); }
    if (!order.entered_time_in_force.empty()) { out.put(Tag::TimeInForce, std::string_view{order.entered_time_in_force}); }
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_time(Tag::TransactTime, now_ns);
}

// order_accepted_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_canceled_unfilled)
inline void to_fix_order_canceled_unfilled(protocol::Writer& out, const heard_order_accepted_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (!order.entered_price.empty()) { out.put(Tag::Price, std::string_view{order.entered_price}); }
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::Text, std::string_view{"I"});
}

// order_accepted_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_canceled_slid)
inline void to_fix_order_canceled_slid(protocol::Writer& out, const heard_order_accepted_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (!order.entered_price.empty()) { out.put(Tag::Price, std::string_view{order.entered_price}); }
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_time(Tag::TransactTime, now_ns);
}

// order_accepted_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected_closed)
inline void to_fix_order_rejected_closed(protocol::Writer& out, const heard_order_accepted_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (!order.entered_price.empty()) { out.put(Tag::Price, std::string_view{order.entered_price}); }
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrdRejReason, std::string_view{"0"});
}

// rejected_order_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_order_rejected)
inline void to_fix_order_rejected(protocol::Writer& out, const heard_rejected_order_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"8"});
    out.put(Tag::OrdStatus, std::string_view{"8"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (!order.entered_price.empty()) { out.put(Tag::Price, std::string_view{order.entered_price}); }
    out.put(Tag::OrdType, std::string_view{order.entered_ord_type});
    out.put_time(Tag::TransactTime, now_ns);
    if (const std::string_view said = [](std::int64_t value) -> std::string_view { switch (value) { case 1: return "0x0001"; case 2: return "0x0002"; case 3: return "0x0003"; case 4: return "0x0004"; case 5: return "0x0005"; case 6: return "0x0006"; case 7: return "0x0007"; case 8: return "0x0008"; case 9: return "0x0009"; case 10: return "0x000A"; case 11: return "0x000B"; case 12: return "0x000C"; case 13: return "0x000D"; case 14: return "0x000E"; case 15: return "0x000F"; case 16: return "0x0010"; case 17: return "0x0011"; case 18: return "0x0012"; case 19: return "0x0013"; case 20: return "0x0014"; case 21: return "0x0015"; case 22: return "0x0016"; case 23: return "0x0017"; case 24: return "0x0018"; case 25: return "0x0019"; case 26: return "0x001A"; case 27: return "0x001B"; case 28: return "0x001C"; case 29: return "0x001D"; case 30: return "0x001E"; case 31: return "0x001F"; case 32: return "0x0020"; case 33: return "0x0021"; case 34: return "0x0022"; case 35: return "0x0023"; case 36: return "0x0024"; case 37: return "0x0025"; case 38: return "0x0026"; case 39: return "0x0027"; case 40: return "0x0028"; case 41: return "0x0029"; case 42: return "0x002A"; case 43: return "0x002B"; case 44: return "0x002C"; case 45: return "0x002D"; case 46: return "0x002E"; case 47: return "0x002F"; case 48: return "0x0030"; case 49: return "0x0031"; case 50: return "0x0032"; case 51: return "0x0033"; case 64: return "0x0040"; default: return ""; } }(static_cast<std::int64_t>(m.rejected_order_reason.get().value())); !said.empty()) { out.put(Tag::ExtendedReasonCode, said); };
    out.put(Tag::OrdRejReason, [](std::int64_t value) -> std::string_view { switch (value) { case 19: return "3"; case 23: return "1"; case 48: return "3"; case 49: return "3"; default: return "0"; } }(static_cast<std::int64_t>(m.rejected_order_reason.get().value())));
    if (const std::string_view said = [](std::int64_t value) -> std::string_view { switch (value) { case 5: return "E"; case 9: return "I"; case 12: return "L"; case 13: return "K"; case 15: return "O"; case 19: return "Q"; case 23: return "S"; case 29: return "X"; case 33: return "r"; case 34: return "a"; case 35: return "b"; case 37: return "d"; case 38: return "e"; case 39: return "Y"; case 40: return "v"; case 41: return "u"; case 42: return "w"; case 43: return "o"; case 44: return "o"; case 45: return "o"; case 46: return "o"; case 47: return "o"; case 48: return "n"; case 49: return "p"; default: return ""; } }(static_cast<std::int64_t>(m.rejected_order_reason.get().value())); !said.empty()) { out.put(Tag::Text, said); };
}

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_quantity)
inline void to_fix_rejected_quantity(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_inav_peg)
inline void to_fix_rejected_inav_peg(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_side)
inline void to_fix_rejected_side(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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

// NewOrderSingle -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_rejected_type)
inline void to_fix_rejected_type(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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

// order_executed_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_filled)
inline void to_fix_filled(protocol::Writer& out, const heard_order_executed_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::OrdStatus, std::string_view{"2"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    if (const char said = static_cast<char>(m.liquidity_flag.get().value()); said != ' ' && said != '\0') { out.put(Tag::LiquidityFlag, said); };
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
}

// order_executed_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_partially_filled)
inline void to_fix_partially_filled(protocol::Writer& out, const heard_order_executed_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::OrdStatus, std::string_view{"1"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    if (const char said = static_cast<char>(m.liquidity_flag.get().value()); said != ' ' && said != '\0') { out.put(Tag::LiquidityFlag, said); };
    out.put(Tag::LastShares, static_cast<std::int64_t>(m.quantity.get().value()));
    out.put_scaled(Tag::LastPx, static_cast<std::int64_t>(m.price.get().value()), 4);
}

// broken_trade_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_trade_broken_filled)
inline void to_fix_trade_broken_filled(protocol::Writer& out, const heard_broken_trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"2"});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::LastShares, static_cast<std::int64_t>(order.busted.shares));
    out.put_scaled(Tag::LastPx, order.busted.price, 4);
}

// broken_trade_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_trade_broken_partially_filled)
inline void to_fix_trade_broken_partially_filled(protocol::Writer& out, const heard_broken_trade_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"1"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"1"});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ExecRefID, static_cast<std::int64_t>(order.busted.report));
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::LastShares, static_cast<std::int64_t>(order.busted.shares));
    out.put_scaled(Tag::LastPx, order.busted.price, 4);
}

// canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replaced_lowered)
inline void to_fix_replaced_lowered(protocol::Writer& out, const heard_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"5"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_canceled)
inline void to_fix_canceled(protocol::Writer& out, const heard_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::Text, std::string_view{"U"});
}

// canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_eliminated)
inline void to_fix_eliminated(protocol::Writer& out, const heard_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    if (const char said = static_cast<char>(m.cancel_order_reason.get().value()); said != ' ' && said != '\0') { out.put(Tag::Text, said); };
}

// aiq_canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_prevented)
inline void to_fix_prevented(protocol::Writer& out, const heard_aiq_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::Text, std::string_view{"Q"});
}

// aiq_canceled_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_restated)
inline void to_fix_restated(protocol::Writer& out, const heard_aiq_canceled_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"D"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.reference});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::LastShares, std::string_view{"0"});
    out.put(Tag::LastPx, std::string_view{"0"});
    out.put(Tag::ExecRestatementReason, std::string_view{"5"});
}

// cancel_pending_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_pending)
inline void to_fix_cancel_pending(protocol::Writer& out, const heard_cancel_pending_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"6"});
    out.put(Tag::OrdStatus, std::string_view{"6"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put_time(Tag::TransactTime, now_ns);
}

// replaced_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replaced)
inline void to_fix_replaced(protocol::Writer& out, const heard_replaced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"5"});
    out.put(Tag::OrdStatus, std::string_view{"0"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, static_cast<std::int64_t>(order.remaining));
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// replaced_message -> ExecutionReport  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replaced_dead)
inline void to_fix_replaced_dead(protocol::Writer& out, const heard_replaced_message& m, const Order& order, const std::int64_t now_ns, const std::uint64_t report) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ExecID, static_cast<std::int64_t>(report));
    out.put(Tag::ExecTransType, std::string_view{"0"});
    out.put(Tag::ExecBroker, std::string_view{"INET"});
    out.put(Tag::ExecType, std::string_view{"4"});
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::Symbol, std::string_view{order.entered_symbol});
    out.put(Tag::Side, std::string_view{order.entered_side});
    out.put(Tag::OrderQty, static_cast<std::int64_t>(order.quantity));
    out.put(Tag::LeavesQty, std::string_view{"0"});
    out.put(Tag::CumQty, static_cast<std::int64_t>(order.executed));
    out.put_scaled(Tag::AvgPx, order.executed == 0 ? std::int64_t{0} : static_cast<std::int64_t>(order.executed_value * 10000 / (order.executed)), 4 + 4);
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    if (order.price) { out.put_scaled(Tag::Price, *order.price, 4); }
    out.put_time(Tag::TransactTime, now_ns);
    out.put(Tag::OrigClOrdID, std::string_view{order.replaced_reference});
}

// rejected_order_message -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_refused)
inline void to_fix_replace_refused(protocol::Writer& out, const heard_rejected_order_message& m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    if (const std::string_view said = [](std::int64_t value) -> std::string_view { switch (value) { case 1: return "0x0001"; case 2: return "0x0002"; case 3: return "0x0003"; case 4: return "0x0004"; case 5: return "0x0005"; case 6: return "0x0006"; case 7: return "0x0007"; case 8: return "0x0008"; case 9: return "0x0009"; case 10: return "0x000A"; case 11: return "0x000B"; case 12: return "0x000C"; case 13: return "0x000D"; case 14: return "0x000E"; case 15: return "0x000F"; case 16: return "0x0010"; case 17: return "0x0011"; case 18: return "0x0012"; case 19: return "0x0013"; case 20: return "0x0014"; case 21: return "0x0015"; case 22: return "0x0016"; case 23: return "0x0017"; case 24: return "0x0018"; case 25: return "0x0019"; case 26: return "0x001A"; case 27: return "0x001B"; case 28: return "0x001C"; case 29: return "0x001D"; case 30: return "0x001E"; case 31: return "0x001F"; case 32: return "0x0020"; case 33: return "0x0021"; case 34: return "0x0022"; case 35: return "0x0023"; case 36: return "0x0024"; case 37: return "0x0025"; case 38: return "0x0026"; case 39: return "0x0027"; case 40: return "0x0028"; case 41: return "0x0029"; case 42: return "0x002A"; case 43: return "0x002B"; case 44: return "0x002C"; case 45: return "0x002D"; case 46: return "0x002E"; case 47: return "0x002F"; case 48: return "0x0030"; case 49: return "0x0031"; case 50: return "0x0032"; case 51: return "0x0033"; case 64: return "0x0040"; default: return ""; } }(static_cast<std::int64_t>(m.rejected_order_reason.get().value())); !said.empty()) { out.put(Tag::Text, said); };
}

// cancel_reject_message -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_lowered_refused)
inline void to_fix_replace_lowered_refused(protocol::Writer& out, const heard_cancel_reject_message& m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"0x0010"});
}

// cancel_reject_message -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_refused)
inline void to_fix_cancel_refused(protocol::Writer& out, const heard_cancel_reject_message& m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ClOrdID, std::string_view{order.requested});
    out.put(Tag::OrigClOrdID, std::string_view{order.reference});
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"1"});
    out.put(Tag::Text, std::string_view{"0x0010"});
}

// OrderCancelRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_cancel_too_late)
inline void to_fix_cancel_too_late(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, std::string_view{"4"});
    out.put(Tag::CxlRejReason, std::string_view{"0"});
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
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
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
    out.put(Tag::CxlRejResponseTo, std::string_view{"2"});
    out.put(Tag::Text, std::string_view{"I"});
}

// OrderCancelReplaceRequest -> OrderCancelReject  (Nasdaq.NsmEquities.Equities.Fix.Transforms.xml: fix_replace_rejected_inav_peg)
inline void to_fix_replace_rejected_inav_peg(protocol::Writer& out, std::string_view m, const Order& order, const std::int64_t now_ns) {
    (void)m;
    (void)order;
    (void)now_ns;
    out.put(Tag::OrderID, static_cast<std::int64_t>((order.number != 0 ? order.number : order.id)));
    out.put(Tag::ClOrdID, protocol::field(m, Tag::ClOrdID));
    out.put(Tag::OrigClOrdID, protocol::field(m, Tag::OrigClOrdID));
    out.put(Tag::OrdStatus, order.status != 0 ? order.status : order.executed > 0 ? '1' : '0');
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

// The order router: FIX clients in, Ouch orders out, each comp id's session one of its own at the target.
// `dial` opens a connection to the target for a comp id's session and returns what writes to it, nothing where
// it cannot; `hang` closes it. What the target sends on it is handed to answered, and lost says it has gone.
template <typename Clock = sim::clock::Nanos>
class Gateway {
public:
    using Send = std::function<void(const char*, std::size_t)>;
    using Dial = std::function<Send(std::size_t)>;
    using Hang = std::function<void(std::size_t)>;

    // One of the venue's order routers numbers its reports in an interleave of its own - the k-th of n routers k, k + n,
    // k + 2n ... - so no two of them give one number; a router on its own numbers from one.
    explicit Gateway(Dial dial, Hang hang, std::uint64_t first = 1, std::uint64_t step = 1, Clock clock = {}) : dial_(std::move(dial)), hang_(std::move(hang)), clock_(clock), next_report_(first), step_(step) {
        config_.comp_id = "INET";
    }

    void allow(std::string username, std::string password) { credentials_[std::move(username)] = std::move(password); }

    // A router keeping a journal of what it takes in: what it takes is written to `path` as it takes it, and what a
    // journal already there holds is first taken in again - each connection, each client's bytes, each end, each
    // login its target took and each answer it gave, the venue's clock reading the time each was first taken at - so
    // its orders, its clients' sessions, its reports' numbers and its orders' references are as they were. It is
    // called once the clients it admits are allowed and before any connects.
    void journal(const std::string& path) {
        inputs_.emplace(path);
        quiet_ = true;
        std::size_t again = 0;
        for (auto& input : inputs_->taken()) {
            sim::clock::again_at = input.at;
            ++again;
            if (input.kind == 'C' && connect([](const char*, std::size_t) {}) != input.connection) throw std::runtime_error("the router's journal " + path + " numbers a connection otherwise than the router does");
            if (input.kind == 'B') on_bytes(input.connection, input.bytes.data(), input.bytes.size());
            if (input.kind == 'D') disconnect(input.connection);
            if (input.kind == 'T') clients_.at(input.connection)->session.tick(input.at);
            if (input.kind == 'L') resumed(*clients_.at(input.connection), input.bytes);
            if (input.kind == 'A') told(*clients_.at(input.connection), input.bytes);
        }
        sim::clock::again_at = 0;
        quiet_ = false;
        while (!connections_.empty()) disconnect(connections_.begin()->first);   // those the stop left open: their sessions wait for their comp ids' next
        if (again > 0) std::printf("ROUTER took in again %zu inputs from %s\n", again, path.c_str());
    }

    // A new connection, writing through `send`; returns its number. Its first message says whose session it carries.
    std::size_t connect(Send send) {
        const auto connection = next_connection_++;
        const Took as_of(*this, 'C', connection, {});
        connections_.emplace(connection, Connection{ std::move(send), npos, {}, false });
        return connection;
    }

    // A connection that has gone. Its session waits for its comp id's next, and its own at the target goes with it,
    // so the target does what it does of a client that dropped.
    void disconnect(std::size_t connection) {
        const auto found = connections_.find(connection);
        if (found == connections_.end()) return;
        const Took as_of(*this, 'D', connection, {});
        if (found->second.client != npos) {
            auto& client = *clients_.at(found->second.client);
            client.connection = npos;
            client.session.dropped(clock_());
            hang_up(client);
        }
        connections_.erase(found);
    }

    void on_bytes(std::size_t connection, const char* data, std::size_t length) {
        const auto found = connections_.find(connection);
        if (found == connections_.end()) return;
        const Took as_of(*this, 'B', connection, std::string_view(data, length));
        auto& held = found->second;
        if (held.client != npos) {
            if (!clients_.at(held.client)->session.on_bytes(data, length, clock_())) held.foreign = true;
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
        client.session.reconnect(clock_());
        const std::string pending = std::move(held.pending);
        if (!client.session.on_bytes(pending.data(), pending.size(), clock_())) held.foreign = true;
    }

    // Is a connection over: not FIX at all, its session ended, or refused by the target? The transport closes it.
    bool ended(std::size_t connection) const {
        const auto found = connections_.find(connection);
        if (found == connections_.end() || found->second.foreign) return true;
        return found->second.client != npos && clients_.at(found->second.client)->session.ended();
    }

    // Bytes the target sent on a comp id's connection there.
    void answered(std::size_t at, const char* data, std::size_t length) {
        const auto found = clients_.find(at);
        if (found == clients_.end() || !found->second->link) return;
        found->second->link->on_bytes(data, length);
        flush(*found->second);   // what it asked before its login there
    }

    // A comp id's connection at the target has gone: dialled again as the time comes.
    void lost(std::size_t at) {
        const auto found = clients_.find(at);
        if (found != clients_.end()) drop(*found->second);
    }

    void tick() {
        const auto now = clock_();
        for (auto& held : clients_) {
            auto& client = *held.second;
            ticked(client, now);
            if (client.link) client.link->tick();
            else if (client.wanted && now >= client.again) link(client);
        }
    }

    std::size_t open_orders() const {
        std::size_t open = 0;
        for (const auto& held : orders_) { if (held.second.status == 0) ++open; }
        return open;
    }

private:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    struct Connection {
        Send send;
        std::size_t client;
        std::string pending;
        bool foreign;
    };

    // A request of a client's, as the target is sent it: the order it enters, or the one it names.
    struct Request {
        std::uint64_t id = 0;
        bool enters = false;
        std::string bytes;
    };

    // A comp id's session with the router, kept all day, and its session at the target while it is logged on.
    struct Client {
        using Link = carrier::Client<Send, Client, sim::clock::Nanos>;

        Gateway& gateway;
        std::size_t index;
        std::size_t connection = npos;
        Send send;
        protocol::Acceptor<Send, Client&> session;
        std::unique_ptr<Link> link;
        std::unique_ptr<Link> gone;   // the last, kept as a call of its own may be what ended it
        bool wanted = false;   // is it logged on, and so to be logged in at the target?
        std::uint64_t next = 0;   // the target's next message it has not heard, 0 before its first login
        std::int64_t again = 0;   // when to dial again
        std::string username;
        std::deque<Request> asked;   // what it asked that no answer has shown the target had, the oldest first
        std::size_t sent = 0;   // how many of them were sent on this connection there

        Client(Gateway& owner, std::size_t at)
            : gateway(owner), index(at), send([this](const char* data, std::size_t length) { gateway.write(connection, data, length); }),
              session(owner.config_, send, *this) {}

        bool login(std::string_view, std::string_view text, std::string& refusal) {
            if (!gateway.login(text)) { refusal = "credentials not recognised"; return false; }
            username = std::string(protocol::field(text, Tag::SenderCompID));
            wanted = true;
            gateway.link(*this);
            return true;
        }
        void message(std::string_view type, std::string_view text) { gateway.message(index, type, text); }
        void logout() {
            if (link && link->logged_in()) link->logout();
            gateway.hang_up(*this);
        }

        // its session at the target
        void accepted(std::string_view, std::uint64_t sequence) { gateway.resumed(*this, std::to_string(sequence)); }
        void rejected(auto) { gateway.refused(*this); }
        void message(std::string_view packet) { gateway.told(*this, packet); }
        void ended() { gateway.drop(*this); }
        void silent() { gateway.drop(*this); }
    };

    Client& taken(std::string_view comp_id) {
        if (const auto known = comp_ids_.find(comp_id); known != comp_ids_.end()) return *clients_.at(known->second);
        const auto client = next_client_++;
        comp_ids_.emplace(std::string(comp_id), client);
        return *clients_.emplace(client, std::make_unique<Client>(*this, client)).first->second;
    }

    void write(std::size_t connection, const char* data, std::size_t length) {
        if (ticking_) { ticked_.emplace_back(data, length); return; }
        if (const auto found = connections_.find(connection); found != connections_.end()) found->second.send(data, length);
    }

    bool login(std::string_view text) const {
        const auto found = credentials_.find(protocol::field(text, Tag::SenderCompID));
        return found != credentials_.end();
    }

    // Its session at the target, logged in under its own name and the password the venue gave it, from the message after the last it heard.
    void link(Client& client) {
        if (client.link) return;
        if (quiet_) return;
        client.again = clock_() + 1'000'000'000;
        client.sent = 0;
        Send send = dial_(client.index);
        if (!send) return;
        client.link = std::make_unique<typename Client::Link>(std::move(send), client);
        client.link->login(client.username, credentials_.find(client.username)->second, {}, client.next);
        flush(client);
    }

    // Its connection at the target let go; it is dialled again while the client is logged on.
    void drop(Client& client) {
        if (!client.link) return;
        client.gone = std::move(client.link);
        client.again = clock_() + 1'000'000'000;
        hang_(client.index);
    }

    void hang_up(Client& client) {
        client.wanted = false;
        drop(client);
    }

    // The target does not know the client: its connection here is over too.
    void refused(Client& client) {
        if (const auto found = connections_.find(client.connection); found != connections_.end()) found->second.foreign = true;
        hang_up(client);
    }

    // The target has taken a client's login: the number of the next message it will send it.
    void resumed(Client& client, std::string_view sequence) {
        const Took as_of(*this, 'L', client.index, sequence);
        std::from_chars(sequence.data(), sequence.data() + sequence.size(), client.next);
    }

    // A message of the target's to a client's session there, the next after it counted: one login there asks for none twice.
    void told(Client& client, std::string_view packet) {
        const Took as_of(*this, 'A', client.index, packet);
        ++client.next;
        answer(client, packet);
    }

    // What a client asked and this connection at the target has not been sent, sent once it is logged in there.
    void flush(Client& client) {
        while (client.sent < client.asked.size() && client.link && client.link->logged_in()) {
            const std::string next = client.asked[client.sent++].bytes;
            client.link->unsequenced(next.data(), next.size());
        }
    }

    // An answer shows the target had the request it answers, and all asked before it: none of them is sent again.
    static void had(Client& client, const std::uint64_t id, const bool enters) {
        const auto answered = std::find_if(client.asked.begin(), client.asked.end(), [&](const Request& request) { return request.id == id && request.enters == enters; });
        if (answered == client.asked.end()) return;
        const auto count = static_cast<std::size_t>(answered - client.asked.begin()) + 1;
        client.asked.erase(client.asked.begin(), answered + 1);
        client.sent -= std::min(client.sent, count);
    }

    // A request as the target takes it: its fields, then the options stated.
    template <typename Asked>
    void ask(std::size_t at, const Asked& asked, const std::uint64_t id, const bool enters) {
        using Message = typename Asked::Message;
        Client& client = *clients_.at(at);
        const std::string options = asked.options();
        Message out{};
        out.fields = asked;
        out.fields.appendage_length.set(static_cast<value_of<decltype(out.fields.appendage_length)>>(options.size()));
        std::memcpy(out.tail, options.data(), std::min(options.size(), sizeof(out.tail)));
        constexpr std::size_t header = sizeof(target::client_packet_header);
        client.asked.push_back({ id, enters, std::string(reinterpret_cast<const char*>(&out) + header, sizeof(Message) - sizeof(out.tail) - header + options.size()) });
        flush(client);
    }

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

    // The order flow channel of a comp id's orders, one to each, so its answers are told from another's on its port.
    static std::uint64_t channel(std::size_t client) { return client + 1; }

    // A request's whole size and its price, as its order holds them.
    static std::uint64_t size_in(std::string_view m) { return static_cast<std::uint64_t>(protocol::field_scaled(m, Tag::OrderQty, 0)); }
    static std::optional<std::int64_t> price_in(std::string_view m) {
        if (protocol::field(m, Tag::Price).empty()) { return std::nullopt; }
        return static_cast<std::int64_t>(protocol::field_scaled(m, Tag::Price, 4));
    }

    // An input it takes: written to its journal, and the venue's clock held at the time written until it is
    // answered, so each message it makes carries the same time when its journal is taken in again. Not while
    // it takes its journal in again, whose clock reads each input's time already. An input reaches the system
    // before anything made of it is sent: a client's request before the target hears it, and the target's
    // answer before the client does.
    struct Took {
        Took(Gateway& router, char kind, std::size_t connection, std::string_view message) : before(sim::clock::again_at) {
            if (!router.inputs_ || router.quiet_) return;
            const auto at = sim::clock::now_nanos();
            router.inputs_->write(kind, at, connection, message.data(), message.size());
            router.inputs_->flush();
            sim::clock::again_at = at;
        }
        ~Took() { sim::clock::again_at = before; }
        Took(const Took&) = delete;
        Took& operator=(const Took&) = delete;

        std::int64_t before;
    };

    // A session's time: what it tells its client by it - a heartbeat, a test request, its logout - takes a number of the
    // session's, so it is written to the journal before its client is told it.
    void ticked(Client& client, const std::int64_t now) {
        ticking_ = true;
        client.session.tick(now);
        ticking_ = false;
        if (ticked_.empty()) return;
        if (inputs_ && !quiet_) {
            inputs_->write('T', now, client.index, nullptr, 0);
            inputs_->flush();
        }
        const std::vector<std::string> said = std::move(ticked_);
        ticked_.clear();
        for (const std::string& frame : said) { write(client.connection, frame.data(), frame.size()); }
    }

    // One application message from a client, recognised by its MsgType.
    void message(std::size_t client, std::string_view type, std::string_view m) {
        const auto now = clock_();
        if (type == "G") {   // one naming an order a replace is still entering waits for the answer to it
            const auto named = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID))));
            if (named != references_.end() && orders_.at(named->second).replaced_id != 0) { orders_.at(named->second).held.push_back({ std::string(type), std::string(m) }); return; }
        }
        if (type == "F") {   // one naming an order a replace is still entering waits for the answer to it
            const auto named = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID))));
            if (named != references_.end() && orders_.at(named->second).replaced_id != 0) { orders_.at(named->second).held.push_back({ std::string(type), std::string(m) }); return; }
        }

        if (type == "G" && [&] { const auto at = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID)))); if (at == references_.end()) { return false; } const auto held = orders_.find(at->second); if (held == orders_.end()) { return false; } const Order& order = held->second; if (order.replaced_id != 0) { return false; } const std::string_view text = protocol::field(m, Tag::OrderQty); std::uint64_t whole = 0; const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), whole); if (text.empty() || error != std::errc{} || end != text.data() + text.size() || whole >= order.quantity) { return false; } if (!protocol::field(m, Tag::Side).empty() && protocol::field(m, Tag::Side) != order.entered_side) { return false; } if (!protocol::field(m, Tag::OrdType).empty() && protocol::field(m, Tag::OrdType) != order.entered_ord_type) { return false; } if (!protocol::field(m, Tag::Price).empty() && protocol::field(m, Tag::Price) != order.entered_price) { return false; } if (!protocol::field(m, Tag::ExecInst).empty() && protocol::field(m, Tag::ExecInst) != order.entered_exec_inst) { return false; } if (!protocol::field(m, Tag::DisplayInst).empty() && protocol::field(m, Tag::DisplayInst) != order.entered_display_inst) { return false; } if (!protocol::field(m, Tag::TimeInForce).empty() && protocol::field(m, Tag::TimeInForce) != order.entered_time_in_force) { return false; } if (!protocol::field(m, Tag::MinQty).empty() && protocol::field(m, Tag::MinQty) != order.entered_min_qty) { return false; } if (!protocol::field(m, Tag::MaxFloor).empty() && protocol::field(m, Tag::MaxFloor) != order.entered_max_floor) { return false; } if (!protocol::field(m, Tag::AIQStrategy).empty() && protocol::field(m, Tag::AIQStrategy) != order.entered_aiqstrategy) { return false; } if (!protocol::field(m, Tag::AIQGroupID).empty() && protocol::field(m, Tag::AIQGroupID) != order.entered_aiqgroup_id) { return false; } return true; }()) {   // OrderCancelReplaceRequest: fix_replace_lowered
            const auto found = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID))));
            if (found == references_.end()) {   // an order its session never entered
                Order never{};
                never.reference = std::string(protocol::field(m, Tag::OrigClOrdID));
                respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_unknown(out, m, never, now); }, now);
                return;
            }
            Order& named = orders_.at(found->second);
            if (named.status != 0) { too_late(client, "OrderCancelReplaceRequest", m, named, now); return; }
            if (!(text_excludes(protocol::field(m, Tag::ExecInst), "I"))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_rejected_inav_peg(out, m, named, now); }, now); return; }   // fix_replace_rejected_inav_peg
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            references_[{ client, std::string(protocol::field(m, Tag::ClOrdID)) }] = named.id;
            named.asks.push_back({ "fix_replace_lowered", std::string(m), std::string(protocol::field(m, Tag::ClOrdID)), true });
            auto asked = to_fix_replace_lowered(m, named);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, named.id, false);
            return;
        }

        if (type == "D") {   // NewOrderSingle: fix_new_order
            if (!(!used_.contains({ client, std::string(protocol::field(m, Tag::ClOrdID)) }))) { return; }   // fix_duplicate_ignored: ignored, answered nothing
            Order order{};
            order.id = ++next_id_;
            order.reference = std::string(protocol::field(m, Tag::ClOrdID));
            order.requested = order.reference;
            order.client = client;
            order.quantity = size_in(m);
            order.remaining = order.quantity;
            order.price = price_in(m);
            order.entered_symbol = std::string(protocol::field(m, Tag::Symbol));
            order.entered_side = std::string(protocol::field(m, Tag::Side));
            order.entered_ord_type = std::string(protocol::field(m, Tag::OrdType));
            order.entered_price = std::string(protocol::field(m, Tag::Price));
            order.entered_time_in_force = std::string(protocol::field(m, Tag::TimeInForce));
            order.entered_display_inst = std::string(protocol::field(m, Tag::DisplayInst));
            order.entered_exec_inst = std::string(protocol::field(m, Tag::ExecInst));
            order.entered_max_floor = std::string(protocol::field(m, Tag::MaxFloor));
            order.entered_min_qty = std::string(protocol::field(m, Tag::MinQty));
            order.entered_aiqstrategy = std::string(protocol::field(m, Tag::AIQStrategy));
            order.entered_aiqgroup_id = std::string(protocol::field(m, Tag::AIQGroupID));
            if (!(number_in(protocol::field(m, Tag::OrderQty), 0, 4294967295))) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_quantity(out, m, order, now, reported()); }, now); return; }   // fix_rejected_quantity
            if (!(text_excludes(protocol::field(m, Tag::ExecInst), "I"))) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_inav_peg(out, m, order, now, reported()); }, now); return; }   // fix_rejected_inav_peg
            if (!(protocol::field(m, Tag::Side) == "1" || protocol::field(m, Tag::Side) == "2" || protocol::field(m, Tag::Side) == "5" || protocol::field(m, Tag::Side) == "6")) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_side(out, m, order, now, reported()); }, now); return; }   // fix_rejected_side
            if (!(protocol::field(m, Tag::OrdType) == "1" || protocol::field(m, Tag::OrdType) == "2")) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_type(out, m, order, now, reported()); }, now); return; }   // fix_rejected_type
            if (protocol::field(m, Tag::OrdType) == "2" && !(!protocol::field(m, Tag::Price).empty())) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_unpriced(out, m, order, now, reported()); }, now); return; }   // fix_rejected_unpriced
            if (!(number_in(protocol::field(m, Tag::Price), 0, 199999.99))) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_price(out, m, order, now, reported()); }, now); return; }   // fix_rejected_price
            if (protocol::field(m, Tag::TimeInForce) == "6" && !(by_today(protocol::field(m, Tag::ExpireTime)))) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_expire_later(out, m, order, now, reported()); }, now); return; }   // fix_rejected_expire_later
            if (protocol::field(m, Tag::Side) == "5" && !(protocol::field(m, Tag::LocateReqd) == "N")) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_locate_short(out, m, order, now, reported()); }, now); return; }   // fix_rejected_locate_short
            if (protocol::field(m, Tag::Side) == "6" && !(protocol::field(m, Tag::LocateReqd) == "N")) { respond(client, "8", [&](protocol::Writer& out) { to_fix_rejected_locate_exempt(out, m, order, now, reported()); }, now); return; }   // fix_rejected_locate_exempt
            used_.insert({ client, order.reference });
            references_[{ client, order.reference }] = order.id;
            orders_[order.id] = order;
            auto asked = to_fix_new_order(m, order);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, order.id, true);
            return;
        }

        if (type == "F") {   // OrderCancelRequest: fix_cancel_order
            const auto found = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID))));
            if (found == references_.end()) {   // an order its session never entered
                Order never{};
                never.reference = std::string(protocol::field(m, Tag::OrigClOrdID));
                respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_unknown(out, m, never, now); }, now);
                return;
            }
            Order& named = orders_.at(found->second);
            if (named.status != 0) { too_late(client, "OrderCancelRequest", m, named, now); return; }
            named.asks.push_back({ "fix_cancel_order", std::string(m), std::string(protocol::field(m, Tag::ClOrdID)), false });
            auto asked = to_fix_cancel_order(m, named);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, named.id, false);
            return;
        }

        if (type == "G") {   // OrderCancelReplaceRequest: fix_replace_order
            const auto found = references_.find(std::make_pair(client, std::string(protocol::field(m, Tag::OrigClOrdID))));
            if (found == references_.end()) {   // an order its session never entered
                Order never{};
                never.reference = std::string(protocol::field(m, Tag::OrigClOrdID));
                respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_unknown(out, m, never, now); }, now);
                return;
            }
            Order& named = orders_.at(found->second);
            if (named.status != 0) { too_late(client, "OrderCancelReplaceRequest", m, named, now); return; }
            if (protocol::field(m, Tag::Side) != named.entered_side) {   // names what it must match otherwise than the order was entered with
                respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_unmatched(out, m, named, now); }, now);
                return;
            }
            if (!(text_excludes(protocol::field(m, Tag::ExecInst), "I"))) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_rejected_inav_peg(out, m, named, now); }, now); return; }   // fix_replace_rejected_inav_peg
            used_.insert({ client, std::string(protocol::field(m, Tag::ClOrdID)) });
            std::string carried(m);   // the replace, with what it leaves out as the order was entered with it
            if (protocol::field(m, Tag::TimeInForce).empty() && !named.entered_time_in_force.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::TimeInForce))).append("=").append(named.entered_time_in_force).append("\x01");
            if (protocol::field(m, Tag::DisplayInst).empty() && !named.entered_display_inst.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::DisplayInst))).append("=").append(named.entered_display_inst).append("\x01");
            if (protocol::field(m, Tag::ExecInst).empty() && !named.entered_exec_inst.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::ExecInst))).append("=").append(named.entered_exec_inst).append("\x01");
            if (protocol::field(m, Tag::MaxFloor).empty() && !named.entered_max_floor.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::MaxFloor))).append("=").append(named.entered_max_floor).append("\x01");
            if (protocol::field(m, Tag::MinQty).empty() && !named.entered_min_qty.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::MinQty))).append("=").append(named.entered_min_qty).append("\x01");
            if (protocol::field(m, Tag::AIQStrategy).empty() && !named.entered_aiqstrategy.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::AIQStrategy))).append("=").append(named.entered_aiqstrategy).append("\x01");
            if (protocol::field(m, Tag::AIQGroupID).empty() && !named.entered_aiqgroup_id.empty()) carried.append(std::to_string(static_cast<std::uint32_t>(Tag::AIQGroupID))).append("=").append(named.entered_aiqgroup_id).append("\x01");
            Order order = named;
            order.id = ++next_id_;
            order.number = 0;
            order.reference = std::string(protocol::field(m, Tag::ClOrdID));
            order.requested = order.reference;
            order.replaced_id = named.id;
            order.replaced_reference = named.reference;
            order.quantity = size_in(m);
            order.remaining = liable(order.quantity, named);
            order.price = price_in(m);
            order.asks.clear();
            order.held.clear();
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::Symbol); !stated.empty()) order.entered_symbol = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::Side); !stated.empty()) order.entered_side = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::OrdType); !stated.empty()) order.entered_ord_type = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::Price); !stated.empty()) order.entered_price = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::TimeInForce); !stated.empty()) order.entered_time_in_force = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::DisplayInst); !stated.empty()) order.entered_display_inst = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::ExecInst); !stated.empty()) order.entered_exec_inst = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::MaxFloor); !stated.empty()) order.entered_max_floor = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::MinQty); !stated.empty()) order.entered_min_qty = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::AIQStrategy); !stated.empty()) order.entered_aiqstrategy = std::string(stated);
            if (const auto stated = protocol::field(std::string_view{ carried }, Tag::AIQGroupID); !stated.empty()) order.entered_aiqgroup_id = std::string(stated);
            order.replacing.clear();
            named.replacing.push_back({ order.id, std::string(m) });
            references_[{ client, order.reference }] = order.id;
            orders_[order.id] = order;
            m = carried;
            auto asked = to_fix_replace_order(m, order);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, order.id, true);
            return;
        }

        if (type == "PQ" && protocol::field(m, Tag::PurgeRequestType) == "1") {   // OrderPurgeRequest: fix_purge_orders
            Order order{};
            order.id = ++next_id_;
            order.client = client;
            auto asked = to_fix_purge_orders(m, order);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, order.id, true);
            respond(client, "PR", [&](protocol::Writer& out) { to_fix_purged(out, m, order, now); }, now);
            return;
        }

        if (type == "PQ" && protocol::field(m, Tag::PurgeRequestType) == "2") {   // OrderPurgeRequest: fix_disable_orders
            Order order{};
            order.id = ++next_id_;
            order.client = client;
            auto asked = to_fix_disable_orders(m, order);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, order.id, true);
            respond(client, "PR", [&](protocol::Writer& out) { to_fix_disabled(out, m, order, now); }, now);
            return;
        }

        if (type == "PQ" && protocol::field(m, Tag::PurgeRequestType) == "3") {   // OrderPurgeRequest: fix_enable_orders
            Order order{};
            order.id = ++next_id_;
            order.client = client;
            auto asked = to_fix_enable_orders(m, order);
            asked.user_ref_idx.set(static_cast<value_of<decltype(asked.user_ref_idx)>>(channel(client)));
            ask(client, asked, order.id, true);
            respond(client, "PR", [&](protocol::Writer& out) { to_fix_enabled(out, m, order, now); }, now);
            return;
        }

        // a message the order entry does not map
    }

    // A request on an order that has ended, or that the target had not answered as it ended: too late.
    void too_late(std::size_t client, std::string_view request, std::string_view m, const Order& order, const std::int64_t now) {
        if (request == "OrderCancelRequest") { respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_too_late(out, m, order, now); }, now); return; }
        if (request == "OrderCancelReplaceRequest") { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_too_late(out, m, order, now); }, now); return; }
    }

    // An order that has ended: what its client asked of it and the target never answered is answered now.
    void end(Order& order, const char status, const std::int64_t now) {
        order.status = status;
        const std::deque<Ask> asks = std::move(order.asks);
        order.asks.clear();
        for (const Ask& ask : asks) {
            if (ask.name == "fix_replace_lowered") too_late(order.client, "OrderCancelReplaceRequest", ask.text, order, now);
            if (ask.name == "fix_cancel_order") too_late(order.client, "OrderCancelRequest", ask.text, order, now);
        }
        const std::vector<Replacing> replacing = std::move(order.replacing);
        order.replacing.clear();
        for (const Replacing& replace : replacing) {   // one still on its way enters nothing: the order it names is done
            Order& entering = orders_.at(replace.id);
            if (entering.replaced_id != order.id) continue;
            entering.replaced_id = 0;
            entering.remaining = 0;
            entering.status = '8';
            too_late(order.client, "OrderCancelReplaceRequest", replace.text, order, now);
            retake(entering);
        }
    }

    // What waited for the replace entering an order, taken now that it is answered.
    void retake(Order& order) {
        const std::vector<Held> held = std::move(order.held);
        order.held.clear();
        for (const Held& waited : held) { message(order.client, waited.type, waited.text); }
    }

    // What a replacement takes of the order it replaces: what that executed while the replace was on its way included.
    static void carry_on(Order& order, const Order& replaced) {
        order.executed = replaced.executed;
        order.executed_value = replaced.executed_value;
        order.fills = replaced.fills;
    }

    // The oldest request on an order the target had not answered, answered now; none where its client asked nothing.
    static std::optional<Ask> oldest(Order& order) {
        if (order.asks.empty()) return std::nullopt;
        Ask ask = std::move(order.asks.front());
        order.asks.pop_front();
        return ask;
    }

    // An order whose request is answered: known from here by that request's reference, where it gives the order one.
    void known_by(Order& order, const std::optional<Ask>& asked) {
        if (!asked) return;
        order.requested = asked->reference;
        if (!asked->renames) return;
        references_.erase({ order.client, order.reference });
        order.replaced_reference = order.reference;
        order.reference = asked->reference;
        references_[{ order.client, order.reference }] = order.id;
    }

    // One message the target sent a client's session, recognised by its type; one of another channel is another session's on its port.
    void answer(Client& client, std::string_view packet) {
        const auto* bytes = reinterpret_cast<const std::byte*>(packet.data());
        if (packet.size() >= sizeof(target::order_accepted_message) - target::order_accepted_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('A')) {
            const auto& m = *target::order_accepted_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::order_accepted_message) - target::order_accepted_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard_order_accepted_message said{};
            static_cast<target::order_accepted_message::fields_type&>(said) = m.fields;
            if (const auto stated = option(m.tail_begin(), m.tail_begin() + counted, 12, 1)) said.post_only.set(static_cast<value_of<decltype(said.post_only)>>(*stated));
            heard(client.index, said);
            return;
        }
        if (packet.size() >= sizeof(target::replaced_message) - target::replaced_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('U')) {
            const auto& m = *target::replaced_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::replaced_message) - target::replaced_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_replaced_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::order_executed_message) - target::order_executed_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('E')) {
            const auto& m = *target::order_executed_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::order_executed_message) - target::order_executed_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_order_executed_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::broken_trade_message) - target::broken_trade_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('B')) {
            const auto& m = *target::broken_trade_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::broken_trade_message) - target::broken_trade_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_broken_trade_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::canceled_message) - target::canceled_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('C')) {
            const auto& m = *target::canceled_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::canceled_message) - target::canceled_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_canceled_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::aiq_canceled_message) - target::aiq_canceled_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('D')) {
            const auto& m = *target::aiq_canceled_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::aiq_canceled_message) - target::aiq_canceled_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_aiq_canceled_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::rejected_order_message) - target::rejected_order_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('J')) {
            const auto& m = *target::rejected_order_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::rejected_order_message) - target::rejected_order_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_rejected_order_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::cancel_reject_message) - target::cancel_reject_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('I')) {
            const auto& m = *target::cancel_reject_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::cancel_reject_message) - target::cancel_reject_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_cancel_reject_message{ m.fields });
            return;
        }
        if (packet.size() >= sizeof(target::cancel_pending_message) - target::cancel_pending_message::tail_capacity && static_cast<std::uint64_t>(target::sequenced_data_packet::parse(bytes)->fields.sequenced_message_type.get().value()) == static_cast<std::uint64_t>('P')) {
            const auto& m = *target::cancel_pending_message::parse(bytes);
            const std::size_t counted = std::min<std::size_t>(m.fields.appendage_length.get().value(), packet.size() - (sizeof(target::cancel_pending_message) - target::cancel_pending_message::tail_capacity));
            if (option(m.tail_begin(), m.tail_begin() + counted, 28, 1).value_or(0) != channel(client.index)) return;
            heard(client.index, heard_cancel_pending_message{ m.fields });
            return;
        }
    }

    // The target's order_accepted_message.
    void heard(const std::size_t client, const heard_order_accepted_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (static_cast<char>(m.order_state.get().value()) == 'D') {
            const std::optional<Ask> asked;
            const auto replaced = orders_.find(order.replaced_id);   // one entered dead as a replacement has replaced its order all the same
            order.replaced_id = 0;
            if (replaced != orders_.end()) carry_on(order, replaced->second);
            order.remaining = 0;
            order.status = '4';
            known_by(order, asked);
            if (static_cast<char>(m.order_state.get().value()) == 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_new(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.time_in_force.get().value()) == '3' && static_cast<char>(m.order_state.get().value()) != 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_canceled_unfilled(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.post_only.get().value()) == 'P' && static_cast<char>(m.order_state.get().value()) != 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_canceled_slid(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.order_state.get().value()) != 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_closed(out, m, order, now, reported()); }, now); }
            if (replaced != orders_.end()) end(replaced->second, '5', now);
            end(order, '4', now);
            retake(order);
            return;
        }
        if (true) {
            order.number = static_cast<std::uint64_t>(m.order_reference_number.get().value());
            if (static_cast<char>(m.order_state.get().value()) == 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_new(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.time_in_force.get().value()) == '3' && static_cast<char>(m.order_state.get().value()) != 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_canceled_unfilled(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.post_only.get().value()) == 'P' && static_cast<char>(m.order_state.get().value()) != 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_canceled_slid(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.order_state.get().value()) != 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_rejected_closed(out, m, order, now, reported()); }, now); }
            return;
        }
    }

    // The target's replaced_message.
    void heard(const std::size_t client, const heard_replaced_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (static_cast<char>(m.order_state.get().value()) == 'D') {
            const std::optional<Ask> asked;
            const auto replaced = orders_.find(order.replaced_id);   // one entered dead as a replacement has replaced its order all the same
            order.replaced_id = 0;
            if (replaced != orders_.end()) carry_on(order, replaced->second);
            order.remaining = 0;
            order.status = '4';
            known_by(order, asked);
            if (static_cast<char>(m.order_state.get().value()) == 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_replaced(out, m, order, now, reported()); }, now); }
            else { respond(client, "8", [&](protocol::Writer& out) { to_fix_replaced_dead(out, m, order, now, reported()); }, now); }
            if (replaced != orders_.end()) end(replaced->second, '5', now);
            end(order, '4', now);
            retake(order);
            return;
        }
        if (true) {
            const auto replaced = orders_.find(static_cast<std::uint64_t>(m.orig_user_ref_num.get().value()));
            if (replaced == orders_.end() || order.replaced_id == 0) return;
            order.number = static_cast<std::uint64_t>(m.order_reference_number.get().value());
            carry_on(order, replaced->second);
            order.remaining = liable(order.quantity, order);
            order.replaced_id = 0;
            if (static_cast<char>(m.order_state.get().value()) == 'L') { respond(client, "8", [&](protocol::Writer& out) { to_fix_replaced(out, m, order, now, reported()); }, now); }
            else { respond(client, "8", [&](protocol::Writer& out) { to_fix_replaced_dead(out, m, order, now, reported()); }, now); }
            end(replaced->second, '5', now);
            retake(order);
            return;
        }
    }

    // The target's order_executed_message.
    void heard(const std::size_t client, const heard_order_executed_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (true) {
            const std::uint64_t shares = std::min(static_cast<std::uint64_t>(m.quantity.get().value()), order.remaining);
            const auto price = static_cast<std::int64_t>(m.price.get().value());
            order.remaining -= shares;
            order.executed += shares;
            order.executed_value += static_cast<std::uint64_t>(price) * shares;
            if (order.remaining == 0) order.status = '2';
            if (order.remaining == 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_filled(out, m, order, now, reported()); }, now); }
            else if (order.remaining != 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_partially_filled(out, m, order, now, reported()); }, now); }
            order.fills[static_cast<std::uint64_t>(m.match_number.get().value())] = { reports_, now, shares, price };
            if (order.remaining == 0) end(order, '2', now);
            return;
        }
    }

    // The target's broken_trade_message.
    void heard(const std::size_t client, const heard_broken_trade_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (true) {
            const auto fill = order.fills.find(static_cast<std::uint64_t>(m.match_number.get().value()));
            if (fill == order.fills.end()) return;   // told of already, or never
            order.busted = fill->second;
            order.fills.erase(fill);
            if (order.remaining == 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_trade_broken_filled(out, m, order, now, reported()); }, now); }
            else if (order.remaining != 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_trade_broken_partially_filled(out, m, order, now, reported()); }, now); }
            return;
        }
    }

    // The target's canceled_message.
    void heard(const std::size_t client, const heard_canceled_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (static_cast<char>(m.cancel_order_reason.get().value()) == 'U') {
            const std::optional<Ask> asked = oldest(order);
            if (asked) had(*clients_.at(client), order.id, false);
            const std::uint64_t taken = std::min(static_cast<std::uint64_t>(m.quantity.get().value()), order.remaining);
            order.remaining -= taken;
            if (order.remaining > 0) order.quantity -= taken;   // its whole size: what has executed of it, and what still may
            else order.status = '4';
            known_by(order, asked);
            if ((asked && asked->name == "fix_replace_lowered") && order.remaining != 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_replaced_lowered(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.cancel_order_reason.get().value()) == 'U') { respond(client, "8", [&](protocol::Writer& out) { to_fix_canceled(out, m, order, now, reported()); }, now); }
            else { respond(client, "8", [&](protocol::Writer& out) { to_fix_eliminated(out, m, order, now, reported()); }, now); }
            if (order.remaining == 0) end(order, '4', now);
            return;
        }
        if (true) {
            const std::optional<Ask> asked;
            const std::uint64_t taken = std::min(static_cast<std::uint64_t>(m.quantity.get().value()), order.remaining);
            order.remaining -= taken;
            if (order.remaining > 0) order.quantity -= taken;   // its whole size: what has executed of it, and what still may
            else order.status = '4';
            known_by(order, asked);
            if ((asked && asked->name == "fix_replace_lowered") && order.remaining != 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_replaced_lowered(out, m, order, now, reported()); }, now); }
            else if (static_cast<char>(m.cancel_order_reason.get().value()) == 'U') { respond(client, "8", [&](protocol::Writer& out) { to_fix_canceled(out, m, order, now, reported()); }, now); }
            else { respond(client, "8", [&](protocol::Writer& out) { to_fix_eliminated(out, m, order, now, reported()); }, now); }
            if (order.remaining == 0) end(order, '4', now);
            return;
        }
    }

    // The target's aiq_canceled_message.
    void heard(const std::size_t client, const heard_aiq_canceled_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (true) {
            const std::optional<Ask> asked;
            const std::uint64_t taken = std::min(static_cast<std::uint64_t>(m.decrement_shares.get().value()), order.remaining);
            order.remaining -= taken;
            if (order.remaining > 0) order.quantity -= taken;   // its whole size: what has executed of it, and what still may
            else order.status = '4';
            known_by(order, asked);
            if (order.remaining == 0) { respond(client, "8", [&](protocol::Writer& out) { to_fix_prevented(out, m, order, now, reported()); }, now); }
            else { respond(client, "8", [&](protocol::Writer& out) { to_fix_restated(out, m, order, now, reported()); }, now); }
            if (order.remaining == 0) end(order, '4', now);
            return;
        }
    }

    // The target's rejected_order_message.
    void heard(const std::size_t client, const heard_rejected_order_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (true) {
            order.remaining = 0;
            order.status = '8';
            if (const auto named = orders_.find(order.replaced_id); named != orders_.end()) {   // a refused replace leaves the order it named as it was, and is told of that order
                Order standing = named->second;
                standing.requested = order.reference;
                { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_refused(out, m, standing, now); }, now); }
            }
            else {
                { respond(client, "8", [&](protocol::Writer& out) { to_fix_order_rejected(out, m, order, now, reported()); }, now); }
            }
            order.replaced_id = 0;
            end(order, '8', now);
            retake(order);
            return;
        }
    }

    // The target's cancel_reject_message.
    void heard(const std::size_t client, const heard_cancel_reject_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (true) {
            const std::optional<Ask> asked = oldest(order);
            if (!asked) return;   // one already answered, sent again
            had(*clients_.at(client), order.id, false);
            order.requested = asked->reference;
            if ((asked && asked->name == "fix_replace_lowered")) { respond(client, "9", [&](protocol::Writer& out) { to_fix_replace_lowered_refused(out, m, order, now); }, now); }
            else { respond(client, "9", [&](protocol::Writer& out) { to_fix_cancel_refused(out, m, order, now); }, now); }
            if (asked->renames) references_.erase({ client, asked->reference });   // a lowering not taken gives its order no name
            return;
        }
    }

    // The target's cancel_pending_message.
    void heard(const std::size_t client, const heard_cancel_pending_message& m) {
        const auto now = clock_();
        const auto found = orders_.find(m.user_ref_num.get().value());
        if (found == orders_.end() || found->second.client != client) return;
        Order& order = found->second;
        had(*clients_.at(client), order.id, true);
        if (order.status != 0) return;   // it has ended, and its client has been told so
        if (true) {
            if (order.asks.empty() || order.asks.front().waits) return;   // one already answered so, sent again
            order.asks.front().waits = true;
            const std::optional<Ask> asked = order.asks.front();
            had(*clients_.at(client), order.id, false);
            order.requested = asked->reference;
            { respond(client, "8", [&](protocol::Writer& out) { to_fix_cancel_pending(out, m, order, now, reported()); }, now); }
            return;
        }
    }

    std::optional<sim::restart::Inputs> inputs_;   // the journal of what it takes in, where it keeps one
    bool quiet_ = false;   // set while it takes its journal in again
    bool ticking_ = false;   // in a session's tick, what it writes held in ticked_
    std::vector<std::string> ticked_;
    Dial dial_;
    Hang hang_;
    Clock clock_;
    protocol::AcceptorConfig config_{};
    std::map<std::size_t, std::unique_ptr<Client>> clients_;
    std::size_t next_client_ = 0;   // session numbers, never reused
    std::map<std::size_t, Connection> connections_;
    std::size_t next_connection_ = 0;   // connection numbers, never reused
    std::map<std::string, std::size_t, std::less<>> comp_ids_;
    std::map<std::string, std::string, std::less<>> credentials_;
    std::map<std::uint64_t, Order> orders_;   // by the reference the router gave each at its target, kept the day
    std::uint64_t next_id_ = 0;
    std::uint64_t reports_ = 0;   // the number of the report last told
    std::uint64_t next_report_;   // the next report's
    std::uint64_t step_;          // how many routers number in turn

    // The number of the report about to be told, and the router's next after it.
    std::uint64_t reported() {
        reports_ = next_report_;
        next_report_ += step_;
        return reports_;
    }

    std::map<std::pair<std::size_t, std::string>, std::uint64_t> references_;   // each order by a reference its client knows it by
    std::set<std::pair<std::size_t, std::string>> used_;   // every reference its session has used
};

}
