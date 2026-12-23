#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <deque>
#include <functional>
#include <limits>
#include <map>
#include <utility>
#include <vector>

namespace matching {

enum class Side : std::uint8_t { Buy, Sell };

// How long an order lives, as the venue's time in force means it.
//   Session   — until the trading session it was entered in ends
//   Canceled  — until it is canceled, through any number of sessions
//   Immediate — what does not trade as it arrives is eliminated
//   Date      — until the session of a date it names ends
//   Whole     — trades in full as it arrives, or not at all
//   Timed     — until a time of its own, within the day
//   Opening   — until the opening cross completes
enum class Lifetime : std::uint8_t { Session, Canceled, Immediate, Date, Whole, Timed, Opening };

struct Order {
    std::uint64_t id;
    Side          side;
    std::int64_t  price;   // in ticks
    std::uint64_t qty;
    Lifetime      lifetime = Lifetime::Session;   // how long it lives, as its time in force means
    std::int64_t  expires = 0;   // when it expires by a time of its own, in nanoseconds since the epoch: a GTT order's
    bool          traded_arriving = false;   // a replacement told replaced having traded as it arrived
    std::uint64_t total = 0;   // the quantity it was last stated to be for, what it has executed included: last, so no order built field by field names it
    bool          for_phase = false;   // entered to live until the phase it was entered in ends
};

// The price a market order stands at: it trades at any price, so it is ahead of every limit on
// its side, and it is no price an auction could cross at.
constexpr std::int64_t market(Side side) {
    return side == Side::Buy ? std::numeric_limits<std::int64_t>::max() : std::numeric_limits<std::int64_t>::min();
}

// Which auction a trade ended. None is a trade made in continuous trading.
enum class Cross : std::uint8_t { None, Opening, Intraday, Closing };

struct Trade {
    std::uint64_t aggressor_id;
    std::uint64_t resting_id;
    std::int64_t  price;    // resting (passive) price
    std::uint64_t qty;
    std::uint64_t match_id; // numbers the fill, shared by both sides of it
    // The auction this trade ended. An uncross has no aggressor: both sides waited for it, so
    // aggressor_id is the buy side and resting_id the sell side, and price is the one it crossed at.
    Cross         cross = Cross::None;
    std::uint64_t replaced = 0;   // the order a replacement replaced, on its first fill as it arrives where the book showed that order; 0 on any other
    bool          at_close = false;   // made at the closing price, after the closing auction, as the aggressor arrived
};

// What an auction would cross at now: the price, how much would trade there, what would be left
// over on the heavier side, and whether that side is the buyers'. Nothing crosses when qty is zero,
// and neither side is heavier when surplus is.
struct Indicative {
    std::int64_t  price   = 0;
    std::uint64_t qty     = 0;
    std::uint64_t surplus = 0;
    bool          buyers  = false;
};

// The tolerances an auction's price is asked against, each a listing fact of its instrument.
enum class Tolerance : std::uint8_t { AuctionPriceCollar, OpeningPriceMonitoring, RegularPriceCollar, ClosingFirstPriceMonitoring, ClosingSecondPriceMonitoring };

// What set an orderbook's opening or closing price: an uncross, an automated trade, the midpoint of its best bid and
// offer, the last price it traded at - by an uncross or by an automated trade - or its reference.
enum class PriceSource : std::uint8_t { Uncross, Automated, Midpoint, LastUncross, LastAutomated, Reference };
// The most an arriving order may be worth, each a listing fact of its instrument.
enum class MostValue : std::uint8_t { MaximumOrderValue };

// The prices a book steps by: each range goes by its size from its start on, the range a price is
// in being the one starting nearest below it, or at it. A book given none steps by one.
struct Ticks {
    std::vector<std::pair<std::int64_t, std::int64_t>> ranges;   // (start, size)

    // The start and size of the range a price is in.
    std::pair<std::int64_t, std::int64_t> at(std::int64_t price) const {
        std::pair<std::int64_t, std::int64_t> in{ 0, 1 };
        bool found = false;
        for (const auto& range : ranges) {
            if (range.second > 0 && range.first <= price && (!found || range.first >= in.first)) {
                in = range;
                found = true;
            }
        }
        return in;
    }

    // The price midway between two, given their sum, rounded twice: to a price, then to the tick, an
    // even split down: 154.90 and 155.00 cross at 154.90 where the tick is 0.10. Half a price goes up
    // where the two leave nothing over, and down where buyers are over at one and sellers at the
    // other (`both`), as the venue's feed rounds it, where a written example may round the second
    // case up.
    std::int64_t midway(std::int64_t sum, bool both) const {
        const std::int64_t middle = sum >= 0 ? (sum + (both ? 0 : 1)) / 2 : sum / 2;
        const auto [start, size] = at(middle);
        const std::int64_t below = middle - ((middle - start) % size + size) % size;
        const std::int64_t above = below + size;
        if (middle - below <= above - middle) {
            return below;
        }
        return above;
    }

