#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <deque>
#include <functional>
#include <limits>
#include <map>
#include <optional>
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
//   Extended  — until the post-market session ends
//   Hours     — until the venue's hours end
//   Timed     — until a time of its own, within the day
//   Opening   — until the opening cross completes
//   Closing   — until the closing cross completes
enum class Lifetime : std::uint8_t { Session, Canceled, Immediate, Date, Whole, Extended, Hours, Timed, Opening, Closing };

// Which auction a trade ended, or the one an order trades in alone. None is continuous trading.
enum class Cross : std::uint8_t { None, Opening, Intraday, Closing };

// The reference price a pegged order follows: none, the midpoint of the best bid and offer, the
// best price on its own side (Near) or the best on the other side (Far).
enum class Peg : std::uint8_t { None, Midpoint, Near, Far };

// How an order is handled beside its type: on the venue alone, routed, an intermarket sweep, one
// under the trade-at rule, or a limit stepping back while the quote is unstable. The venue has no
// away market and no quote of another's, so each trades as an unrouted order does.
enum class Instruction : std::uint8_t { Unrouted, Routed, Sweep, TradeAt, Discretionary };

// What is done of two orders of one owner that would trade with each other, as the arriving one says:
// the arriving order canceled (Newest), the resting one (Oldest), both (Both), the smaller and both
// where they are equal (Smaller), the smaller canceled and the larger lowered by its size
// (Decrement). Remover is said of an order resting: whatever the arriving one says; arriving, it
// prevents nothing.
enum class Prevention : std::uint8_t { None, Newest, Oldest, Both, Smaller };

// What a prevented match took of an order, as its owner is told: the shares that would have traded
// and their price, the order they would have traded with, the venue's code of what was done,
// whether this order rested, and whether the book showed the one that did. No shares: none was
// prevented of it.
struct Prevented {
    std::uint64_t qty      = 0;
    std::int64_t  price    = 0;
    std::uint64_t against  = 0;
    char          strategy = 0;
    bool          resting  = false;
    bool          shown    = false;
};

struct Order {
    std::uint64_t id;
    Side          side;
    std::int64_t  price;   // in ticks
    std::uint64_t qty;
    Lifetime      lifetime = Lifetime::Session;   // how long it lives, as its time in force means
    bool          shown = true;   // does the book show it: a hidden one rests and trades unseen, and what never rested was never shown
    Cross         only = Cross::None;   // the one cross it trades in, or none: it trades as it arrives and rests
    Peg           peg = Peg::None;   // the reference price it follows, where it is pegged: its price is then the engine's
    std::int64_t  limit = 0;   // a pegged order's limit, no further than which it follows - the market's where it has none
    std::int64_t  offset = 0;   // its difference from the price it follows, where it follows a side of the book
    std::int64_t  expires = 0;   // when it expires by a time of its own, in nanoseconds since the epoch: a GTT order's
    Instruction   instruction = Instruction::Unrouted;   // how it is handled beside its type
    std::uint64_t min_qty = 0;   // the fewest shares it trades at a time, where it names any: a Minimum Quantity order
    bool          post_only = false;   // does it only post: it trades as it arrives only where that betters its limit by an increment
    bool          trade_now = false;   // resting unseen and locked by an order that posts, does it take it: Nasdaq's Trade Now
    bool          fixed_peg = false;   // pegged to the midpoint, priced by it once and canceled once it moves: a Fixed Midpoint Peg
    bool          short_sale = false;   // is it a short sale, held to the short sale price test while its security is under one
    std::uint64_t group = 0;   // whose it is: two orders of one group, not 0, do not trade with each other
    Prevention    prevention = Prevention::None;   // what is done of two such orders that would trade, as the arriving one says
    Prevented     prevented{};   // what a prevented match took of it, on the cancel or the reduce that says so
    bool          traded_arriving = false;   // a replacement told replaced having traded as it arrived
    std::uint64_t min_named = 0;   // the minimum it named, its effective one being the lesser of that and its size: last, so no order built field by field names it
    std::int64_t  fixed_twice = 0;   // a fixed peg ranked at the midpoint: that midpoint, twice over; 0 where ranked at its limit. Last, so no order built field by field names it
};

// The price a market order stands at: it trades at any price, so it is ahead of every limit on
// its side, and it is no price an auction could cross at.
constexpr std::int64_t market(Side side) {
    return side == Side::Buy ? std::numeric_limits<std::int64_t>::max() : std::numeric_limits<std::int64_t>::min();
}