    // The price a number of ticks above a price (ticks above zero) or below it (below zero), each
    // tick the size of the range it is taken in: Saudi Exchange's 85.00 five ticks down, where the
    // tick is 0.05, is 84.75.
    std::int64_t step(std::int64_t price, int ticks) const {
        for (; ticks > 0; --ticks) {
            price += at(price).second;
        }
        for (; ticks < 0; ++ticks) {
            price -= at(price - 1).second;
        }
        return price;
    }

    // The lowest tick at or above a price, and the highest at or below it: Saudi Exchange's static
    // limits are rounded inward so, 31.10 less 10% being 27.99 and its lower limit 28.00.
    std::int64_t above(std::int64_t price) const {
        const std::int64_t below_it = below(price);
        return below_it == price ? price : below_it + at(below_it).second;
    }

    std::int64_t below(std::int64_t price) const {
        const auto [start, size] = at(price);
        return price - ((price - start) % size + size) % size;
    }
};

// The cancel callback of an engine whose owner does not listen for cancels.
struct IgnoreCancel {
    void operator()(const Order&) const {}
};

// The replace callback of an engine whose owner does not listen for replaces.
struct IgnoreReplace {
    void operator()(std::uint64_t, const Order&) const {}
};

// Continuous price-time-priority matching engine for one instrument.
//   on_trade(Trade)             — a fill was generated (aggressor vs resting)
//   on_rest(const Order&)       — residual quantity now rests in the book
//   on_canceled(const Order&)   — a resting order was removed by a cancel
//   on_eliminated(const Order&) — what was left of an order never to rest was taken out
//   on_accepted(const Order&)   — the book took an order, as it now stands, before anything it makes of it
//   on_replaced(std::uint64_t, const Order&) — an order replaced: its old id, and what of it now rests
// Pure logic: no I/O, no threading — the owner drives it and forwards the callbacks
// to the order gateway and the market-data feeds.
template <typename OnTrade, typename OnRest, typename OnCanceled = IgnoreCancel, typename OnEliminated = IgnoreCancel, typename OnAccepted = IgnoreCancel, typename OnReplaced = IgnoreReplace>
class MatchingEngine {
public:
    MatchingEngine(OnTrade on_trade, OnRest on_rest)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(), on_eliminated_(), on_accepted_(), on_replaced_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(), on_accepted_(), on_replaced_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnEliminated on_eliminated)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(on_eliminated), on_accepted_(), on_replaced_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnEliminated on_eliminated, OnAccepted on_accepted)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(on_eliminated), on_accepted_(on_accepted), on_replaced_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnEliminated on_eliminated, OnAccepted on_accepted, OnReplaced on_replaced)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(on_eliminated), on_accepted_(on_accepted), on_replaced_(on_replaced) {}


    // Would an order trade in full as it arrives: does that much rest on the other side, at its
    // price or better?
    bool whole(const Order& order) const {
        std::uint64_t there = 0;
        if (order.side == Side::Buy) {
            for (const auto& [level, orders] : asks_) { if (level > order.price) break; if (!tolerable(level)) break; for (const auto& o : orders) there += o.qty; }
        } else {
            for (const auto& [level, orders] : bids_) { if (level < order.price) break; if (!tolerable(level)) break; for (const auto& o : orders) there += o.qty; }
        }
        return there >= order.qty;
    }

    void on_new_order(Order order) {
        if (replacing_ == 0) on_accepted_(order);   // taken, before anything it makes of it - a replacement is said as the replace
        arrival_ = dynamic_;   // the dynamic reference it is held to: the last execution before it arrived
        if (order.lifetime == Lifetime::Whole && !whole(order)) { on_eliminated_(order); return; }   // in full or not at all
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level <= order.price && tolerated(level); });
        else
            cross(order, bids_, [&](std::int64_t level) { return level >= order.price && tolerated(level); });
        if (limited_ && order.qty > 0) {   // stopped at a static limit: what is left joins the auction it starts
            if (order.lifetime == Lifetime::Immediate) {
                on_eliminated_(order);
            }
            else {
                rest(order);
            }
            return;
        }

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole || order.price == market(order.side)) {   // never to rest: what is left goes
            if (replacing_ != 0) { replaced(order); }   // a replacement that traded nothing: its replace told first
            on_eliminated_(order);
        }
        else rest(order);
    }

    // Remove a resting order by id, telling the owner what left the book. Returns true if it was found.
    // Every order the engine holds, one at a time, and where it holds it: 'B' on the book, bids from
    // the best down and then asks from the best up, each price in time order.
    template <typename Visit>
    void each(Visit visit) const {
        for (const auto& [level, orders] : bids_) for (const Order& o : orders) visit(o, 'B');
        for (const auto& [level, orders] : asks_) for (const Order& o : orders) visit(o, 'B');
    }

    // The daily limits: the given percentage either side of the reference price, rounded inward to a
    // tick as the static limits are; none where the percentage is none.
    void daily(int percent) {
        daily_ = percent;
        referenced(daily_reference_);
    }

    // The reference price the daily limits are taken from: the owner's, before the day trades.
    void referenced(std::int64_t price) {
        daily_reference_ = price;
        if (daily_ <= 0 || price <= 0) {
            daily_lower_ = std::numeric_limits<std::int64_t>::min();
            daily_upper_ = std::numeric_limits<std::int64_t>::max();
            return;
        }
        daily_lower_ = ticks_.above((price * (100 - daily_) + 99) / 100);
        daily_upper_ = ticks_.below(price * (100 + daily_) / 100);
    }

    // Is an order's price no multiple of its tick? A market order states no price to hold to one.
    bool off_tick(const Order& o) const {
        if (o.price == market(o.side)) return false;
        const auto [start, size] = ticks_.at(o.price);
        return size > 0 && (o.price - start) % size != 0;
    }

    // Is an order's price outside the daily limits? A market order states none.
    bool beyond(const Order& o) const {
        return o.price != market(o.side) && (o.price < daily_lower_ || o.price > daily_upper_);
    }

    // Would an auction leave a market order unmatched at what it would cross at? A market order comes
    // before every price on its side, so it is left where its side's market orders are more than the
    // cross would match - any of them where nothing would cross.
    bool markets_unmatched(const Indicative& at) const {
        std::uint64_t bought = 0, sold = 0;
        if (const auto level = bids_.find(market(Side::Buy)); level != bids_.end()) { for (const auto& o : level->second) { bought += o.qty; } }
        if (const auto level = asks_.find(market(Side::Sell)); level != asks_.end()) { for (const auto& o : level->second) { sold += o.qty; } }
        return bought > at.qty || sold > at.qty;
    }

    // The tolerance the book is handed for each its day asks an auction's price against: a whole
    // percentage either side of its dynamic reference price, 0 where its instrument states none.
    void tolerate(Tolerance tolerance, int percent) {
        tolerances_[static_cast<std::size_t>(tolerance)] = percent;
    }

    // The dynamic reference price the book opens on: the close the day before, until it trades.
    void dynamic_reference(std::int64_t price) {
        dynamic_ = price;
    }

    std::int64_t dynamic_price() const { return dynamic_; }

    // Would an auction cross further from the dynamic reference price than the tolerance allows -
    // greater than that percentage of it away? One crossing nothing, a book with no reference, or a
    // tolerance of none is never beyond it.
    bool beyond(const Indicative& at, Tolerance tolerance) const {
        const std::int64_t percent = tolerances_[static_cast<std::size_t>(tolerance)];
        if (at.qty == 0 || dynamic_ <= 0 || percent <= 0) {
            return false;
        }
        const std::int64_t away = at.price > dynamic_ ? at.price - dynamic_ : dynamic_ - at.price;
        return away * 100 > percent * dynamic_;
    }

    // Is an order's price further through the dynamic reference price than the tolerance allows: a buy above
    // it, or a sell below, by more than that percentage of it? A market order states no price to hold to it.
    bool beyond(const Order& o, Tolerance tolerance) const {
        const std::int64_t percent = tolerances_[static_cast<std::size_t>(tolerance)];
        if (o.price == market(o.side) || dynamic_ <= 0 || percent <= 0) {
            return false;
        }
        const std::int64_t through = o.side == Side::Buy ? o.price - dynamic_ : dynamic_ - o.price;
        return through * 100 > percent * dynamic_;
    }

    // The most the book is handed that an order may be worth, in its price units: 0 where its
    // instrument states none.
    void most(MostValue value, std::int64_t units) {
        most_[static_cast<std::size_t>(value)] = units;
    }

    // Is an order worth more than that? At its limit, or at the dynamic reference price where it
    // states no limit or would sell below it. Asked by dividing, as the product may not fit.
    bool exceeds(const Order& o, MostValue value) const {
        const std::int64_t units = most_[static_cast<std::size_t>(value)];
        const bool         unpriced = o.price == market(o.side);
        const std::int64_t at = unpriced || (o.side == Side::Sell && dynamic_ > o.price) ? dynamic_ : o.price;
        return units > 0 && at > 0 && static_cast<std::int64_t>(o.qty) > units / at;
    }


    bool marketable(const Order& o) const {
        return o.side == Side::Buy ? !asks_.empty() && asks_.begin()->first <= o.price
                                   : !bids_.empty() && bids_.begin()->first >= o.price;
    }    bool on_cancel(std::uint64_t id) {
        Order removed{};
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed)) return false;
        on_canceled_(removed);
        return true;
    }

    // A replace that only lowers a resting order's quantity, at the price it rests at: it keeps
    // its place, under the id it is now given. The owner hears what any replace tells it - the
    // order under its old id left, and under its new one rests. False, and nothing changes, when
    // no such order rests at that price or the replace does more than lower it.
    bool lower(std::uint64_t id, std::uint64_t now, std::int64_t price, std::uint64_t qty) {
        return lowered(bids_, id, now, price, qty) || lowered(asks_, id, now, price, qty);
    }

    // What an order on the book has executed: the total it last stated less what it leaves open. None for one the
    // book no longer holds.
    std::uint64_t executed(std::uint64_t id) const {
        for (const auto& [price, orders] : bids_) for (const auto& o : orders) if (o.id == id) return o.total - o.qty;
        for (const auto& [price, orders] : asks_) for (const auto& o : orders) if (o.id == id) return o.total - o.qty;
        return 0;
    }

    // A replace, raised as one event: the order replaced, as what of it now rests. Its old order is
    // taken out without a word, and the replacement given as the phase it arrives in gives an
    // order; where it rests, that rest is the replace. Returns false, and nothing changes, when no
    // such order rests.
    bool take_replaced(std::uint64_t id) {
        Order removed{};
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed)) return false;
        replacing_ = id;
        expires_replaced_ = removed.expires;
        told_replaced_ = id;   // named on the replacement's first fill as it arrives: the book shows every order
        return true;
    }

    // When the order a replace took out expires: its replacement keeps it, as IEX's ExpireTime is
    // the original's on a replace (IEX FIX Specification v2.91, p. 78).
    std::int64_t expires_replaced() const { return expires_replaced_; }

    // A replacement that rested nothing - it was never to rest - is the
    // order replaced with nothing left of it.
    void replaced(Order order) {
        if (replacing_ == 0) return;
        order.qty = 0;
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, order);
    }

    // A replacement that trades as it arrives, told replaced ahead of its first fill, as an order accepted is
    // told before anything made of it: all of it, as it arrived, said to have traded - its first fill names the
    // order it replaced, which its feed deletes ahead of the fills. What it then rests is told as any order
    // resting, which its feed publishes as a new order.
    void acknowledge_replaced(const Order& in) {
        Order told = in;
        told.traded_arriving = true;
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, told);
    }

    // The venue's time come: every order that expires by a time of its own and whose time has come
    // by now leaves the book, eliminated as one never to rest is, its owner told of each.
    void lapse(std::int64_t now) {
        lapsed(bids_, now);
        lapsed(asks_, now);
    }

    template <typename Book>
    void lapsed(Book& book, std::int64_t now) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->lifetime != Lifetime::Timed || at->expires > now) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // The session's end for what lives for it: every resting order of this lifetime leaves the
    // book, eliminated as one never to rest is, its owner told of each.
    void expire(Lifetime lifetime) {
        expired(bids_, lifetime);
        expired(asks_, lifetime);
    }

    template <typename Book>
    void expired(Book& book, Lifetime lifetime) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->lifetime != lifetime) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // The end of the phase for what was entered to live until it: each leaves the book, eliminated as one
    // never to rest is, its owner told of each.
    void expire_for_phase() {
        phased_out(bids_);
        phased_out(asks_);
    }

    template <typename Book>
    void phased_out(Book& book) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (!at->for_phase) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // Was an order resting entered to live until the phase ends? Its replacement then does too.
    bool for_phase(std::uint64_t id) const {
        for (const auto& [price, orders] : bids_) for (const auto& o : orders) if (o.id == id) return o.for_phase;
        for (const auto& [price, orders] : asks_) for (const auto& o : orders) if (o.id == id) return o.for_phase;
        return false;
    }

    // What an auction left of its market orders leaves the book as the auction ends: a market
    // order has no price of its own to rest at, so each is eliminated, its owner told.
    void eliminate_market() {
        unpriced(bids_, market(Side::Buy));
        unpriced(asks_, market(Side::Sell));
    }

    template <typename Book>
    void unpriced(Book& book, std::int64_t price) {
        const auto level = book.find(price);
        if (level == book.end()) {
            return;
        }
        const std::deque<Order> gone = std::move(level->second);
        book.erase(level);
        for (const Order& order : gone) {
            on_eliminated_(order);
        }
    }

    // The ticks this book's prices step by - its instrument's tick table - which an auction's
    // average is rounded to and a market order sweeps through. A book handed none steps by one.
    void ticked(Ticks ticks) { ticks_ = std::move(ticks); }

    // The tolerances of the two references, each a whole percentage either side of it, 0 for none: an
    // arriving order trades at no price further from either, but stops there and limited() says so once.
    void monitor(int dynamic, int statik) {
        dynamic_percent_ = dynamic;
        static_percent_ = statik;
    }

    // May an order trade at this price: no further from the dynamic reference it arrived with, nor from the
    // static reference, than the tolerance of each? A reference not yet set holds nothing back.
    bool tolerable(std::int64_t level) const {
        if (arrival_ > 0 && dynamic_percent_ > 0) {
            const std::int64_t away = level > arrival_ ? level - arrival_ : arrival_ - level;
            if (away * 100 > dynamic_percent_ * arrival_) return false;
        }
        if (static_ > 0 && static_percent_ > 0) {
            const std::int64_t away = level > static_ ? level - static_ : static_ - level;
            if (away * 100 > static_percent_ * static_) return false;
        }
        return true;
    }

    // As an order trades: at the first price beyond a tolerance it stops, and the book says so.
    bool tolerated(std::int64_t level) {
        if (tolerable(level)) return true;
        limited_ = true;
        return false;
    }

    // Did the order just given stop at a tolerance? Said once.
    bool limited() {
        const bool was = limited_;
        limited_ = false;
        return was;
    }

    std::int64_t static_price() const { return static_; }

    // The book's closing price, set as its day closes it: the last price it traded at - the closing
    // auction's, where that crossed - else, where the day says, the midpoint of its best bid and offer
    // (half of one up), else its reference. closed() says once that it was set.
    std::int64_t close(std::int64_t reference, bool midpoint) {
        std::int64_t price = reference;
        if (last_ != 0) {
            price = last_;
        }
        else if (midpoint) {
            const auto bid = std::find_if(bids_.begin(), bids_.end(), [](const auto& level) { return level.first != market(Side::Buy); });
            const auto ask = std::find_if(asks_.begin(), asks_.end(), [](const auto& level) { return level.first != market(Side::Sell); });
            if (bid != bids_.end() && ask != asks_.end()) {
                price = (bid->first + ask->first + 1) / 2;
            }
        }
        closing_ = price;
        closed_ = true;
        return price;
    }

    bool closed() {
        const bool was = closed_;
        closed_ = false;
        return was;
    }

    std::int64_t closing_price() const { return closing_; }

    // The last price the book traded at, 0 before it has.
    std::int64_t last_traded() const { return last_; }

    // The closing window opened: from now the book notes the last price it trades at.
    void open_window() {
        windowing_ = true;
        late_ = 0;
    }

    // The book's closing price by its closing window: the last price it traded at in the window, else the midpoint of
    // its best bid and offer (half of one up), else the last price it traded at that day, else its reference.
    std::int64_t close_late(std::int64_t reference) {
        std::int64_t price = reference;
        const auto bid = std::find_if(bids_.begin(), bids_.end(), [](const auto& level) { return level.first != market(Side::Buy); });
        const auto ask = std::find_if(asks_.begin(), asks_.end(), [](const auto& level) { return level.first != market(Side::Sell); });
        if (late_ != 0) {
            price = late_;
        }
        else if (bid != bids_.end() && ask != asks_.end()) {
            price = (bid->first + ask->first + 1) / 2;
        }
        else if (last_ != 0) {
            price = last_;
        }
        windowing_ = false;
        closing_ = price;
        closed_ = true;
        return price;
    }

    // The closing window opened, noting the midpoint of the book's best bid and offer as it does (half of one up), 0
    // where it has no bid or no offer: from now the book notes the last price it trades at.
    void open_marked_window() {
        windowing_ = true;
        late_ = 0;
        marked_ = 0;
        std::int64_t bid = 0;
        for (const auto& level : bids_) {
            if (level.first != market(Side::Buy)) {
                bid = level.first;
                break;
            }
        }
        std::int64_t ask = 0;
        for (const auto& level : asks_) {
            if (level.first != market(Side::Sell)) {
                ask = level.first;
                break;
            }
        }
        if (bid != 0 && ask != 0) {
            marked_ = (bid + ask + 1) / 2;
        }
    }

    // The book's closing price by its closing window: the last price it traded at in the window - its closing auction's -
    // else the midpoint noted as the window opened, else the last price it traded at that day, else its reference.
    std::int64_t close_marked(std::int64_t reference) {
        std::int64_t price = reference;
        PriceSource by = PriceSource::Reference;
        if (late_ != 0) {
            price = late_;
            by = PriceSource::Uncross;
        }
        else if (marked_ != 0) {
            price = marked_;
            by = PriceSource::Midpoint;
        }
        else if (last_ != 0) {
            price = last_;
            by = last_by();
        }
        windowing_ = false;
        closing_ = price;
        closed_ = true;
        closing_source(by);
        return price;
    }

    // The book's day began: its next trade sets its opening price.
    void begin() {
        open_ = 0;
        opened_ = false;
    }

    // Was the book's opening price set since last asked? Says so once.
    bool opened() {
        const bool was = opened_;
        opened_ = false;
        return was;
    }

    std::int64_t opening_price() const { return open_; }
    PriceSource  opening_source() const { return open_by_; }
    PriceSource  closing_source() const { return closing_by_; }
    void         closing_source(PriceSource by) { closing_by_ = by; }
    PriceSource  last_by() const { return last_by_; }

    // An order held without crossing: an auction collects, and nothing trades until it uncrosses.
    // The book may stand crossed while it does.
    // An order never to rest has nothing it could trade with as it arrives, so it is eliminated - the
    // simulator's reading of a time in force no venue document here states for an auction.
    void hold(Order order) { if (replacing_ == 0) on_accepted_(order); if (order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole) on_eliminated_(order); else rest(order); }

    // The price an auction would cross at now, inside the band [floor, ceiling]. Of every price an
    // order is limited to - one beyond the band at the limit it is willing at, a buy above the
    // ceiling at the ceiling and a sell below the floor at the floor; a market order has no price
    // of its own:
    //   the most quantity executable,
    //   then the least surplus left on the heavier side,
    //   then the market's pressure: the higher price when buyers are left over, the lower when
    //   sellers are,
    //   then the nearest the dynamic reference price, the last the book executed at, or that price
    //   itself where it lies between the prices as good.
    // Held to the venue's published indicatives rather than assumed (opening, intraday and closing;
    // band 10% of the reference, rounded in to a tick). Where two prices balance exactly, with no
    // surplus to press either way, the venue's choice between them is not this rule's.
    Indicative indicative(std::int64_t reference,
                          std::int64_t floor   = std::numeric_limits<std::int64_t>::min(),
                          std::int64_t ceiling = std::numeric_limits<std::int64_t>::max()) const {
        Indicative best{};
        if (dynamic_ > 0) reference = dynamic_;   // the price the book last executed at: the reference it opened on until it has
        bool has_low = false, has_high = false;   // the prices as good as the best, the pressure having pressed: what the
        std::int64_t low = 0, high = 0;           // reference may lie above, and what it may lie below
        auto take = [&](std::int64_t price) {
            std::uint64_t bought = 0, sold = 0;
            for (const auto& [level, orders] : bids_) { if (level < price) break; for (const auto& o : orders) bought += o.qty; }
            for (const auto& [level, orders] : asks_) { if (level > price) break; for (const auto& o : orders) sold += o.qty; }
            const std::uint64_t qty = std::min(bought, sold);
            if (qty == 0) return;
            const std::uint64_t surplus = bought > sold ? bought - sold : sold - bought;
            const bool buyers = bought > sold;
            const auto distance = [&](std::int64_t p) { return p > reference ? p - reference : reference - p; };
            const bool better =
                qty != best.qty         ? qty > best.qty :
                surplus != best.surplus ? surplus < best.surplus :
                surplus != 0 && buyers == best.buyers && price != best.price ? (buyers ? price > best.price : price < best.price) :
                                          distance(price) < distance(best.price);
            const bool equal = qty == best.qty && surplus == best.surplus;
            if (equal || best.qty == 0 || better) {
                if (!equal) has_low = has_high = false;
                if (surplus == 0 || buyers)  { low  = !has_low  ? price : surplus == 0 ? std::min(low, price)  : std::max(low, price);  has_low  = true; }
                if (surplus == 0 || !buyers) { high = !has_high ? price : surplus == 0 ? std::max(high, price) : std::min(high, price); has_high = true; }
            }
            if (best.qty == 0 || better) best = Indicative{ price, qty, surplus, buyers };
        };
        for (const auto& level : bids_) {
            if (level.first != market(Side::Buy) && level.first >= floor) take(std::min(level.first, ceiling));
        }
        for (const auto& level : asks_) {
            if (level.first != market(Side::Sell) && level.first <= ceiling) take(std::max(level.first, floor));
        }
        if (has_low && has_high && low < reference && reference < high) take(reference);   // the reference lies between: that price itself
        return best;
    }

    // The next match number of the day's, for an execution that is no fill of the book's: the one
    // print an uncross makes of all its fills.
    std::uint64_t numbered() { return ++matches_; }

    // The uncross: everything an auction collected that crosses trades at one price, the best bids
    // against the best asks, first come first filled within a price. Returns what it crossed at.
    Indicative uncross(Cross cross, std::int64_t reference,
                       std::int64_t floor   = std::numeric_limits<std::int64_t>::min(),
                       std::int64_t ceiling = std::numeric_limits<std::int64_t>::max()) {
        const auto at = indicative(reference, floor, ceiling);
        std::uint64_t left = at.qty;

        while (left > 0 && !bids_.empty() && !asks_.empty()) {
            auto bid = bids_.begin();
            auto ask = asks_.begin();
            if (bid->first < at.price || ask->first > at.price) break;

            Order& buy  = bid->second.front();
            Order& sell = ask->second.front();
            const std::uint64_t fill = std::min({ buy.qty, sell.qty, left });

            on_trade_(Trade{ buy.id, sell.id, at.price, fill, ++matches_, cross });
            if (open_ == 0) { open_ = at.price; open_by_ = PriceSource::Uncross; opened_ = true; }   // its first trade since its day began: its opening price
            last_by_ = PriceSource::LastUncross;   // what made the price it last traded at
            last_ = at.price;   // the price it last traded at, which its closing price is
            if (windowing_) late_ = at.price;   // and, its closing window open, the last it traded at in it
            dynamic_ = at.price;   // the last execution price: the dynamic reference an auction is asked against
            buy.qty  -= fill;
            sell.qty -= fill;
            left     -= fill;

            if (buy.qty == 0)  bid->second.pop_front();
            if (sell.qty == 0) ask->second.pop_front();
            if (bid->second.empty()) bids_.erase(bid);
            if (ask->second.empty()) asks_.erase(ask);
        }
        restaticked(at);   // what it crossed at is the static reference now, or the next trade is
        return at;
    }

    // An order that may trade only at one price - trade at last, at the closing auction's: it
    // crosses what rests at exactly that price, and the rest of it rests there.
    void on_new_order_at(Order order, std::int64_t price) {
        if (replacing_ == 0) on_accepted_(order);   // taken, before anything it makes of it - a replacement is said as the replace
        order.price = price;
        if (order.lifetime == Lifetime::Whole && !whole(order)) { on_eliminated_(order); return; }   // in full or not at all
        at_close_ = true;   // each fill it makes is at the closing price
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level == price; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level == price; });
        at_close_ = false;

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole || order.price == market(order.side)) {   // never to rest: what is left goes
            if (replacing_ != 0) { replaced(order); }   // a replacement that traded nothing: its replace told first
            on_eliminated_(order);
        }
        else rest(order);
    }