struct Trade {
    std::uint64_t aggressor_id;
    std::uint64_t resting_id;
    std::int64_t  price;    // resting (passive) price
    std::uint64_t qty;
    std::uint64_t match_id; // numbers the fill, shared by both sides of it
    // The auction this trade ended. An uncross has no aggressor: both sides waited for it, so
    // aggressor_id is the buy side and resting_id the sell side, and price is the one it crossed at.
    Cross         cross = Cross::None;
    bool          resting_shown   = true;    // did the book show the resting side
    bool          aggressor_shown = false;   // and the aggressor: only one that rested was, as both sides of an uncross did
    std::uint64_t replaced = 0;   // the order a replacement replaced, on its first fill as it arrives where the book showed that order; 0 on any other
    Instruction   aggressor_instruction = Instruction::Unrouted;   // how the order that arrived and took it is handled beside its type; an uncross has none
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
            for (const auto& [level, orders] : asks_) { if (level > order.price) break; if (!in_price_band(level)) continue; for (const auto& o : orders) if (!prevents(order, o)) there += o.qty; }
        } else {
            for (const auto& [level, orders] : bids_) { if (level < order.price) break; if (!in_price_band(level)) continue; for (const auto& o : orders) if (!prevents(order, o)) there += o.qty; }
        }
        return there >= order.qty;
    }

    void on_new_order(Order order) {
        if (order.lifetime != Lifetime::Immediate) permit(order);   // a short sale under the test is taken at its Permitted Price
        if (replacing_ == 0) on_accepted_(taken(order));   // taken, before anything it makes of it - a replacement is said as the replace
        if (order.lifetime == Lifetime::Immediate) permit(order);   // an IOC one trades at a Permitted Price and higher, and is not repriced
        repeg();   // the book's pegged orders follow the midpoint as it stands before this one
        if (order.peg != Peg::None) {
            order.shown = false;   // a pegged order is never shown
            const auto price = pegged(order, quote());
            if (!price) {   // no midpoint to follow: it waits out of the book, or goes, where it is never to rest
                if (order.fixed_peg) { on_eliminated_(order); return; }   // a fixed peg with no midpoint to be priced by is canceled as it arrives
                if (order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole) { on_eliminated_(order); return; }
                parked_.push_back(order);
                pegged_.push_back(order.id);
                return;
            }
            order.price = *price;
            if (order.fixed_peg) fix(order, reference_twice());   // priced once: what it was ranked by is kept
        }
        settle_bands();   // the reference as it stands as this order arrives
        const bool banded_out = beyond_band(order);   // priced beyond a price band: it trades only within the bands
        if (banded_out && !(order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole || order.price == market(order.side)) && !order.shown) {   // a limit order not shown canceled as it arrives, untraded
            order.shown = false;   // it never rested, so it was never shown
            if (replacing_ != 0) { replaced(order); }   // a replacement: its replace told first
            on_eliminated_(order);
            return;
        }

        if (order.lifetime == Lifetime::Whole && !whole(order)) { order.shown = false; on_eliminated_(order); return; }   // in full or not at all
        order.min_named = order.min_qty;   // the minimum it names, which a lowered replace is held to
        order.min_qty = std::min(order.min_qty, order.qty);   // its effective minimum: the lesser of the minimum it names and its size, as it is entered or replaced
        if (order.min_qty > 0) {
            if (order.shown) order.lifetime = Lifetime::Immediate;   // one marked to be displayed is taken as IOC (Rule 4703(e))
            order.shown = false;   // and none is ever displayed
            const bool met = order.side == Side::Buy
                ? available(order, asks_, [&](std::int64_t level) { return level <= order.price; }) >= order.min_qty
                : available(order, bids_, [&](std::int64_t level) { return level >= order.price; }) >= order.min_qty;
            if (!met) {
                if (order.lifetime == Lifetime::Immediate) { on_eliminated_(order); return; }
                order.price = passive(order);
                rest(order);
                return;
            }
        }
        const std::int64_t reach = order.post_only ? improving(order) : order.price;   // a post-only order trades only where that betters its limit by an increment
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level <= reach && in_price_band(level); });
        else
            cross(order, bids_, [&](std::int64_t level) { return level >= reach && in_price_band(level); });
        if (order.post_only && order.qty > 0) order.price = posting(order);   // what is left posts, inside what the book shows
        if (banded_out && order.qty > 0 && !(order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole || order.price == market(order.side))) {
            order.price = order.side == Side::Buy ? ticks_.below(band_upper_) : ticks_.above(band_lower_);   // a shown limit order posted at the band - at the nearest price its increments permit within it - keeping its own limit (Enter.BeyondPriceBand Reprice)
        }

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole || order.price == market(order.side)) {
            order.shown = false;   // never to rest, so never shown: what is left goes
            if (replacing_ != 0) { replaced(order); }   // a replacement that traded nothing: its replace told first
            on_eliminated_(order);
        }
        else {
            rest(order);
            if (order.post_only) trade_now(order.side);   // what rests unseen across from it with Trade Now, locked by a post-only order, takes it
        }
    }

    // Remove a resting order by id, telling the owner what left the book. Returns true if it was found.
    // Every order the engine holds, one at a time, and where it holds it: 'B' on the book, bids from
    // the best down and then asks from the best up, each price in time order; 'H' held apart for
    // an auction; 'P' a pegged order with nothing to follow, out of the book;
    // 'Q' a pegged order queued until the open; 'W' waiting for the one cross it is for.
    template <typename Visit>
    void each(Visit visit) const {
        for (const auto& [level, orders] : bids_) for (const Order& o : orders) visit(o, 'B');
        for (const auto& [level, orders] : asks_) for (const Order& o : orders) visit(o, 'B');
        for (const auto& [level, orders] : held_bids_) for (const Order& o : orders) visit(o, 'H');
        for (const auto& [level, orders] : held_asks_) for (const Order& o : orders) visit(o, 'H');
        for (const Order& o : parked_) visit(o, 'P');
        for (const Order& o : queued_pegs_) visit(o, 'Q');
        for (const Order& o : waiting_) visit(o, 'W');
    }


    // How much would trade with an arriving order at its price or better: every order there it is
    // not too small for.
    template <typename Book, typename Crosses>
    std::uint64_t available(const Order& in, const Book& opposite, Crosses crosses) const {
        std::uint64_t there = 0;
        for (const auto& [level, orders] : opposite) {
            if (!crosses(level)) break;
            for (const auto& o : orders) if (o.min_qty <= in.qty && !prevents(in, o)) there += o.qty;
        }
        return there;
    }

    // An order whose minimum is not met as it arrives posts unseen at its price - or, where that
    // would cross the book, a tick short of the best price on the other side: it may not rest
    // crossing it. Nasdaq reprices so where each order must meet the minimum (Rule 4703(e)); one
    // tick of the engine's price is the simulator's increment, not Nasdaq's.
    std::int64_t passive(const Order& o) const {
        if (o.side == Side::Buy) return asks_.empty() || asks_.begin()->first > o.price ? o.price : asks_.begin()->first - 1;
        return bids_.empty() || bids_.begin()->first < o.price ? o.price : bids_.begin()->first + 1;
    }

    // A Minimum Quantity order takes no part in a cross, nor in its price (Rule 4703(e)): set aside
    // while the cross is made.
    std::deque<Order> set_aside() {
        std::deque<Order> aside;
        const auto take = [&](auto& book) {
            for (auto level = book.begin(); level != book.end(); ) {
                auto& queue = level->second;
                for (auto at = queue.begin(); at != queue.end(); ) {
                    if (at->min_qty == 0) { ++at; continue; }
                    aside.push_back(*at);
                    at = queue.erase(at);
                }
                if (queue.empty()) level = book.erase(level);
                else ++level;
            }
        };
        take(bids_);
        take(asks_);
        return aside;
    }

    // And rejoins the book once it is done, behind what rests at its price: it loses its place in
    // time there, which Nasdaq's book would not.
    void rejoin(const std::deque<Order>& aside) {
        for (const Order& o : aside) {
            if (o.side == Side::Buy) place(bids_[o.price], o);
            else                     place(asks_[o.price], o);
        }
    }
    // A halt's auction leaves out what the book held unseen as it halted - its non-displayed orders,
    // pegged ones among them: set aside, before the auction's own orders join the book, while the
    // cross is made.
    std::deque<Order> set_aside_unseen() {
        std::deque<Order> aside;
        const auto take = [&](auto& book) {
            for (auto level = book.begin(); level != book.end(); ) {
                auto& queue = level->second;
                for (auto at = queue.begin(); at != queue.end(); ) {
                    if (at->shown) { ++at; continue; }
                    aside.push_back(*at);
                    at = queue.erase(at);
                }
                if (queue.empty()) level = book.erase(level);
                else ++level;
            }
        };
        take(bids_);
        take(asks_);
        return aside;
    }


    // Are an arriving order and a resting one kept from trading with each other: of one group, the
    // resting one kept from any and the arriving one saying what is done of them?
    bool prevents(const Order& in, const Order& resting) const {
        if (in.group == 0 || in.group != resting.group) return false;
        if (resting.prevention == Prevention::None || in.prevention == Prevention::None) return false;
        return true;
    }

    // What a prevented match takes of an order, told its owner: all that is left of it, as a cancel. An arriving order never rested, so the book never showed it.
    void prevented(Order order, std::uint64_t taken, std::uint64_t would, std::int64_t price, const Order& remover, std::uint64_t against, bool resting, bool shown) {
        order.prevented = Prevented{ would, price, against, 0, resting, shown };
        if (!resting) order.shown = false;
        (void)taken; (void)remover;
        on_canceled_(order);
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


    // Does a level hold an order the book shows?
    static bool level_shown(const std::deque<Order>& orders) {
        for (const Order& resting : orders) {
            if (resting.shown) return true;
        }
        return false;
    }
    // The worst price a post-only order trades at as it arrives (Enter.PostOnlyRemoval ImprovesQuote): priced below
    // 10000, in the engine's prices, whatever its limit reaches; otherwise only what betters by an increment the less
    // aggressive of its limit and the best price the book shows across from it, the book standing for the quotation.
    std::int64_t improving(const Order& o) const {
        if (o.price == market(o.side)) return o.price;   // unpriced: it has no limit to better
        if (o.price < 10000) return o.price;   // priced below the amount: it takes what its limit reaches
        std::int64_t against = o.price;
        if (o.side == Side::Buy) {
            for (const auto& [level, orders] : asks_) {
                if (level >= against) break;
                if (!level_shown(orders)) continue;
                against = level;   // the best offer the book shows, better than its limit
                break;
            }
            return against - ticks_.at(against).second;
        }
        for (const auto& [level, orders] : bids_) {
            if (level <= against) break;
            if (!level_shown(orders)) continue;
            against = level;   // the best bid the book shows, better than its limit
            break;
        }
        return against + ticks_.at(against).second;
    }

    // Would a post-only order trade as it arrives: does anything rest an increment better than its limit?
    bool trading(const Order& o) const {
        const std::int64_t reach = improving(o);
        return o.side == Side::Buy ? !asks_.empty() && asks_.begin()->first <= reach
                                   : !bids_.empty() && bids_.begin()->first >= reach;
    }

    // An order as its owner is told it was taken: a post-only one that trades nothing as it arrives
    // is taken at the price it posts at, which may better the one it was entered with (OUCH 5.0:
    // "the accepted price could potentially be different than the entered price if the order was
    // re-priced by the exchange on entry"). One that trades first is taken as entered; what is left
    // of it posts as any post-only order does, and its owner is not told the price it posts at.
    Order taken(const Order& o) const {
        Order as = o;
        if (o.post_only && !trading(o)) as.price = posting(o);
        return as;
    }

    // The price what is left of a post-only order posts at: its limit, or - where that would lock or
    // cross an order the book shows - the tick next inside the best such order. Orders the book
    // does not show are not in its way, and it may rest locking them.
    std::int64_t posting(const Order& o) const {
        if (o.price == market(o.side)) return o.price;
        if (o.side == Side::Buy) {
            for (const auto& [level, orders] : asks_) {
                if (level > o.price) break;
                if (std::none_of(orders.begin(), orders.end(), [](const Order& resting) { return resting.shown; })) continue;
                return ticks_.below(level - 1);
            }
        } else {
            for (const auto& [level, orders] : bids_) {
                if (level < o.price) break;
                if (std::none_of(orders.begin(), orders.end(), [](const Order& resting) { return resting.shown; })) continue;
                return ticks_.above(level + 1);
            }
        }
        return o.price;
    }

    // Trade Now (Nasdaq Equity 4, Rule 4703(m)): "a resting Order that is locked or crossed, as
    // applicable, at its non-displayed price by the posted price of an incoming Displayed Order ...
    // or another Order or Orders" executes "against a locking or crossing Order(s) as a liquidity
    // taker automatically when such Orders become marketable", and "Any remaining shares of the
    // resting Order will remain posted on the Nasdaq Book with the same priority". Looked for as an
    // order posts: each order the book does not show on the other side that carries the attribute,
    // best price first and in time order, crosses what now rests at its price or better - where it
    // names a minimum, only once that much is there - at the prices of the orders it takes.
    // JUDGEMENT: it is looked for only as an order entered posts, not as one is priced anew.
    void trade_now(Side posted) {
        if (posted == Side::Sell) take_now(bids_, asks_, [](std::int64_t limit, std::int64_t level) { return level <= limit; });
        else                      take_now(asks_, bids_, [](std::int64_t limit, std::int64_t level) { return level >= limit; });
    }

    template <typename Takers, typename Book, typename Reaches>
    void take_now(Takers& takers, Book& opposite, Reaches reaches) {
        for (auto level = takers.begin(); level != takers.end() && !opposite.empty() && reaches(level->first, opposite.begin()->first); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end() && !opposite.empty(); ) {
                if (!(at->trade_now || at->peg == Peg::None) || at->shown) { ++at; continue; }   // an unpegged order resting unseen carries it, whatever it states
                Order in = *at;   // it takes as an arriving order would, and stays where it rests
                const std::int64_t limit = in.price;
                const auto crosses = [&](std::int64_t price) { return reaches(limit, price); };
                if (in.min_qty > 0 && available(in, opposite, crosses) < in.min_qty) { ++at; continue; }   // not yet as much as its minimum
                cross(in, opposite, crosses);
                at->qty = in.qty;
                at->min_qty = std::min(at->min_qty, at->qty);   // fewer left than its minimum: what is left is its minimum
                if (at->qty == 0) at = queue.erase(at);
                else ++at;
            }
            if (queue.empty()) level = takers.erase(level);
            else ++level;
        }
    }

    // Is the security under the Short Sale Price Test: as the venue declares it as the day starts, or as a trade at or
    // below its trigger puts it under the test during the day.
    void restricted(bool on) { restricted_ = on; }
    bool restricted() const { return restricted_; }

    // The Short Sale Price Test (Nasdaq Equity 4, Rule 4763(b), (e)): a short sale neither trades nor
    // is shown at or below the best bid the book shows, so one priced there - or unpriced - is priced
    // an increment above it, its Permitted Price. One exempt from the test is not a short sale here.
    void permit(Order& order) const {
        if (!restricted_ || !order.short_sale || order.side != Side::Sell) return;
        for (const auto& [level, orders] : bids_) {
            if (level == market(Side::Buy)) continue;
            if (std::none_of(orders.begin(), orders.end(), [](const Order& resting) { return resting.shown; })) continue;
            const std::int64_t permitted = ticks_.above(level + 1);
            if (order.price < permitted) order.price = permitted;
            return;
        }
    }
    // A cancel of an order on the book that trades on, not of one an auction collects apart: what
    // the auction holds is locked in. Returns false, and nothing changes, for one it holds.
    bool on_cancel_trading(std::uint64_t id) {
        Order removed{};
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed) && !unparked(id, removed) && !unqueued(id, removed) && !waited(id, removed)) return false;
        on_canceled_(removed);
        return true;
    }

    // A replace of an order on the book that trades on, raised as one; one an auction holds apart is
    // locked in, and refused. Returns false, and nothing changes, for one it holds.
    bool take_replaced_trading(std::uint64_t id) {
        Order removed{};
        replaced_waiting_ = false;
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed) && !unparked(id, removed) && !unqueued(id, removed)) {
            if (!waited(id, removed)) return false;   // nor waiting aside for its cross
            replaced_waiting_ = true;
        }
        replacing_ = id;
        expires_replaced_ = removed.expires;
        told_replaced_ = removed.shown ? id : 0;   // named on the replacement's first fill as it arrives, where the book showed it
        return true;
    }    bool on_cancel(std::uint64_t id) {
        Order removed{};
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed) && !erase(held_bids_, id, removed) && !erase(held_asks_, id, removed) && !unparked(id, removed) && !unqueued(id, removed) && !waited(id, removed)) return false;
        on_canceled_(removed);
        return true;
    }

    // A replace that only lowers a resting order's quantity, at the price it rests at: it keeps
    // its place, under the id it is now given. The owner hears what any replace tells it - the
    // order under its old id left, and under its new one rests. False, and nothing changes, when
    // no such order rests at that price or the replace does more than lower it.
    bool lower(std::uint64_t id, std::uint64_t now, std::int64_t price, std::uint64_t qty, const Order& by) {
        return lowered(bids_, id, now, price, qty, by) || lowered(asks_, id, now, price, qty, by);
    }

    // A replace, raised as one event: the order replaced, as what of it now rests. Its old order is
    // taken out without a word, and the replacement given as the phase it arrives in gives an
    // order; where it rests, that rest is the replace. Returns false, and nothing changes, when no
    // such order rests.
    bool take_replaced(std::uint64_t id) {
        Order removed{};
        replaced_waiting_ = false;
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed) && !erase(held_bids_, id, removed) && !erase(held_asks_, id, removed) && !unparked(id, removed) && !unqueued(id, removed)) {
            if (!waited(id, removed)) return false;   // nor waiting aside for its cross
            replaced_waiting_ = true;
        }
        replacing_ = id;
        expires_replaced_ = removed.expires;
        told_replaced_ = removed.shown ? id : 0;   // named on the replacement's first fill as it arrives, where the book showed it
        return true;
    }

    // When the order a replace took out expires: its replacement keeps it, as IEX's ExpireTime is
    // the original's on a replace (IEX FIX Specification v2.91, p. 78).
    std::int64_t expires_replaced() const { return expires_replaced_; }

    // Was the order a replace took out waiting aside for its cross, its cross not collecting yet? Its
    // replacement then waits there again, behind what waits already, and the replace is told as one:
    // a MOC entered in the morning may be replaced before the Closing Cross collects (OUCH 5.0 refuses
    // a replace only in a cross's late period, which a phase's guard states).
    bool replaced_waiting() const { return replaced_waiting_; }
    void rewait(Order order) {
        waiting_.push_back(order);
        replaced_waiting_ = false;
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, order);
    }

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
        lapsed(held_bids_, now);
        lapsed(held_asks_, now);
        for (auto at = parked_.begin(); at != parked_.end(); ) {   // pegged, waiting for a midpoint
            if (at->lifetime != Lifetime::Timed || at->expires > now) { ++at; continue; }
            const Order gone = *at;
            at = parked_.erase(at);
            on_eliminated_(gone);
        }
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
        expired(held_bids_, lifetime);
        expired(held_asks_, lifetime);
        for (auto at = waiting_.begin(); at != waiting_.end(); ) {   // waiting for a cross that never came
            if (at->lifetime != lifetime) { ++at; continue; }
            const Order gone = *at;
            at = waiting_.erase(at);
            on_eliminated_(gone);
        }
        for (auto at = parked_.begin(); at != parked_.end(); ) {   // pegged, waiting for a midpoint
            if (at->lifetime != lifetime) { ++at; continue; }
            const Order gone = *at;
            at = parked_.erase(at);
            on_eliminated_(gone);
        }
        for (auto at = queued_pegs_.begin(); at != queued_pegs_.end(); ) {   // pegged, queued until the open
            if (at->lifetime != lifetime) { ++at; continue; }
            const Order gone = *at;
            at = queued_pegs_.erase(at);
            on_eliminated_(gone);
        }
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

    // The end of the hours a pegged order follows the midpoint in: every pegged order leaves the
    // book, whatever its lifetime, eliminated as one never to rest is, its owner told of each.
    void expire_pegged() {
        unpegged(bids_);
        unpegged(asks_);
        unpegged(held_bids_);
        unpegged(held_asks_);
        for (const Order& gone : parked_) on_eliminated_(gone);   // pegged, waiting for a midpoint
        parked_.clear();
        for (const Order& gone : queued_pegs_) on_eliminated_(gone);   // pegged, queued until the open
        queued_pegs_.clear();
        pegged_.clear();
    }

    template <typename Book>
    void unpegged(Book& book) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->peg == Peg::None) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // The end of the hours an order of this instruction trades in: every one leaves the book,
    // whatever its lifetime, eliminated as one never to rest is, its owner told of each.
    void expire_instructed(Instruction instruction) {
        instructed(bids_, instruction);
        instructed(asks_, instruction);
        instructed(held_bids_, instruction);
        instructed(held_asks_, instruction);
        uninstructed(waiting_, instruction);   // waiting for its cross
        uninstructed(parked_, instruction);   // pegged, waiting for a midpoint
        uninstructed(queued_pegs_, instruction);   // pegged, queued until the open
    }

    template <typename Book>
    void instructed(Book& book, Instruction instruction) {
        for (auto level = book.begin(); level != book.end(); ) {
            uninstructed(level->second, instruction);
            if (level->second.empty()) level = book.erase(level);
            else ++level;
        }
    }

    void uninstructed(std::deque<Order>& queue, Instruction instruction) {
        for (auto at = queue.begin(); at != queue.end(); ) {
            if (at->instruction != instruction) { ++at; continue; }
            const Order gone = *at;
            at = queue.erase(at);
            on_eliminated_(gone);
        }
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

    // An order for one cross alone, before that cross collects: taken, and held aside, where nothing
    // trades with it and the book does not show it.
    void wait(Order order) {
        on_accepted_(order);
        waiting_.push_back(order);
    }

    // A cross collects: every order waiting for it joins the book, uncrossed, in the order it came.
    void join(Cross cross) {
        for (auto at = waiting_.begin(); at != waiting_.end(); ) {
            if (at->only != cross) { ++at; continue; }
            keep(*at);
            at = waiting_.erase(at);
        }
    }

    // A cross completes: what is left of each order for it alone is eliminated - OUCH 5.0's "any
    // unexecuted portion of this order will automatically be canceled immediately after the cross
    // completes". The opening and the closing cross are done for the day; a halt's may come again.
    void ended(Cross cross) {
        if (cross != Cross::Intraday) done_[static_cast<std::size_t>(cross)] = true;
        alone(bids_, cross);
        alone(asks_, cross);
    }

    // Is a cross done for the day, so an order for it alone has nothing left to trade in?
    bool done(Cross cross) const { return done_[static_cast<std::size_t>(cross)]; }

    template <typename Book>
    void alone(Book& book, Cross cross) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->only != cross) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // Take an order out of those waiting aside. Returns true if it was there.
    bool waited(std::uint64_t id, Order& removed) {
        for (auto at = waiting_.begin(); at != waiting_.end(); ++at) {
            if (at->id != id) continue;
            removed = *at;
            waiting_.erase(at);
            return true;
        }
        return false;
    }

    // A cross that will not come for the book, as its day says: every order for it alone, waiting
    // aside or held for it, leaves the book, eliminated, and the cross is
    // done for the day, so an order for it arriving later is refused - an orderbook halted through
    // the Opening Cross takes no part in it.
    void expire_cross(Cross cross) {
        if (cross != Cross::Intraday) done_[static_cast<std::size_t>(cross)] = true;
        for (auto at = waiting_.begin(); at != waiting_.end(); ) {
            if (at->only != cross) { ++at; continue; }
            const Order gone = *at;
            at = waiting_.erase(at);
            on_eliminated_(gone);
        }
        forgone(bids_, cross);
        forgone(asks_, cross);
        forgone(held_bids_, cross);
        forgone(held_asks_, cross);
    }

    template <typename Book>
    void forgone(Book& book, Cross cross) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->only != cross) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // The best limit price the book trading on has on a side, of what it shows where it hides some, its
    // market orders aside; none where it has none - what a cross's benchmark or price test measures from:
    // Nasdaq's "Nasdaq best bid ... or Nasdaq best offer" (Equity 4, Rule 4752(d)(2)(F)(iii)).
    std::optional<std::int64_t> quoted(Side side) const {
        if (side == Side::Buy) {
            for (const auto& [level, orders] : bids_) { if (level != market(Side::Buy) && std::any_of(orders.begin(), orders.end(), [](const Order& o) { return o.shown; })) return level; }
            return std::nullopt;
        }
        for (const auto& [level, orders] : asks_) { if (level != market(Side::Sell) && std::any_of(orders.begin(), orders.end(), [](const Order& o) { return o.shown; })) return level; }
        return std::nullopt;
    }

    // The shares of market orders on a side that a cross would leave unexecuted at what it would cross
    // at: a market order comes before every price on its side, so those beyond the shares the cross
    // would match - all of them where nothing would cross. Nasdaq's "all market orders would not be
    // executed in the cross" (Equity 4, Rule 4120(b)(4)(A)(i)a.5.b) and its Market Order Imbalance, "the
    // number of shares of Eligible Interest entered through market orders that would not be matched with
    // other order shares" (Rule 4753(a)(2)).
    std::uint64_t market_left(Side side, const Indicative& at) const {
        std::uint64_t shares = 0;
        if (side == Side::Buy) {
            for (const auto* book : { &bids_, &held_bids_ }) { const auto level = book->find(market(Side::Buy)); if (level == book->end()) continue; for (const auto& o : level->second) shares += (o.min_qty > 0 ? 0 : o.qty); }
        } else {
            for (const auto* book : { &asks_, &held_asks_ }) { const auto level = book->find(market(Side::Sell)); if (level == book->end()) continue; for (const auto& o : level->second) shares += (o.min_qty > 0 ? 0 : o.qty); }
        }
        return shares > at.qty ? shares - at.qty : 0;
    }

    // The ticks this book's prices step by - its instrument's tick table - which an auction's
    // average is rounded to and a market order sweeps through. A book handed none steps by one.
    void ticked(Ticks ticks) { ticks_ = std::move(ticks); }

    // The Limit Up-Limit Down price bands (Trade.PriceBandSource OwnTrades). While the day runs them - from its
    // Send.Band.Start to its Send.Band.Stop - the book works out a reference price from its own trades: the arithmetic
    // mean of their prices over the window before now, its first trade the first reference, moved only where that mean
    // has moved by the move or more from it and it has stood the hold; no trade in the window leaves it as it is (the
    // Plan to Address Extraordinary Market Volatility, Sections V(A)-(C)). The bands are the Percentage Parameter
    // either side of it, which the listing's tier and previous close choose (Appendix A); a listing stating neither
    // keeps none. Its own trades stand in for the consolidated tape's, as its best bid and offer stand in for the NBBO.

    // The window the reference is the mean over, and the hold it stands, in nanoseconds of the venue's time: a run's own,
    // where it sets them over the venue's.
    void band_times(std::int64_t window, std::int64_t hold) {
        band_window_ = window;
        band_hold_ = hold;
    }

    // The listing's tier and previous close, the prices its Percentage Parameter is chosen and capped by, and the amount
    // its bands are rounded to the nearest multiple of, in its own price units: as its instrument store says them. A tier other than 1 or 2, or no close, keeps no band.
    void band_listed(std::int64_t tier, std::int64_t close, std::int64_t high_above, std::int64_t middle_from, std::int64_t low_amount, std::int64_t rounding) {
        band_tier_ = tier;
        band_close_ = close;
        band_high_above_ = high_above;
        band_middle_from_ = middle_from;
        band_low_amount_ = low_amount;
        band_rounding_ = rounding;
        rebound();
    }

    // The day starts the bands: the next trade is the first reference - the opening or reopening price where an
    // auction crosses as they start.
    void band_start(std::int64_t now) {
        band_now_ = now;
        banding_ = true;
        band_reference_ = 0;
        band_since_ = now;
        band_trades_.clear();
        limited_ = false;
        rebound();
    }

    // And stops them: none is kept until it starts them again.
    void band_stop() {
        banding_ = false;
        band_reference_ = 0;
        band_trades_.clear();
        limited_ = false;
        rebound();
    }

    // The venue's time, as the day hands it with each message: what a trade is timed at.
    void band_at(std::int64_t now) {
        limit_stated(now);   // whether the book, as the last message left it, is in a Limit State
    }

    // The venue's time come, a tick of the day's clock: the reference worked out again.
    void band_clock(std::int64_t now) {
        limit_stated(now);
        settle_bands();
    }

    // A trade of the book's, as its owner hears it: each fill one of the prices the reference is the mean of.
    void band_traded(std::int64_t price) {
        if (banding_) band_trades_.emplace_back(band_now_, price);
    }

    // The reference and the bands as they stand; the market's widest where the book keeps none.
    std::int64_t band_reference() const { return band_reference_; }
    std::int64_t band_lower() const { return band_lower_; }
    std::int64_t band_upper() const { return band_upper_; }

    // May the book trade at a price: is it within the bands?
    bool in_price_band(std::int64_t level) const { return level >= band_lower_ && level <= band_upper_; }

    // Is an order priced beyond a band: a buy above the upper, a sell below the lower? A market order is, while there are bands.
    bool beyond_band(const Order& o) const { return o.side == Side::Buy ? o.price > band_upper_ : o.price < band_lower_; }

    // The reference worked out as things stand now: the mean of the trades in the window, where it is the first or has
    // moved by the move or more from one that has stood the hold; and where it moves, the bands with it, and every order
    // they moved past canceled.
    void settle_bands() {
        if (!banding_ || limited_) return;   // in a Limit State the reference and the bands stand as they are
        while (!band_trades_.empty() && band_trades_.front().first <= band_now_ - band_window_) band_trades_.pop_front();
        if (band_trades_.empty()) return;   // no trade in the window: the reference stays
        std::int64_t sum = 0;
        for (const auto& traded : band_trades_) sum += traded.second;
        const std::int64_t count = static_cast<std::int64_t>(band_trades_.size());
        const std::int64_t mean = (sum + count / 2) / count;
        if (band_reference_ != 0) {
            if (band_now_ - band_since_ < band_hold_) return;   // a reference stands its hold
            const std::int64_t moved = mean > band_reference_ ? mean - band_reference_ : band_reference_ - mean;
            if (moved * 10000 < band_move_ * band_reference_) return;   // and moves only by the move or more
        }
        band_reference_ = mean;
        band_since_ = band_now_;
        rebound();
        restrain();
    }

    // The bands about the reference: the Percentage Parameter either side of it - above the high price, the tier's; from
    // the middle price to it, the middle one; below it, the lesser of the low amount and the low one - each rounded to the
    // nearest multiple of the rounding, half of one up, and never past the reference to its other side. None where there is
    // no reference, or the listing states no tier, no close or no amounts to keep a band by.
    void rebound() {
        if (!banding_ || band_reference_ <= 0 || (band_tier_ != 1 && band_tier_ != 2) || band_close_ <= 0 || band_rounding_ <= 0) {
            band_lower_ = std::numeric_limits<std::int64_t>::min();
            band_upper_ = std::numeric_limits<std::int64_t>::max();
            return;
        }
        // in ten thousandths of a price unit, as the parameters are hundredths of a percent: nothing is lost before the rounding
        std::int64_t width = 0;
        if (band_close_ > band_high_above_) width = band_reference_ * (band_tier_ == 1 ? 500 : 1000);
        else if (band_close_ >= band_middle_from_) width = band_reference_ * 2000;
        else width = std::min(band_low_amount_ * 10000, band_reference_ * 7500);
        band_lower_ = std::min(band_rounded(band_reference_ * 10000 - width), band_reference_);
        band_upper_ = std::max(band_rounded(band_reference_ * 10000 + width), band_reference_);
    }

    // A price, given in ten thousandths of a unit, rounded to the nearest multiple of the rounding, half of one up; 0 where it is below 0.
    std::int64_t band_rounded(std::int64_t price) const {
        const std::int64_t multiple = band_rounding_ * 10000;
        return price <= 0 ? 0 : (price + multiple / 2) / multiple * band_rounding_;
    }

    // Every order resting beyond a band the reference moved past - a bid above the upper, an offer below the lower -
    // canceled, its owner told. Repricing a shown one to the band instead is not built.
    void restrain() {
        for (auto level = bids_.begin(); level != bids_.end() && level->first > band_upper_; ) {
            if (level->first == market(Side::Buy)) { ++level; continue; }   // a market order states no price
            const std::deque<Order> gone = std::move(level->second);
            level = bids_.erase(level);
            for (const Order& o : gone) on_eliminated_(o);
        }
        for (auto level = asks_.begin(); level != asks_.end() && level->first < band_lower_; ) {
            if (level->first == market(Side::Sell)) { ++level; continue; }
            const std::deque<Order> gone = std::move(level->second);
            level = asks_.erase(level);
            for (const Order& o : gone) on_eliminated_(o);
        }
        // and every one not shown that they leave outside them the other way: a bid below the lower, an offer above the upper
        for (auto level = bids_.begin(); level != bids_.end(); ) {
            if (level->first >= band_lower_) { ++level; continue; }
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->shown) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = bids_.erase(level);
            else ++level;
        }
        for (auto level = asks_.begin(); level != asks_.end(); ) {
            if (level->first <= band_upper_) { ++level; continue; }
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->shown) { ++at; continue; }
                const Order gone = *at;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = asks_.erase(level);
            else ++level;
        }
    }

    // How long a Limit State lasts before trading is paused, in nanoseconds of the venue's time: a run's own, where it sets
    // it over the venue's.
    void limit_state_length(std::int64_t length) { limit_length_ = length; }

    // Is the book in a Limit State, its best shown bid at the upper price band or its best shown offer at the lower; and has
    // it been for its whole length, so that trading is to be paused?
    bool limit_state() const { return limited_; }
    bool limit_state_held() const { return limited_ && band_now_ - limited_since_ >= limit_length_; }

    // Whether the book, as the last message left it, is in a Limit State, asked as the venue's time moves on: one is entered
    // at that message's time, and where one is left the bands are worked out again from the trades in the window.
    void limit_stated(std::int64_t now) {
        const bool was = limited_;
        limited_ = at_price_band();
        if (limited_ && !was) limited_since_ = band_now_;
        band_now_ = now;
        if (!was || limited_ || !banding_) return;
        while (!band_trades_.empty() && band_trades_.front().first <= band_now_ - band_window_) band_trades_.pop_front();
        if (band_trades_.empty()) return;   // no trade in the window: the reference stays
        std::int64_t sum = 0;
        for (const auto& traded : band_trades_) sum += traded.second;
        const std::int64_t count = static_cast<std::int64_t>(band_trades_.size());
        refer((sum + count / 2) / count);
    }

    // Does the best shown bid stand at the upper price band, or the best shown offer at the lower, not crossing the other side?
    bool at_price_band() {
        if (!banding_ || band_upper_ == std::numeric_limits<std::int64_t>::max()) return false;
        const auto bid = quoted(Side::Buy), offer = quoted(Side::Sell);
        if (bid && *bid == band_upper_ && (!offer || *offer > *bid)) { limited_upper_ = true; return true; }
        if (offer && *offer == band_lower_ && (!bid || *bid < *offer)) { limited_upper_ = false; return true; }
        return false;
    }

    // The reference set, the bands with it, and every order they moved past canceled.
    void refer(std::int64_t reference) {
        band_reference_ = reference;
        band_since_ = band_now_;
        rebound();
        restrain();
    }

    // The amounts the collar is measured by, in the book's price units: the reference at or below which it reaches the low
    // amount rather than a percentage past the band, and the least a price moves from an indication to extend the auction.
    void collar_listed(std::int64_t low_at_or_below, std::int64_t low_amount, std::int64_t move_amount) {
        collar_low_at_or_below_ = low_at_or_below;
        collar_low_amount_ = low_amount;
        collar_move_amount_ = move_amount;
    }

    // A pause has started, while the bands still stand: the collar from the far band to past the one whose Limit State it was.
    void collar_start() {
        collaring_ = true;
        collar_extension_ = 0;
        collar_indicated_.clear();
        collar_reference_ = limited_upper_ ? band_upper_ : band_lower_;
        collar_step_ = collar_reference_ <= collar_low_at_or_below_ ? collar_low_amount_ : collar_reference_ * 500 / 10000;
        collar_upper_ = limited_upper_ ? ticks_.below(collar_reference_ + collar_step_) : band_upper_;
        collar_lower_ = limited_upper_ ? band_lower_ : ticks_.above(std::max<std::int64_t>(collar_reference_ - collar_step_, 0));
    }

    // What the auction would cross at, told: the last 15 kept, which the price it would cross at is compared with.
    void collar_indicated(const Indicative& at) {
        if (!collaring_ || at.qty == 0) return;
        collar_indicated_.push_back(at.price);
        if (collar_indicated_.size() > 15) collar_indicated_.pop_front();
    }

    // Would the auction cross outside its collar, or at a price market orders leave undecided - "an indeterminable auction price
    // due to a market order imbalance"? One crossing nothing is at no price, and is neither.
    bool beyond_collar(const Indicative& at) const {
        return collaring_ && at.qty > 0 && (below_collar(at) || above_collar(at));
    }
    bool below_collar(const Indicative& at) const { return at.price < collar_lower_ || market_left(Side::Sell, at) > 0; }
    bool above_collar(const Indicative& at) const { return at.price > collar_upper_ || market_left(Side::Buy, at) > 0; }

    // Has the price it would cross at moved from any of its last indications, by the greater of the percentage and the amount?
    bool collar_moved(const Indicative& at) const {
        if (!collaring_ || at.qty == 0) return false;
        for (const std::int64_t told : collar_indicated_) {
            const std::int64_t away = at.price > told ? at.price - told : told - at.price;
            if (away >= collar_move_amount_ && away * 10000 >= told * 500) return true;
        }
        return false;
    }

    // The auction is extended, and where it would cross outside its collar the collar is widened by its step on that side.
    void collar_extend(const Indicative& at) {
        ++collar_extension_;
        if (!beyond_collar(at)) return;
        if (below_collar(at)) collar_lower_ = ticks_.above(std::max<std::int64_t>(collar_lower_ - collar_step_, 0));
        else collar_upper_ = ticks_.below(collar_upper_ + collar_step_);
    }

    // The pause is over, its auction crossed. Where it crossed nothing, the reopening price is "the midpoint of those
    // quotations" trading reopens with, or without both sides "the last effective Price Band that was in a Limit State before the Trading Pause".
    void collar_stop() {
        collaring_ = false;
        if (!banding_ || !band_trades_.empty()) return;
        const auto bid = quoted(Side::Buy), offer = quoted(Side::Sell);
        refer(bid && offer ? (*bid + *offer + 1) / 2 : collar_reference_);
    }

    // What the venue says of the collar as it indicates the auction: its reference, its two prices and the extensions made;
    // none of them while no pause runs.
    std::int64_t  collar_reference() const { return collaring_ ? collar_reference_ : 0; }
    std::int64_t  collar_lower() const { return collaring_ ? collar_lower_ : 0; }
    std::int64_t  collar_upper() const { return collaring_ ? collar_upper_ : 0; }
    std::uint32_t collar_extension() const { return collaring_ ? collar_extension_ : 0; }

    // An order held without crossing: an auction collects, and nothing trades until it uncrosses.
    // The book may stand crossed while it does.
    // An order never to rest has nothing it could trade with as it arrives, so it is eliminated - the
    // simulator's reading of a time in force no venue document here states for an auction.
    void hold(Order order) { if (replacing_ == 0) on_accepted_(order); if (order.peg != Peg::None) { queue_peg(order); return; } keep(order); }

    // The price an auction would cross at now, inside the band [floor, ceiling]. Of every price an
    // order is limited to - one beyond the band at the limit it is willing at, a buy above the
    // ceiling at the ceiling and a sell below the floor at the floor; a market order has no price
    // of its own:
    //   the most quantity executable,
    //   then the least surplus left on the heavier side,
    //   then the market's pressure: the higher price when buyers are left over, the lower when
    //   sellers are,
    //   then the nearest the reference price,
    //   then the higher price.
    // Held to the venue's published indicatives rather than assumed (opening, intraday and closing;
    // band 10% of the reference, rounded in to a tick). Where two prices balance exactly, with no
    // surplus to press either way, the venue's choice between them is not this rule's.
    Indicative indicative(std::int64_t reference,
                          std::int64_t floor   = std::numeric_limits<std::int64_t>::min(),
                          std::int64_t ceiling = std::numeric_limits<std::int64_t>::max()) const {
        Indicative best{};
        auto take = [&](std::int64_t price) {
            std::uint64_t bought = 0, sold = 0;
            for (const auto* book : { &bids_, &held_bids_ }) for (const auto& [level, orders] : *book) { if (level < price) break; for (const auto& o : orders) bought += (o.min_qty > 0 ? 0 : o.qty); }
            for (const auto* book : { &asks_, &held_asks_ }) for (const auto& [level, orders] : *book) { if (level > price) break; for (const auto& o : orders) sold += (o.min_qty > 0 ? 0 : o.qty); }
            const std::uint64_t qty = std::min(bought, sold);
            if (qty == 0) return;
            const std::uint64_t surplus = bought > sold ? bought - sold : sold - bought;
            const bool buyers = bought > sold;
            const auto distance = [&](std::int64_t p) { return p > reference ? p - reference : reference - p; };
            const bool better =
                qty != best.qty         ? qty > best.qty :
                surplus != best.surplus ? surplus < best.surplus :
                surplus != 0 && buyers == best.buyers && price != best.price ? (buyers ? price > best.price : price < best.price) :
                distance(price) != distance(best.price) ? distance(price) < distance(best.price) :
                                          price > best.price;
            if (best.qty == 0 || better) best = Indicative{ price, qty, surplus, buyers };
        };
        for (const auto* side : { &bids_, &held_bids_ }) for (const auto& level : *side) {
            if (level.first != market(Side::Buy) && level.first >= floor) take(std::min(level.first, ceiling));
        }
        for (const auto* side : { &asks_, &held_asks_ }) for (const auto& level : *side) {
            if (level.first != market(Side::Sell) && level.first <= ceiling) take(std::max(level.first, floor));
        }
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
        std::deque<Order> unseen = cross == Cross::Intraday ? set_aside_unseen() : std::deque<Order>{};   // a halt's auction leaves out what rested unseen as it halted
        release();   // the auction consolidates what it collected with the book
        std::deque<Order> aside = set_aside();   // a Minimum Quantity order takes no part in a cross
        const auto at = indicative(reference, floor, ceiling);
        std::uint64_t left = at.qty;

        while (left > 0 && !bids_.empty() && !asks_.empty()) {
            auto bid = bids_.begin();
            auto ask = asks_.begin();
            if (bid->first < at.price || ask->first > at.price) break;

            Order& buy  = bid->second.front();
            Order& sell = ask->second.front();
            const std::uint64_t fill = std::min({ buy.qty, sell.qty, left });

            Trade trade{ buy.id, sell.id, at.price, fill, ++matches_, cross };
            trade.aggressor_shown = buy.shown;   // both sides rested while it collected
            trade.resting_shown   = sell.shown;
            on_trade_(trade);
            buy.qty  -= fill;
            sell.qty -= fill;
            left     -= fill;

            if (buy.qty == 0)  bid->second.pop_front();
            if (sell.qty == 0) ask->second.pop_front();
            if (bid->second.empty()) bids_.erase(bid);
            if (ask->second.empty()) asks_.erase(ask);
        }
        if (cross == Cross::Opening) open_pegs();   // the book trades on: what was queued until the open follows the midpoint
        rejoin(aside);   // and rejoins the book once it is done
        rejoin(unseen);   // what rested unseen as it halted rejoins the book too
        return at;
    }

    // An order that may trade only at one price - trade at last, at the closing auction's: it
    // crosses what rests at exactly that price, and the rest of it rests there.
    void on_new_order_at(Order order, std::int64_t price) {
        if (replacing_ == 0) on_accepted_(taken(order));   // taken, before anything it makes of it - a replacement is said as the replace
        order.price = price;
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level == price; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level == price; });

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.lifetime == Lifetime::Whole || order.price == market(order.side)) {
            order.shown = false;   // never to rest, so never shown: what is left goes
            if (replacing_ != 0) { replaced(order); }   // a replacement that traded nothing: its replace told first
            on_eliminated_(order);
        }
        else {
            rest(order);
            if (order.post_only) trade_now(order.side);   // what rests unseen across from it with Trade Now, locked by a post-only order, takes it
        }
    }