private:
    // Best opposite level first (map ordering); FIFO within a level. Generates a Trade
    // per fill until the incoming order is exhausted or the book no longer crosses.
    template <typename Book, typename Crosses>
    void cross(Order& in, Book& opposite, Crosses crosses) {
        while (in.qty > 0 && !opposite.empty()) {
            auto best = opposite.begin();
            if (!crosses(best->first)) break;

            auto& queue = best->second;
            while (in.qty > 0 && !queue.empty()) {
                Order& resting = queue.front();
                std::uint64_t fill = std::min(in.qty, resting.qty);
                Trade trade{ in.id, resting.id, best->first, fill, ++matches_ };
                trade.at_close = at_close_;
                if (replacing_ != 0) { trade.replaced = told_replaced_; acknowledge_replaced(in); }   // a replacement's first fill as it arrives: the replace told first, and the fill naming the order it replaced
                on_trade_(trade);
                if (open_ == 0) { open_ = best->first; open_by_ = PriceSource::Automated; opened_ = true; }   // its first trade since its day began: its opening price
                last_by_ = PriceSource::LastAutomated;   // what made the price it last traded at
                last_ = best->first;   // the price it last traded at, which its closing price is
                if (windowing_) late_ = best->first;   // and, its closing window open, the last it traded at in it
                dynamic_ = best->first;   // the last execution price: the dynamic reference an auction is asked against
                if (awaiting_) { static_ = best->first; awaiting_ = false; }   // the first trade after an auction that crossed nothing
                in.qty -= fill;
                resting.qty -= fill;
                if (resting.qty == 0) queue.pop_front();
            }
            if (queue.empty()) opposite.erase(best);
        }
    }

    // An auction's price is the static reference; one that crossed nothing leaves the next trade to set it.
    void restaticked(const Indicative& at) {
        if (at.qty > 0) {
            static_ = at.price;
            awaiting_ = false;
            return;
        }
        awaiting_ = true;
    }

    void rest(const Order& o) {
        if (o.side == Side::Buy) bids_[o.price].push_back(o);
        else                     asks_[o.price].push_back(o);
        if (replacing_ == 0) { on_rest_(o); return; }
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, o);
    }

    template <typename Book>
    static bool erase(Book& book, std::uint64_t id, Order& removed) {
        for (auto it = book.begin(); it != book.end(); ++it) {
            auto& q = it->second;
            for (auto qi = q.begin(); qi != q.end(); ++qi) {
                if (qi->id == id) {
                    removed = *qi;
                    q.erase(qi);
                    if (q.empty()) book.erase(it);
                    return true;
                }
            }
        }
        return false;
    }

    template <typename Book>
    bool lowered(Book& book, std::uint64_t id, std::uint64_t now, std::int64_t price, std::uint64_t qty) {
        (void)now;   // it keeps its own id, as Genium keeps its OrderID
        const auto level = book.find(price);
        if (level == book.end()) return false;
        for (auto& o : level->second) {
            if (o.id != id) continue;
            if (qty == 0 || qty >= o.qty) return false;
            o.total = o.total - o.qty + qty;   // what it executed, and what it now leaves open
            o.qty = qty;
            on_replaced_(id, o);
            return true;
        }
        return false;
    }

    OnTrade    on_trade_;
    OnRest     on_rest_;
    OnCanceled on_canceled_;
    OnEliminated on_eliminated_;
    OnAccepted   on_accepted_;
    OnReplaced   on_replaced_;
    std::uint64_t replacing_ = 0;   // the order a replace takes the place of, while its replacement is given; 0 when none is
    std::uint64_t told_replaced_ = 0;   // and that order where the book showed it, which the replacement's first fill as it arrives names
    bool at_close_ = false;   // is the order arriving trading at the closing price, after the closing auction
    std::uint64_t matches_ = 0;
    std::map<std::int64_t, std::deque<Order>, std::greater<std::int64_t>> bids_;  // best = highest
    std::map<std::int64_t, std::deque<Order>>                            asks_;  // best = lowest
    Ticks ticks_;                                                        // the prices it steps by, an average rounded to them
    int          dynamic_percent_ = 0;   // the tolerance of the dynamic reference, in percent either side of it; 0 for none
    int          static_percent_ = 0;    // and of the static reference
    std::int64_t arrival_ = 0;           // the dynamic reference as the order trading now arrived
    std::int64_t static_ = 0;            // the static reference: the day's last auction price, 0 before one
    bool         awaiting_ = true;       // the next trade sets it: no auction has yet crossed today, or the last crossed nothing
    bool         limited_ = false;       // the order just given stopped at a tolerance
    std::int64_t last_ = 0;                                              // the last price it traded at, 0 before it has
    std::int64_t closing_ = 0;                                           // its closing price, once its day has closed it
    bool         closed_ = false;                                        // closed since last asked
    std::int64_t late_ = 0;                                              // the last price it traded at in its closing window, 0 before
    bool         windowing_ = false;                                     // is its closing window open
    std::int64_t marked_ = 0;                                            // the midpoint of its best bid and offer as its closing window opened, 0 where it had none
    std::int64_t open_ = 0;                                              // its opening price, the first it traded at since its day began, 0 before
    bool         opened_ = false;                                        // opened since last asked
    PriceSource  open_by_ = PriceSource::Automated;                      // what made its opening price
    PriceSource  last_by_ = PriceSource::Reference;                      // what made the last price it traded at
    PriceSource  closing_by_ = PriceSource::Reference;                   // what set its closing price
    std::int64_t  expires_replaced_ = 0;   // when the order a replace took out expires, which its replacement keeps
    int           daily_ = 0;   // the daily limits, in percent either side of the reference; 0 for none
    std::int64_t  daily_reference_ = 0;
    std::int64_t  daily_lower_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  daily_upper_ = std::numeric_limits<std::int64_t>::max();
    std::array<int, 5> tolerances_{};   // each tolerance, in percent either side of the dynamic reference; 0 for none
    std::array<std::int64_t, 1> most_{};   // the most an order may be worth, in price units; 0 for none
    std::int64_t  dynamic_ = 0;   // the dynamic reference price: the last price it traded at, else the reference it opened on
};}