private:
    // Best opposite level first (map ordering); FIFO within a level. Generates a Trade per fill
    // until the incoming order is exhausted or the book no longer crosses. A resting Minimum
    // Quantity order trades only with an order of at least its minimum (Nasdaq Equity 4, Rule
    // 4703(e)): the arriving one passes over it, and over a level that holds only such orders.
    template <typename Book, typename Crosses>
    void cross(Order& in, Book& opposite, Crosses crosses) {
        const std::uint64_t size = in.qty;
        for (auto best = opposite.begin(); in.qty > 0 && best != opposite.end(); ) {
            if (!crosses(best->first)) break;

            auto& queue = best->second;
            for (auto at = queue.begin(); in.qty > 0 && at != queue.end(); ) {
                Order& resting = *at;
                if (resting.min_qty > size) { ++at; continue; }   // too small for its minimum
                if (prevents(in, resting)) {   // one owner's: they do not trade
                    const std::uint64_t would = std::min(in.qty, resting.qty);
                    std::uint64_t off = 0, away = 0;   // the shares the arriving order gives up, and the resting one
                    switch (in.prevention) {
                        case Prevention::Newest:    off = in.qty; break;
                        case Prevention::Oldest:    away = resting.qty; break;
                        case Prevention::Both:      off = in.qty; away = resting.qty; break;
                        case Prevention::Smaller:   off = in.qty <= resting.qty ? in.qty : 0; away = resting.qty <= in.qty ? resting.qty : 0; break;
                        default: break;
                    }
                    if (away > 0) prevented(resting, away, would, best->first, in, in.id, true, resting.shown);
                    if (off > 0)  prevented(in, off, would, best->first, in, resting.id, false, resting.shown);
                    in.qty      -= off;
                    resting.qty -= away;
                    if (resting.qty == 0) { at = queue.erase(at); continue; }
                    resting.min_qty = std::min(resting.min_qty, resting.qty);
                    ++at;
                    continue;
                }
                std::uint64_t fill = std::min(in.qty, resting.qty);
                Trade trade{ in.id, resting.id, best->first, fill, ++matches_ };
                trade.resting_shown = resting.shown;   // the aggressor was never shown: it had not rested
                if (replacing_ != 0) { trade.replaced = told_replaced_; acknowledge_replaced(in); }   // a replacement's first fill as it arrives: the replace told first, and the fill naming the order it replaced
                trade.aggressor_instruction = in.instruction;   // how the order that took it is handled beside its type
                on_trade_(trade);
                in.qty -= fill;
                resting.qty -= fill;
                resting.min_qty = std::min(resting.min_qty, resting.qty);   // fewer left than its minimum: what is left is its minimum
                if (resting.qty == 0) at = queue.erase(at);
                else ++at;
            }
            if (queue.empty()) best = opposite.erase(best);
            else ++best;
        }
    }

    void rest(const Order& o) {
        if (o.side == Side::Buy) place(bids_[o.price], o);
        else                     place(asks_[o.price], o);
        if (o.peg != Peg::None) pegged_.push_back(o.id);   // it follows the midpoint from now on
        if (replacing_ == 0) { on_rest_(o); return; }
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, o);
    }

    // An order an auction collects while the book trades on: kept apart, where nothing trades with
    // it, until the auction matches. Its owner is told it rests, as of any order held.
    void keep(const Order& o) {
        if (o.side == Side::Buy) place(held_bids_[o.price], o);
        else                     place(held_asks_[o.price], o);
        if (replacing_ == 0) { on_rest_(o); return; }
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, o);
    }

    // The auction matches: what it collected joins the book, each order behind those resting at its
    // price. IEX releases queued orders to the book in time priority (IEX FIX Specification v2.91,
    // p. 3), and an order here carries no time to rank it by against one that rested as it arrived:
    // the simulator's reading.
    void release() {
        for (const auto& [level, orders] : held_bids_) for (const Order& o : orders) place(bids_[o.price], o);
        for (const auto& [level, orders] : held_asks_) for (const Order& o : orders) place(asks_[o.price], o);
        held_bids_.clear();
        held_asks_.clear();
    }

    // The best bid and offer the book shows, each none where its side shows nothing: the book's own,
    // standing in for the NBBO a pegged order follows, of which the simulator has no source.
    struct Quote {
        std::optional<std::int64_t> bid;
        std::optional<std::int64_t> ask;
    };

    Quote quote() const {
        const auto best = [](const auto& book) -> std::optional<std::int64_t> {
            for (const auto& [level, orders] : book) {
                if (level == market(Side::Buy) || level == market(Side::Sell)) continue;   // a market order shows no price
                for (const Order& o : orders) if (o.shown) return level;
            }
            return std::nullopt;
        };
        return { best(bids_), best(asks_) };
    }

    // Where a pegged order stands, no further than its limit; none where the book shows nothing for
    // it to follow. At the midpoint: one between two prices is taken at the price away from the other
    // side - a buy's below, a sell's above - as the book's prices are whole. By the best price on its
    // own side (Near) or on the other (Far), and its difference from it: never beyond the other
    // side's best - a buy no higher than the best offer, a sell no lower than the best bid - which is
    // IEX's Offset Peg "booked at the contra-side protected quote" and its Market Peg's offset
    // "disregarded" where either would book more aggressively (IEX FIX Specification v2.91, pp. 36, 39).
    // A side's best and its difference between two increments are rounded to one: a buy's down, a sell's up.
    std::optional<std::int64_t> pegged(const Order& o, const Quote& shown) const {
        const bool buy = o.side == Side::Buy;
        const auto& own = buy ? shown.bid : shown.ask;
        const auto& other = buy ? shown.ask : shown.bid;
        const auto limited = [&](std::int64_t price) {
            if (other) price = buy ? std::min(price, *other) : std::max(price, *other);
            return buy ? std::min(price, o.limit) : std::max(price, o.limit);
        };
        switch (o.peg) {
            case Peg::Midpoint:
                if (!own || !other) return std::nullopt;
                return buy ? std::min((*own + *other) / 2, o.limit) : std::max((*own + *other + 1) / 2, o.limit);
            case Peg::Near:
                if (!own) return std::nullopt;
                return limited((buy ? ticks_.below(*own + o.offset) : ticks_.above(*own + o.offset)));
            case Peg::Far:
                if (!other) return std::nullopt;
                return limited((buy ? ticks_.below(*other + o.offset) : ticks_.above(*other + o.offset)));
            default:
                return std::nullopt;
        }
    }

    // The pegged orders follow the midpoint, each in the order it was posted. One the midpoint moves
    // leaves the book and posts again at its new price, behind what rests there - IEX gives a repriced
    // order new time priority (Rule 11.190, Supplementary Material .01) - trading first with what it
    // now reaches, as an arriving order does. One with no midpoint to follow waits out of the book.
    void repeg() {
        const auto shown = quote();
        const auto fixed_by = reference_twice();   // the midpoint a fixed peg was priced by, to be held to
        for (auto at = pegged_.begin(); at != pegged_.end(); ) {
            Order o{};
            if (!unparked(*at, o)) {
                const Order* resting = found(bids_, *at);
                if (resting == nullptr) resting = found(asks_, *at);
                if (resting == nullptr) { at = pegged_.erase(at); continue; }   // traded away, canceled or expired
                if (resting->fixed_peg) {   // never repriced: canceled once the midpoint it was ranked by moves
                    if (!unfixed(*resting, fixed_by)) { ++at; continue; }
                    if (!erase(bids_, *at, o)) erase(asks_, *at, o);
                    at = pegged_.erase(at);
                    on_eliminated_(o);
                    continue;
                }
                if (const auto price = pegged(*resting, shown); price && *price == resting->price) { ++at; continue; }
                if (!erase(bids_, *at, o)) erase(asks_, *at, o);
            }
            const auto price = pegged(o, shown);
            if (!price && o.fixed_peg) { at = pegged_.erase(at); on_eliminated_(o); continue; }   // one queued for the open with no midpoint to be priced by as it posts
            if (!price) { parked_.push_back(o); ++at; continue; }
            o.price = *price;
            if (o.fixed_peg) fix(o, fixed_by);   // priced once, as it posts
            if (o.side == Side::Buy) cross(o, asks_, [&](std::int64_t level) { return level <= o.price; });
            else                     cross(o, bids_, [&](std::int64_t level) { return level >= o.price; });
            if (o.qty == 0) { at = pegged_.erase(at); continue; }
            if (o.side == Side::Buy) place(bids_[o.price], o);
            else                     place(asks_[o.price], o);
            ++at;
        }
    }

    // Take a pegged order out of those waiting for a midpoint. Returns true if it was there.
    bool unparked(std::uint64_t id, Order& removed) {
        for (auto at = parked_.begin(); at != parked_.end(); ++at) {
            if (at->id != id) continue;
            removed = *at;
            parked_.erase(at);
            return true;
        }
        return false;
    }

    template <typename Book>
    static const Order* found(const Book& book, std::uint64_t id) {
        for (const auto& [level, orders] : book)
            for (const Order& o : orders)
                if (o.id == id) return &o;
        return nullptr;
    }

    // The midpoint a fixed peg is priced by, twice over so that half a price is kept; none where a side shows nothing.
    std::optional<std::int64_t> reference_twice() const {
        const Quote q = quote();
        if (!q.bid || !q.ask) return std::nullopt;
        return *q.bid + *q.ask;
    }

    // A fixed peg priced: ranked at the midpoint, it keeps the midpoint it was ranked at; ranked at its limit - a buy's
    // below the midpoint, a sell's above - it keeps none (0). A limit at the midpoint is ranked at the midpoint
    // (JUDGEMENT: Rule 11.190(b)(19) names a limit "equal to" the midpoint under both).
    static void fix(Order& o, std::optional<std::int64_t> twice) {
        if (!twice) return;
        const bool at_limit = o.side == Side::Buy ? *twice / 2 > o.limit : (*twice + 1) / 2 < o.limit;
        o.fixed_twice = at_limit ? 0 : *twice;
    }

    // Is a fixed peg to be canceled: ranked at the midpoint, once the midpoint moves, or none stands (JUDGEMENT: no
    // midpoint is a move from it); ranked at its limit, once the midpoint is past it - lower for a buy, higher for a sell.
    static bool unfixed(const Order& o, std::optional<std::int64_t> twice) {
        if (o.fixed_twice != 0) return !twice || *twice != o.fixed_twice;
        if (!twice) return false;
        return o.side == Side::Buy ? *twice / 2 < o.limit : (*twice + 1) / 2 > o.limit;
    }

    // A pegged order queued before the book trades on: kept out of the auction, unseen and unpriced,
    // until the opening uncross; then it follows the midpoint as one arriving would.
    void queue_peg(Order o) {
        o.shown = false;
        queued_pegs_.push_back(o);
        if (replacing_ == 0) return;
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, o);
    }

    // The opening uncross done: each pegged order queued until the open follows the midpoint, in the
    // order it came, trading first with what it reaches.
    void open_pegs() {
        for (const Order& o : queued_pegs_) {
            parked_.push_back(o);
            pegged_.push_back(o.id);
        }
        queued_pegs_.clear();
        repeg();
    }

    // Take a pegged order out of those queued until the open. Returns true if it was there.
    bool unqueued(std::uint64_t id, Order& removed) {
        for (auto at = queued_pegs_.begin(); at != queued_pegs_.end(); ++at) {
            if (at->id != id) continue;
            removed = *at;
            queued_pegs_.erase(at);
            return true;
        }
        return false;
    }

    // Where an order joins its price: by display, then time. "Equally priced Orders with a Display
    // Attribute will be ranked in time priority", ahead of those without, which rank in time among
    // themselves (Nasdaq Rule 4757(a)(1), its price/display/time algorithm). A shown order goes in
    // after the last shown one at its price, ahead of every hidden one; a hidden one goes at the back.
    template <typename Queue>
    static void place(Queue& queue, const Order& o) {
        if (!o.shown) { queue.push_back(o); return; }
        queue.insert(std::find_if(queue.begin(), queue.end(), [](const Order& resting) { return !resting.shown; }), o);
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
    bool lowered(Book& book, std::uint64_t id, std::uint64_t now, std::int64_t price, std::uint64_t qty, const Order& by) {
        (void)now;   // it keeps its own id, as Genium keeps its OrderID
        const auto level = book.find(price);
        if (level == book.end()) return false;
        for (auto& o : level->second) {
            if (o.id != id) continue;
            if (qty == 0 || qty >= o.qty) return false;
            if (o.peg != Peg::None || by.peg != Peg::None) return false;   // a pegged order's place is the engine's: it is given anew
            if (by.min_qty != o.min_named) return false;   // a minimum amended is given a new place
            o.qty = qty;
            o.min_qty = std::min(o.min_named, qty);   // its effective minimum anew: the lesser of the minimum it names and its size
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
    std::deque<Order> waiting_;               // orders for one cross alone, until it collects
    std::array<bool, 4> done_{};              // the crosses done for the day, by Cross
    bool          replaced_waiting_ = false;   // did the order a replace took out wait aside for its cross
    bool          restricted_ = false;   // is the security under the short sale price test
    std::uint64_t matches_ = 0;
    std::map<std::int64_t, std::deque<Order>, std::greater<std::int64_t>> bids_;  // best = highest
    std::map<std::int64_t, std::deque<Order>>                            asks_;  // best = lowest
    std::map<std::int64_t, std::deque<Order>, std::greater<std::int64_t>> held_bids_;  // what an auction collects, apart from the book that trades on
    std::map<std::int64_t, std::deque<Order>>                            held_asks_;
    std::deque<std::uint64_t> pegged_;   // the pegged orders, in the order they were posted, each following the midpoint
    std::deque<Order>         parked_;   // pegged orders with no midpoint to follow, waiting out of the book
    std::deque<Order>         queued_pegs_;   // pegged orders queued until the open, out of its auction
    Ticks ticks_;                                                        // the prices it steps by, an average rounded to them
    bool          banding_ = false;   // does the day run the price bands now
    std::int64_t  band_now_ = 0;   // the venue's time, as the day last handed it
    std::int64_t  band_window_ = 300000000000;   // the window the reference is the mean over, in nanoseconds
    std::int64_t  band_hold_ = 30000000000;   // the least a reference stands, in nanoseconds
    std::int64_t  band_move_ = 100;   // the move that moves it, in hundredths of a percent
    std::deque<std::pair<std::int64_t, std::int64_t>> band_trades_;   // the book's trades in the window: when, and at what price
    std::int64_t  band_reference_ = 0;   // the reference, 0 before there is one
    std::int64_t  band_since_ = 0;   // when it was set
    std::int64_t  band_tier_ = 0;   // the listing's tier, 1 or 2; any other keeps no band
    std::int64_t  band_close_ = 0;   // its previous close, which chooses its Percentage Parameter
    std::int64_t  band_high_above_ = 0;   // the price above which the tier's parameter holds
    std::int64_t  band_middle_from_ = 0;   // and from which the middle one does
    std::int64_t  band_low_amount_ = 0;   // the most a band is from the reference below that
    std::int64_t  band_rounding_ = 1;   // the amount the bands are rounded to the nearest multiple of
    std::int64_t  band_lower_ = std::numeric_limits<std::int64_t>::min();   // the lower band
    std::int64_t  band_upper_ = std::numeric_limits<std::int64_t>::max();   // and the upper
    bool          limited_ = false;   // is the book in a Limit State
    bool          limited_upper_ = false;   // the last one's band: the upper, else the lower
    std::int64_t  limited_since_ = 0;   // when it entered it
    std::int64_t  limit_length_ = 15000000000;   // how long one lasts before trading is paused, in nanoseconds
    bool          collaring_ = false;   // does a pause run, its auction held to the collar
    std::int64_t  collar_reference_ = 0;   // the price band whose Limit State paused trading
    std::int64_t  collar_lower_ = 0;   // the lowest price its auction may cross at now
    std::int64_t  collar_upper_ = 0;   // and the highest
    std::int64_t  collar_step_ = 0;   // how far past the band it reaches, and each extension widens it
    std::uint32_t collar_extension_ = 0;   // how many times the auction has been extended
    std::deque<std::int64_t> collar_indicated_;   // the last prices it was said it would cross at
    std::int64_t  collar_low_at_or_below_ = 0;   // the reference at or below which its step is the low amount
    std::int64_t  collar_low_amount_ = 0;   // that amount
    std::int64_t  collar_move_amount_ = 0;   // the least a price moves from an indication to extend the auction
    std::int64_t  expires_replaced_ = 0;   // when the order a replace took out expires, which its replacement keeps
    int           daily_ = 0;   // the daily limits, in percent either side of the reference; 0 for none
    std::int64_t  daily_reference_ = 0;
    std::int64_t  daily_lower_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  daily_upper_ = std::numeric_limits<std::int64_t>::max();
};}
