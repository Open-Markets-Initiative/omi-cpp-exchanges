#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <deque>
#include <functional>
#include <limits>
#include <map>
#include <utility>
#include <string_view>
#include <vector>

namespace matching {

enum class Side : std::uint8_t { Buy, Sell };

// How long an order lives, as the venue's time in force means it.
//   Session   — until the trading session it was entered in ends
//   Canceled  — until it is canceled, through any number of sessions
//   Immediate — what does not trade as it arrives is eliminated
//   Date      — until the session of a date it names ends
enum class Lifetime : std::uint8_t { Session, Canceled, Immediate, Date };

// What is done of two orders of one owner that would trade with each other, as the arriving one says:
// the arriving order canceled (Newest), the resting one (Oldest), both (Both), the smaller and both
// where they are equal (Smaller), the smaller canceled and the larger lowered by its size
// (Decrement). Remover is said of an order resting: whatever the arriving one says; arriving, it
// prevents nothing.
enum class Prevention : std::uint8_t { None, Newest, Oldest };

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

// Why the engine eliminated an order, where the day says: Unstated is as its time in force or
// its cross says, and each other is the reason a change of phase gave.
enum class Elimination : std::uint8_t { Unstated, Expired, Withdrawn, Bounded, Band, Limit };

struct Order {
    std::uint64_t id;
    Side          side;
    std::int64_t  price;   // in ticks
    std::uint64_t qty;
    Lifetime      lifetime = Lifetime::Session;   // how long it lives, as its time in force means
    std::uint64_t floor = 0;   // the size it shows at a time, where it keeps the rest behind it: a reserve order's
    std::uint64_t group = 0;   // whose it is: two orders of one group, not 0, do not trade with each other
    Prevention    prevention = Prevention::None;   // what is done of two such orders that would trade, as the arriving one says
    Prevented     prevented{};   // what a prevented match took of it, on the cancel or the reduce that says so
    std::uint64_t display = 0;   // what of it the book shows now, where it shows a floor
    std::uint64_t renamed = 0;   // the id it stood under before what it shows was refreshed, as it is told resting again; 0 otherwise
    Elimination   eliminated = Elimination::Unstated;   // why the engine eliminated it, where the day gave a reason
    bool          traded_arriving = false;   // a replacement told replaced having traded as it arrived
    bool          published = false;   // was the feed told of it
    bool          carried = false;   // a market order an auction carried on, or the book rested what was left of, as a limit order
    std::int64_t  trigger = 0;   // the price the book's last trade is to reach before it is released into the book, held aside until then; 0 for none
    std::uint64_t client = 0;   // whom it is for, by its client's code (key_of), 0 for none: what a flex of the daily price range counts
    std::uint64_t member = 0;   // and the member entering it, so
};

// How much of a resting order the book shows: its floor's worth where it shows one, all of it otherwise.
inline std::uint64_t showing(const Order& o) {
    return o.floor > 0 ? std::min(o.display, o.qty) : o.qty;
}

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
    Side          aggressor_side = Side::Buy;   // the side of aggressor_id: the arriving order's, and the buy side of an uncross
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


// How far either side of a price, in steps by that price: above each step's price, up to the next one's, so many hundredths of a
// percent of the price, or an amount. Every price up to the second step's is in the first.
struct PriceRange {
    struct Step {
        std::int64_t above;
        std::int64_t hundredths;   // of a percent of the price; 0 where the step is an amount
        std::int64_t amount;
    };
    std::vector<Step> steps;

    std::int64_t of(std::int64_t price) const {
        if (steps.empty()) return 0;
        const Step* in = &steps.front();
        for (const Step& step : steps) {
            if (price > step.above) in = &step;
        }
        return in->hundredths > 0 ? price * in->hundredths / 10000 : in->amount;   // a part of a price unit is dropped: within it
    }
};
// The number a client's or a member's code is counted by: the same code always the same number (FNV-1a, 64 bits); a
// blank code, none.
inline std::uint64_t key_of(std::string_view code) {
    if (code.empty()) return 0;
    std::uint64_t key = 14695981039346656037ull;
    for (const char c : code) {
        key ^= static_cast<unsigned char>(c);
        key *= 1099511628211ull;
    }
    return key == 0 ? 1 : key;
}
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


    void on_new_order(Order order) {
        if (replacing_ != 0) { order.published = replaced_published_; }   // the feed holds it where it held the order replaced
        if (order.trigger != 0) { stop(order); return; }   // held aside until the book's last trade reaches its trigger
        const Settling settling{ *this };   // once it is done with the book, the stops its trades reached are released
        if (replacing_ == 0) on_accepted_(order);   // taken, before anything it makes of it - a replacement is said as the replace
        if (replacing_ == 0) { publish(order); }   // the feed is told of it ahead of anything it trades
        else { publishing_ = !order.published; }   // one the feed does not hold is told once its replace is
        const std::int64_t reach = order.price == market(order.side) ? market_bound(order.side) : order.price;   // how far it may trade: a market order within its range of the last trade
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level <= reach; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level >= reach; });

        if (order.qty > 0 && order.price == market(order.side)) {
            if (order.side == Side::Buy ? !asks_.empty() : !bids_.empty()) { order.eliminated = Elimination::Bounded; }   // every order opposite lies beyond its bound: what is left goes
            else if (!(order.lifetime == Lifetime::Immediate)) { passivate(order); return; }
        }
        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.price == market(order.side)) {   // never to rest: what is left goes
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


    // Hidden quantity (Saudi Exchange TMP26 6.1.3). An order posts showing its floor where it has more
    // than that, and without one otherwise.
    static Order posted(Order o) {
        if (o.floor == 0) return o;
        if (o.qty <= o.floor) { o.floor = 0; o.display = 0; }
        else o.display = o.floor;
        return o;
    }

    // Has a reserve order nothing left showing, with more behind it?
    static bool spent(const Order& o) { return o.floor > 0 && o.display == 0 && o.qty > 0; }

    // A reserve order shown again from what is behind it, under its own id: its floor, or all that is
    // left without one, where that is no more.
    static Order refreshed(const Order& o) {
        Order next = o;
        if (next.qty <= next.floor) { next.floor = 0; next.display = 0; }
        else next.display = next.floor;
        return next;
    }

    // The order at a place in a level shown again: it leaves its place for the back of the shown
    // orders there, telling no one - its feed goes on under the same number. Returns the place the
    // next order now stands at.
    template <typename Queue>
    typename Queue::iterator renewed(Queue& queue, typename Queue::iterator at) {
        const Order next = refreshed(*at);
        const auto stood = at - queue.begin();
        queue.erase(at);
        queue.push_back(next);   // every order at the price is shown: the back of them
        return queue.begin() + stood;   // the one that stood behind it, or itself where it stood alone
    }

    // And one shown again where it stands, as an auction leaves it.
    static void renew(Order& o) {
        if (spent(o)) o = refreshed(o);
    }

    // The fill held, told: once another order trades, or the arriving one is done with the book.
    void tell_held() {
        if (!held_) return;
        held_ = false;
        on_trade_(held_trade_);
    }

    Trade held_trade_{};
    bool  held_ = false;   // is a fill held, that the next of the same resting order adds to
    bool on_cancel(std::uint64_t id, Elimination reason = Elimination::Unstated) {
        Order removed{};
        if (unstop(id, removed)) { on_canceled_(removed); return true; }   // held aside by its trigger: it leaves there
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed)) return false;
        removed.eliminated = reason;   // why, where the day cancels it for a reason of its own
        on_canceled_(removed);
        return true;
    }

    // A replace that only lowers a resting order's quantity, at the price it rests at, and states
    // what it is to disclose from now on: it keeps its place and its id, unless the book would show
    // more of it than it does. False, and nothing changes, when no such order rests at that price
    // or the replace does more than that.
    // One changing only the order's duration - at that price, for no more than its quantity - keeps
    // its place too, taking the duration the replacement (by) states; one never to rest does not.
    bool lower(std::uint64_t id, std::uint64_t now, std::int64_t price, std::uint64_t qty, std::uint64_t floor, const Order& by) {
        return lowered(bids_, id, now, price, qty, floor, by) || lowered(asks_, id, now, price, qty, floor, by);
    }

    // A replace, raised as one event: the order replaced, as what of it now rests. Its old order is
    // taken out without a word, and the replacement given as the phase it arrives in gives an
    // order; where it rests, that rest is the replace. Returns false, and nothing changes, when no
    // such order rests.
    bool take_replaced(std::uint64_t id) {
        Order removed{};
        if (unstop(id, removed)) { replacing_ = id; told_replaced_ = 0; replaced_published_ = false; return true; }   // held aside by its trigger, which the book never showed
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed)) return false;
        replacing_ = id;
        told_replaced_ = id;   // named on the replacement's first fill as it arrives: the book shows every order
        replaced_published_ = removed.published;
        return true;
    }

    // A replacement that rested nothing - it was never to rest - is the
    // order replaced with nothing left of it.
    void replaced(Order order) {
        if (replacing_ == 0) return;
        order.qty = 0;
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        publishing_ = false;   // nothing of it is left to tell the feed of
        on_replaced_(id, order);
    }

    // A replacement that trades as it arrives, told replaced ahead of its first fill, as an order accepted is
    // told before anything made of it: all of it, as it arrived, said to have traded - its first fill names the
    // order it replaced. Its feed modifies the order it holds ahead of the fills, and is told of one it does
    // not hold.
    void acknowledge_replaced(Order& in) {
        Order told = in;
        told.traded_arriving = true;
        told.floor = 0;   // it has posted nothing: told whole, not at a floor's worth
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, told);
        if (publishing_) { publishing_ = false; publish(in); }   // the feed did not hold the order replaced: it is told of this one
    }

    // The session's end for what lives for it: every resting order of this lifetime leaves the
    // book, eliminated as one never to rest is, or for the reason the day gives, its owner told of each.
    void expire(Lifetime lifetime, Elimination reason = Elimination::Unstated) {
        unstopped(lifetime, reason);   // and those held aside by a trigger the book never reached
        expired(bids_, lifetime, reason);
        expired(asks_, lifetime, reason);
    }

    template <typename Book>
    void expired(Book& book, Lifetime lifetime, Elimination reason) {
        for (auto level = book.begin(); level != book.end(); ) {
            auto& queue = level->second;
            for (auto at = queue.begin(); at != queue.end(); ) {
                if (at->lifetime != lifetime) { ++at; continue; }
                Order gone = *at;
                gone.eliminated = reason;
                at = queue.erase(at);
                on_eliminated_(gone);
            }
            if (queue.empty()) level = book.erase(level);
            else ++level;
        }
    }

    // What an auction left of its market orders carries on as limit orders as the auction ends: each is
    // priced at the price given - the one the auction crossed at, or the reference where it crossed
    // nothing - and rests there behind every order already resting at it, as one entered now would,
    // under its own id, its owner told it was replaced. Nothing opposite crosses it: an auction leaves
    // market orders on a side only once it has taken every order it could match them with.
    void convert_market(std::int64_t price) {
        converted(bids_, market(Side::Buy), price);
        converted(asks_, market(Side::Sell), price);
    }

    template <typename Book>
    void converted(Book& book, std::int64_t from, std::int64_t price) {
        const auto level = book.find(from);
        if (level == book.end()) {
            return;
        }
        std::deque<Order> carried = std::move(level->second);
        book.erase(level);
        for (Order& order : carried) {
            order.price = price;
            order.carried = true;   // entered as a market order still: lowered, it loses its place
            book[price].push_back(order);
            on_replaced_(order.id, order);
        }
    }

    // The last price the book traded at, as an order arrived or in a cross, 0 before it has.
    std::int64_t traded() const { return traded_; }


    // The next day's base by the average of a window at the end of the day (Send.Book.Average, Send.Book.Rebase): from the
    // window's opening the fills are summed by value and by quantity; as the day ends the base is their average by volume,
    // to the nearest price unit, else the last price traded at since the base was last set, else the base as it was.
    void average_open() {
        averaging_ = true;
        average_value_ = 0;
        average_quantity_ = 0;
    }

    void average_traded(std::int64_t price, std::uint64_t quantity) {
        average_last_ = price;
        if (!averaging_) return;
        average_value_ += price * static_cast<std::int64_t>(quantity);
        average_quantity_ += static_cast<std::int64_t>(quantity);
    }

    std::int64_t rebased_average(std::int64_t base) {
        const std::int64_t next = average_quantity_ > 0 ? (average_value_ + average_quantity_ / 2) / average_quantity_
                                : average_last_ > 0 ? average_last_ : base;
        averaging_ = false;
        average_value_ = 0;
        average_quantity_ = 0;
        average_last_ = 0;
        return next;
    }

    bool          averaging_ = false;   // is the window the next base is averaged over open
    std::int64_t  average_value_ = 0;   // its fills, by value
    std::int64_t  average_quantity_ = 0;   // and by quantity
    std::int64_t  average_last_ = 0;   // the last price traded at since the base was last set, 0 where none
    // The ticks this book's prices step by - its instrument's tick table - which an auction's
    // average is rounded to and a market order sweeps through. A book handed none steps by one.
    void ticked(Ticks ticks) { ticks_ = std::move(ticks); }

    // The quantities this book's orders step by - its instrument's quantity tick table, its lot - which an
    // order's quantity is held to. A book handed none takes any quantity.
    void lotted(Ticks lots) { lots_ = std::move(lots); }

    // Is an order's quantity no multiple of its lot, in the range of the table its quantity is in?
    bool off_lot(const Order& o) const {
        const auto quantity = static_cast<std::int64_t>(o.qty);
        const auto [start, size] = lots_.at(quantity);
        return size > 1 && (quantity - start) % size != 0;
    }

    Ticks lots_;   // the quantities its orders step by; none where it takes any

    // Is a quantity - an order's, or what it discloses - less than this book's lot, or no multiple of it?
    bool under_lot(std::uint64_t quantity) const { return quantity > 0 && quantity < static_cast<std::uint64_t>(lots_.at(0).second); }
    bool off_lot(std::uint64_t quantity) const { return quantity % static_cast<std::uint64_t>(lots_.at(0).second) != 0; }

    // What this book's instrument is listed as, of what the day guards an order by: a bit to each fact, in the day's order.
    void listing(std::uint32_t facts) { listing_ = facts; }
    bool listed(int fact) const { return (listing_ >> fact & 1u) != 0; }

    std::uint32_t listing_ = 0;


    // Stop loss. An order stating a trigger price is held aside, off the book and unseen, until the book's last
    // trade reaches its trigger - a buy's at or above it, a sell's at or below it - and is then released into the
    // book as an order entered then: it trades what it can, and what is left of it rests behind every order already
    // at its price. Stops are released one at a time, in the order they were entered, and one released may trade
    // and so reach others, which follow it the same way.

    // How the owner is told a stop is released, before anything the release makes of it.
    void triggered(std::function<void(const Order&)> told) { on_triggered_ = told; }

    // The book's last trade, 0 before it has traded; and how many orders are held aside.
    std::int64_t last_traded() const { return stop_last_; }
    std::size_t  stops() const { return stops_.size(); }

    // Has the book's last trade reached an order's trigger?
    bool reached(const Order& o) const {
        return stop_last_ != 0 && (o.side == Side::Buy ? stop_last_ >= o.trigger : stop_last_ <= o.trigger);
    }

    // Is an order's trigger beyond its limit: a buy's above it, a sell's below it? One stating no limit has none to be beyond.
    static bool trigger_worse(const Order& o) {
        return o.trigger != 0 && o.price != market(o.side) && (o.side == Side::Buy ? o.trigger > o.price : o.trigger < o.price);
    }

    // Is an order's trigger no multiple of its tick?
    bool trigger_off_tick(const Order& o) const {
        if (o.trigger == 0) return false;
        const auto [start, size] = ticks_.at(o.trigger);
        return size > 0 && (o.trigger - start) % size != 0;
    }

    // An order stating a trigger held aside: taken, and told so - a replacement as the replace - and released at
    // once where the book's last trade has reached its trigger already.
    void stop(Order order) {
        if (replacing_ == 0) on_accepted_(order);
        else {
            Order told = order;
            told.floor = 0;   // it has posted nothing: told whole
            const std::uint64_t id = replacing_;
            replacing_ = 0;
            on_replaced_(id, told);
            order.published = false;   // the feed holds it no more, where it did
        }
        if (reached(order)) { release(order); settle(); }
        else stops_.push_back(order);
    }

    // An order held aside taken out, by its id. False when none is held under it.
    bool unstop(std::uint64_t id, Order& removed) {
        for (auto at = stops_.begin(); at != stops_.end(); ++at) {
            if (at->id != id) continue;
            removed = *at;
            stops_.erase(at);
            return true;
        }
        return false;
    }

    // The session's end for those held aside that live for it: each eliminated, its owner told.
    void unstopped(Lifetime lifetime, Elimination reason) {
        for (auto at = stops_.begin(); at != stops_.end(); ) {
            if (at->lifetime != lifetime) { ++at; continue; }
            Order gone = *at;
            gone.eliminated = reason;
            at = stops_.erase(at);
            on_eliminated_(gone);
        }
    }

    // A stop released: its owner told, then given to the book as an order entered now, its trigger spent.
    void release(Order order) {
        if (on_triggered_) on_triggered_(order);
        order.trigger = 0;
        if (beyond(order)) {   // a stop's limit is held to the daily price range as it is released, flexed since it was entered: it goes untraded
            order.eliminated = Elimination::Limit;
            on_eliminated_(order);
            return;
        }
        if (beyond_band(order)) {   // a stop's limit is held to the price band as it is released: it goes untraded
            order.eliminated = Elimination::Band;
            on_eliminated_(order);
            return;
        }
        publish(order);   // in the book's trading now
        const std::int64_t reach = order.price == market(order.side) ? market_bound(order.side) : order.price;   // how far it may trade: a market order within its range of the last trade
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level <= reach; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level >= reach; });
        if (order.qty == 0) return;
        if (order.qty > 0 && order.price == market(order.side)) {
            if (order.side == Side::Buy ? !asks_.empty() : !bids_.empty()) { order.eliminated = Elimination::Bounded; }   // every order opposite lies beyond its bound: what is left goes
            else if (!(order.lifetime == Lifetime::Immediate)) { passivate(order); return; }
        }
        if (order.lifetime == Lifetime::Immediate || order.price == market(order.side)) on_eliminated_(order);   // never to rest: what is left goes
        else rest(order);
    }

    // Every stop the book's last trade has reached released, the earliest entered first, one at a time: one
    // released may trade, and the trade reach more. The outermost call does it all.
    void settle() {
        if (settling_) return;
        settling_ = true;
        for (bool found = true; found; ) {
            found = false;
            for (auto at = stops_.begin(); at != stops_.end(); ++at) {
                if (!reached(*at)) continue;
                const Order order = *at;
                stops_.erase(at);
                release(order);
                found = true;
                break;
            }
        }
        settling_ = false;
    }

    // What releases the stops an order's trades reached once it is done with the book, however it leaves it.
    struct Settling {
        MatchingEngine& engine;
        ~Settling() { engine.settle(); }
    };

    std::function<void(const Order&)> on_triggered_;
    std::deque<Order> stops_;          // held aside by a trigger, in the order they were entered
    std::int64_t      stop_last_ = 0;  // the book's last trade, 0 before it has traded
    bool              settling_ = false;

    // Publication. The feed is told of an order once, as it enters the book's trading and ahead of anything it
    // trades. A market order is not told, nor one held aside by its trigger until it is released, nor what an
    // auction collects until the auction has ended, when what it left is told. An order says whether the feed was
    // told of it (published), so what becomes of one that was not can be kept from the feed too.

    // How the owner is told an order enters the book's trading.
    void published(std::function<void(const Order&)> told) { on_published_ = told; }

    // An order told to the feed as it posts, showing its floor where it has one: once, and never one at the market price.
    void publish(Order& order) {
        if (order.published || order.price == market(order.side)) { return; }
        order.published = true;
        if (on_published_) { on_published_(posted(order)); }
    }

    // What an auction left of the orders it collected, told to the feed as the auction ends: the bids from the best
    // down, then the asks from the best up, each price in time order, as each now stands.
    void publish_collected() {
        for (auto& [level, orders] : bids_) { for (Order& order : orders) { publish_resting(order); } }
        for (auto& [level, orders] : asks_) { for (Order& order : orders) { publish_resting(order); } }
    }

    void publish_resting(Order& order) {
        if (order.published || order.price == market(order.side)) { return; }
        order.published = true;
        if (on_published_) { on_published_(order); }
    }

    std::function<void(const Order&)> on_published_;
    bool replaced_published_ = false;   // did the feed hold the order a replace takes the place of
    bool publishing_ = false;           // is a replacement the feed does not hold to be told to it, once its replace is told

    // How far from the book's last trade a market order may trade, its instrument's own.
    void market_range(PriceRange range) { market_range_ = std::move(range); }

    // The furthest price a market order may trade at: that range above the last trade for a buy and below it for a
    // sell, and within the price band.
    std::int64_t market_bound(Side side) const {
        const std::int64_t range = market_range_.of(traded_);
        return side == Side::Buy ? std::min(traded_ + range, band_upper_) : std::max(traded_ - range, band_lower_);
    }

    // What is left of a market order, nothing left opposite it: it rests at the best price of its own side, or at the last
    // trade's where that side is empty too, behind every order already there, its owner told the price it was given and the
    // feed of it as an order entering then.
    void passivate(Order order) {
        const bool empty = order.side == Side::Buy ? bids_.empty() : asks_.empty();
        order.price = empty ? traded_ : order.side == Side::Buy ? bids_.begin()->first : asks_.begin()->first;
        order.carried = true;   // entered as a market order still: lowered, it loses its place
        if (replacing_ != 0) { rest(order); return; }   // a replacement that traded nothing: its replace says the price
        order.published = false;   // the feed holds none of a market order
        auto& queue = order.side == Side::Buy ? bids_[order.price] : asks_[order.price];
        queue.push_back(posted(order));
        on_replaced_(order.id, queue.back());
        publish_resting(queue.back());
    }

    PriceRange market_range_;
    // The price band (Trade.PriceBandSource PeriodAverage). While the day runs it - from its Send.Band.Start to its
    // Send.Band.Stop - the book keeps a reference: as it starts, the last trade, an auction's where one crossed, or the base
    // price where the book has not traded; then, as each period ends, the average price of the trades made in it. A period
    // with no trade leaves it, and once none has moved it for long enough it is the base price again. An order is beyond the
    // band where it would buy above the range over the reference, or sell below the range under it. The time is the one the
    // book is handed with each message, so a period ends with the first message after its time.

    // The range either side of the reference, its instrument's own.
    void band_range(PriceRange range) {
        band_range_ = std::move(range);
        rebound();
    }

    // The period and how long a reference stands with no trade, in nanoseconds of the venue's time: a run's own, where it sets them.
    void band_times(std::int64_t period, std::int64_t stale) {
        band_period_ = period;
        band_stale_ = stale;
    }

    void band_start() {
        banding_ = true;
        band_reference_ = traded_ != 0 ? traded_ : daily_reference_;
        band_since_ = band_now_;
        band_next_ = band_now_ + band_period_;
        band_sum_ = 0;
        band_trades_ = 0;
        rebound();
    }

    void band_stop() {
        banding_ = false;
        rebound();
    }

    // The venue's time, as the day hands it with each message: the periods ended since the last are settled first.
    void band_at(std::int64_t now) {
        band_now_ = now;
        if (!banding_ || now < band_next_) return;
        if (band_trades_ > 0) {   // the period the last trades were in: its average is the reference
            band_reference_ = (band_sum_ + band_trades_ / 2) / band_trades_;   // to the nearest price unit
            band_since_ = band_next_;
            band_sum_ = 0;
            band_trades_ = 0;
        }
        band_next_ += ((now - band_next_) / band_period_ + 1) * band_period_;
        if (now - band_since_ >= band_stale_) {   // none has traded for so long: the base price
            band_reference_ = daily_reference_;
            band_since_ += (now - band_since_) / band_stale_ * band_stale_;
        }
        rebound();
    }

    // A trade of the book's, as its owner hears it: one of the prices its period's average is of.
    void band_traded(std::int64_t price) {
        if (!banding_) return;
        band_sum_ += price;
        ++band_trades_;
    }

    // The reference and the band's two ends as they stand; the market's widest where the book keeps none.
    std::int64_t band_reference() const { return band_reference_; }
    std::int64_t band_lower() const { return band_lower_; }
    std::int64_t band_upper() const { return band_upper_; }

    // Is an order priced beyond the band: a buy above its upper end, a sell below its lower? A market order states no price.
    bool beyond_band(const Order& o) const {
        return o.price != market(o.side) && (o.side == Side::Buy ? o.price > band_upper_ : o.price < band_lower_);
    }

    void rebound() {
        const bool none = !banding_ || band_reference_ <= 0;
        const std::int64_t range = none ? 0 : band_range_.of(band_reference_);
        band_lower_ = none ? std::numeric_limits<std::int64_t>::min() : band_reference_ - range;
        band_upper_ = none ? std::numeric_limits<std::int64_t>::max() : band_reference_ + range;
    }

    PriceRange    band_range_;
    bool          banding_ = false;   // does the day run the band now
    std::int64_t  band_now_ = 0;   // the venue's time, as the day last handed it
    std::int64_t  band_period_ = 30000000000LL;   // the period each reference is the average of, in nanoseconds
    std::int64_t  band_stale_ = 900000000000LL;   // how long a reference stands with no trade to move it, in nanoseconds
    std::int64_t  band_next_ = 0;   // when the period now running ends
    std::int64_t  band_since_ = 0;   // when the reference was last set
    std::int64_t  band_sum_ = 0;   // the prices traded at in the period now running
    std::int64_t  band_trades_ = 0;   // and how many
    std::int64_t  band_reference_ = 0;
    std::int64_t  band_lower_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  band_upper_ = std::numeric_limits<std::int64_t>::max();
    // How far a stop's limit price may be from its trigger price, its instrument's own, in steps by the trigger price.
    void stop_range(PriceRange range) { stop_range_ = std::move(range); }

    // Is a stop's limit price further from its trigger price than that? One stating no limit price is held to none.
    bool trigger_distant(const Order& o) const {
        if (o.trigger == 0 || o.price == market(o.side)) return false;
        return (o.price > o.trigger ? o.price - o.trigger : o.trigger - o.price) > stop_range_.of(o.trigger);
    }

    PriceRange stop_range_;
    // The flexing of the daily price range (Trade.BandFlexing OnTrades). While the day runs it - from its Send.Flex.Start to
    // its Send.Flex.Stop - the book counts each way the fills made at or beyond a trigger point inside that end of its range,
    // and the different clients and members on each side of them, since the range last moved. Once they reach what is asked
    // a flex that way is impending; with the first message after its cooling off both ends move by its step, the other end
    // sliding as far, and every order resting at a limit price outside the range then is eliminated. Fills at or through the
    // range's midpoint the other way, reaching the same counts first, drop it. An order held aside by a trigger is left, and
    // held to the range as it is released. Trigger and steps are hundredths of a percent of the reference; coolings,
    // nanoseconds of the venue's time, as the day hands it with each message.

    // A way's evidence: its fills, and on each side the different clients and members, each noted up to what is asked.
    struct FlexEvidence {
        std::uint64_t fills = 0;
        std::vector<std::uint64_t> buyers;
        std::vector<std::uint64_t> sellers;
        std::vector<std::uint64_t> buying_members;
        std::vector<std::uint64_t> selling_members;
    };

    // The cooling offs, in nanoseconds of the venue's time: a run's own, where it sets them.
    void flex_times(std::int64_t first, std::int64_t first_late, std::int64_t second, std::int64_t later) {
        flex_first_cooling_ = first;
        flex_first_late_cooling_ = first_late;
        flex_second_cooling_ = second;
        flex_later_cooling_ = later;
    }

    void flex_start() {
        flexing_ = true;
        flex_late_ = false;
        flexes_ = 0;
        flex_upper_ = static_cast<std::int64_t>(daily_) * 100;
        flex_lower_ = -static_cast<std::int64_t>(daily_) * 100;
        flex_way_ = 0;
        flex_cleared();
    }

    // The last half hour of trading: a flex whose conditions are met from now cools off for less.
    void flex_late() { flex_late_ = true; }

    // The closing range (Send.Flex.Window, Send.Flex.Close), of a book handed one: as the window opens the fills are averaged
    // from then, by volume; as it closes the flexing stops, and the range is held that percent either side of the average,
    // or the last price traded at where the window saw no fill, or the reference where the book has not traded. Every order
    // resting at a limit price outside it then is eliminated, one after another, and the price band's reference is set to the same, its periods counted afresh.
    void closing(int percent) { closing_ = percent; }
    int closing() const { return closing_; }
    std::int64_t closing_reference() const { return closing_reference_; }

    // A book handed a closing range told the last half hour of trading has begun, which is its own.
    void flex_late_closing() {
        if (closing_ > 0) flex_late_ = true;
    }

    void flex_window() {
        if (closing_ <= 0) return;
        closing_window_ = true;
        closing_value_ = 0;
        closing_quantity_ = 0;
    }

    void flex_close() {
        if (closing_ <= 0) return;
        closing_window_ = false;
        flexing_ = false;
        flex_way_ = 0;
        flex_cleared();
        const std::int64_t reference = closing_quantity_ > 0 ? (closing_value_ + closing_quantity_ / 2) / closing_quantity_   // to the nearest price unit
                                     : flex_last_ > 0 ? flex_last_ : daily_reference_;
        if (reference <= 0) return;
        closing_reference_ = reference;
        daily_lower_ = std::max(ticks_.above((reference * (100 - closing_) + 99) / 100), ticks_.above(1));   // the ends inward to a tick, as the range's own
        daily_upper_ = ticks_.below(reference * (100 + closing_) / 100);
        flex_outside(bids_);
        flex_outside(asks_);
        band_reference_ = reference;   // the price band recalibrated about the same reference
        band_since_ = band_now_;
        band_next_ = band_now_ + band_period_;
        band_sum_ = 0;
        band_trades_ = 0;
        rebound();
    }

    void flex_stop() {
        flexing_ = false;
        flex_way_ = 0;
        flex_cleared();
    }

    // The venue's time, as the day hands it with each message: an impending flex whose cooling off is over is made.
    void flex_at(std::int64_t now) {
        flex_now_ = now;
        if (!flexing_ || flex_way_ == 0 || now < flex_due_) return;
        flex_upper_ += flex_way_ * flex_step_;
        flex_lower_ += flex_way_ * flex_step_;
        ++flexes_;
        flex_way_ = 0;
        flex_cleared();
        const std::int64_t price = daily_reference_;
        daily_lower_ = std::max(ticks_.above((price * (10000 + flex_lower_) + 9999) / 10000), ticks_.above(1));   // the ends inward to a tick, as the range's own
        daily_upper_ = ticks_.below(price * (10000 + flex_upper_) / 10000);
        flex_outside(bids_);
        flex_outside(asks_);
    }

    // How many times the range has been flexed today.
    int flexes() const { return flexes_; }

    // A fill the book made as an order arrived, of its buy and its sell: evidence for a flex, or against the one impending.
    void flex_traded(std::int64_t price, const Order& buy, const Order& sell, std::uint64_t quantity) {
        flex_last_ = price;   // the last price traded at, the closing range's reference where its window saw no fill
        if (closing_window_) {
            closing_value_ += price * static_cast<std::int64_t>(quantity);
            closing_quantity_ += static_cast<std::int64_t>(quantity);
        }
        if (!flexing_ || daily_ <= 0 || daily_reference_ <= 0) return;
        const std::int64_t at = price * 10000;   // weighed against the reference in hundredths of a percent
        const std::int64_t base = daily_reference_;
        if (flex_way_ == 0) {
            if (at >= base * (10000 + flex_upper_ - flex_trigger_)) {
                if (flex_counted(flex_up_, buy, sell)) flex_impending(1);
            } else if (at <= base * (10000 + flex_lower_ + flex_trigger_)) {
                if (flex_counted(flex_down_, buy, sell)) flex_impending(-1);
            }
            return;
        }
        // a flex impending: the fills at or through the midpoint, the other way, drop it once they reach the counts
        const std::int64_t middle = (daily_lower_ + daily_upper_) / 2;
        if (flex_way_ > 0 ? price <= middle : price >= middle) {
            if (flex_counted(flex_back_, buy, sell)) {
                flex_way_ = 0;
                flex_cleared();
            }
        }
    }

    // A fill counted as a way's evidence: has the way now all it asks?
    bool flex_counted(FlexEvidence& way, const Order& buy, const Order& sell) const {
        ++way.fills;
        flex_noted(way.buyers, buy.client, flex_clients_);
        flex_noted(way.sellers, sell.client, flex_clients_);
        flex_noted(way.buying_members, buy.member, flex_members_);
        flex_noted(way.selling_members, sell.member, flex_members_);
        return way.fills >= flex_trades_
            && way.buyers.size() >= flex_clients_ && way.sellers.size() >= flex_clients_
            && way.buying_members.size() >= flex_members_ && way.selling_members.size() >= flex_members_;
    }

    // One client or member noted, where it is none noted yet and fewer are noted than asked; one stating none is none.
    static void flex_noted(std::vector<std::uint64_t>& noted, std::uint64_t who, std::size_t asked) {
        if (who == 0 || noted.size() >= asked) return;
        if (std::find(noted.begin(), noted.end(), who) == noted.end()) noted.push_back(who);
    }

    // A flex that way impending, by the step its turn takes, after the cooling off its turn takes from now.
    void flex_impending(std::int64_t way) {
        const int turn = flexes_ + 1;
        flex_way_ = way;
        if (turn <= flex_first_steps_) {
            flex_step_ = flex_first_step_;
            flex_due_ = flex_now_ + (flex_late_ ? flex_first_late_cooling_ : flex_first_cooling_);
        } else if (turn <= flex_first_steps_ + flex_second_steps_) {
            flex_step_ = flex_second_step_;
            flex_due_ = flex_now_ + flex_second_cooling_;
        } else {
            flex_step_ = flex_later_step_;
            flex_due_ = flex_now_ + flex_later_cooling_;
        }
        flex_cleared();
    }

    // Every way's evidence set aside: counted afresh from now.
    void flex_cleared() {
        flex_up_ = FlexEvidence{};
        flex_down_ = FlexEvidence{};
        flex_back_ = FlexEvidence{};
    }

    // Every order of a side resting at a limit price outside the range as it now stands, eliminated: a market order
    // resting at no price of its own is left.
    template <typename Book>
    void flex_outside(Book& book) {
        for (auto level = book.begin(); level != book.end(); ) {
            if (level->first == market(Side::Buy) || level->first == market(Side::Sell) || (level->first >= daily_lower_ && level->first <= daily_upper_)) {
                ++level;
                continue;
            }
            auto& queue = level->second;
            while (!queue.empty()) {
                Order gone = queue.front();
                gone.eliminated = Elimination::Limit;
                queue.pop_front();
                on_eliminated_(gone);
            }
            level = book.erase(level);
        }
    }

    bool          flexing_ = false;   // does the day run the flexing now
    bool          flex_late_ = false;   // is it the last half hour of trading
    int           flexes_ = 0;   // how many times the range was flexed today
    std::int64_t  flex_now_ = 0;   // the venue's time, as the day last handed it
    std::int64_t  flex_upper_ = 0;   // the range's ends, in hundredths of a percent either side of the reference
    std::int64_t  flex_lower_ = 0;
    std::int64_t  flex_way_ = 0;   // the way a flex is impending, up 1 or down -1; 0 for none
    std::int64_t  flex_step_ = 0;   // and its step
    std::int64_t  flex_due_ = 0;   // and when its cooling off is over
    FlexEvidence  flex_up_;
    FlexEvidence  flex_down_;
    FlexEvidence  flex_back_;   // against the flex impending
    std::int64_t  flex_trigger_ = 10LL;   // the trigger point inside each end
    std::uint64_t flex_trades_ = 50u;   // the fills a flex is made on
    std::size_t   flex_clients_ = 10u;   // and the different clients on each side of them
    std::size_t   flex_members_ = 3u;   // and the different members
    int           flex_first_steps_ = 2;   // how many flexes the first step makes
    std::int64_t  flex_first_step_ = 500LL;
    std::int64_t  flex_first_cooling_ = 900000000000LL;
    std::int64_t  flex_first_late_cooling_ = 300000000000LL;   // where its conditions are met in the last half hour
    int           flex_second_steps_ = 2;   // how many the second step makes
    std::int64_t  flex_second_step_ = 300LL;
    std::int64_t  flex_second_cooling_ = 1800000000000LL;
    std::int64_t  flex_later_step_ = 200LL;   // and every later one
    std::int64_t  flex_later_cooling_ = 3600000000000LL;
    int           closing_ = 0;   // the closing range, in percent either side of its reference; 0 for none
    bool          closing_window_ = false;   // is the window its reference is averaged over open
    std::int64_t  closing_value_ = 0;   // the fills made in the window, by value
    std::int64_t  closing_quantity_ = 0;   // and by quantity
    std::int64_t  flex_last_ = 0;   // the last price traded at in the normal market, 0 before it has
    std::int64_t  closing_reference_ = 0;   // the reference the range was closed about, 0 before it was
    // Would this order trade with one of its owner's, as the other side now stands? What an auction collects is asked so
    // as an order arrives: nothing is prevented as it uncrosses.
    const Order* met(const Order& in) const {
        const auto among = [&](const auto& book, auto reaches) -> const Order* {
            for (const auto& [level, orders] : book) {
                if (!reaches(level)) break;
                for (const auto& o : orders) if (prevents(in, o)) return &o;
            }
            return nullptr;
        };
        return in.side == Side::Buy ? among(asks_, [&](std::int64_t level) { return level <= in.price; })
                                    : among(bids_, [&](std::int64_t level) { return level >= in.price; });
    }
    bool meets(const Order& in) const { return met(in) != nullptr; }

    // Taken, and canceled at once: the arriving order, whatever it says is done of two such orders.
    void prevent(Order order) {
        on_accepted_(order);
        if (const Order* resting = met(order)) prevented(order, order.qty, std::min(order.qty, resting->qty), resting->price, order, resting->id, false, true);
    }
    // An order held without crossing: an auction collects, and nothing trades until it uncrosses.
    // The book may stand crossed while it does.
    // An order never to rest has nothing it could trade with as it arrives, so it is eliminated - the
    // simulator's reading of a time in force no venue document here states for an auction.
    void hold(Order order) { if (replacing_ != 0) { order.published = replaced_published_; } if (replacing_ == 0) on_accepted_(order); if (order.lifetime == Lifetime::Immediate) on_eliminated_(order); else rest(order); }

    // The price an auction would cross at now, inside the band [floor, ceiling]. Of every price an
    // order is limited to - one beyond the band at the limit it is willing at, a buy above the
    // ceiling at the ceiling and a sell below the floor at the floor; a market order has no price
    // of its own:
    // Is the order resting under this id a market order: one a phase may lock in, its cancel and its
    // modification refused. The book holds a market order at the price market(side).
    bool at_market(std::uint64_t id) const {
        const auto is = [id](const Order& o) { return o.id == id; };
        const auto bid = bids_.find(market(Side::Buy));
        if (bid != bids_.end() && std::any_of(bid->second.begin(), bid->second.end(), is)) return true;
        const auto ask = asks_.find(market(Side::Sell));
        return ask != asks_.end() && std::any_of(ask->second.begin(), ask->second.end(), is);
    }

    //   the most quantity executable,
    //   then the least surplus left on the heavier side,
    //   then the nearest the reference price,
    //   then the reference price itself, where two prices as good are as near it either side,
    //   then the higher price.
    // Held to the venue's published indicatives rather than assumed (opening, intraday and closing;
    // band 10% of the reference, rounded in to a tick). Where two prices balance exactly, with no
    // surplus to press either way, the venue's choice between them is not this rule's.
    Indicative indicative(std::int64_t reference,
                          std::int64_t floor   = std::numeric_limits<std::int64_t>::min(),
                          std::int64_t ceiling = std::numeric_limits<std::int64_t>::max()) const {
        Indicative best{};
        bool midway = false;   // do the best prices stand as near the reference, one each side
        auto take = [&](std::int64_t price) {
            std::uint64_t bought = 0, sold = 0;
            for (const auto& [level, orders] : bids_) { if (level < price) break; for (const auto& o : orders) bought += o.qty; }
            for (const auto& [level, orders] : asks_) { if (level > price) break; for (const auto& o : orders) sold += o.qty; }
            const std::uint64_t qty = std::min(bought, sold);
            if (qty == 0) return;
            const std::uint64_t surplus = bought > sold ? bought - sold : sold - bought;
            const bool buyers = bought > sold;
            const auto distance = [&](std::int64_t p) { return p > reference ? p - reference : reference - p; };
            const bool tied = qty == best.qty && surplus == best.surplus && price != best.price && distance(price) == distance(best.price);
            const bool better =
                qty != best.qty         ? qty > best.qty :
                surplus != best.surplus ? surplus < best.surplus :
                distance(price) != distance(best.price) ? distance(price) < distance(best.price) :
                                          price > best.price;
            if (tied) midway = true;        // as good a price as the best so far, as near the reference on its other side
            else if (better) midway = false;   // and one better than both
            if (best.qty == 0 || better) best = Indicative{ price, qty, surplus, buyers };
        };
        for (const auto& level : bids_) {
            if (level.first != market(Side::Buy) && level.first >= floor) take(std::min(level.first, ceiling));
        }
        for (const auto& level : asks_) {
            if (level.first != market(Side::Sell) && level.first <= ceiling) take(std::max(level.first, floor));
        }
        if (best.qty == 0 && reference >= floor && reference <= ceiling) take(reference);  // market orders alone, on both sides: they cross at the reference, the base price
        if (midway) {   // the best prices stand as near the reference either side: the reference itself
            best = Indicative{};
            take(reference);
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
        const Settling settling{ *this };   // once it has crossed, the stops its price reached are released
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
            traded_ = at.price;   // the last price it traded at, which a cross's price may be tested against
            stop_last_ = at.price;   // the book's last trade, which a stop's trigger is reached by
            average_traded(at.price, fill);   // the last price traded at, and a fill of the window the next base is averaged over
            buy.qty  -= fill;
            sell.qty -= fill;
            left     -= fill;
            if (buy.qty > 0)  renew(buy);
            if (sell.qty > 0) renew(sell);

            if (buy.qty == 0)  bid->second.pop_front();
            if (sell.qty == 0) ask->second.pop_front();
            if (bid->second.empty()) bids_.erase(bid);
            if (ask->second.empty()) asks_.erase(ask);
        }
        return at;
    }

    // An order that may trade only at one price - trade at last, at the closing auction's: it
    // crosses what rests at exactly that price, and the rest of it rests there.
    void on_new_order_at(Order order, std::int64_t price) {
        if (replacing_ != 0) { order.published = replaced_published_; }   // the feed holds it where it held the order replaced
        if (replacing_ == 0) on_accepted_(order);   // taken, before anything it makes of it - a replacement is said as the replace
        order.price = price;
        if (replacing_ == 0) { publish(order); }   // the feed is told of it ahead of anything it trades
        else { publishing_ = !order.published; }   // one the feed does not hold is told once its replace is
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level == price; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level == price; });

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.price == market(order.side)) {   // never to rest: what is left goes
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
                if (prevents(in, resting)) {   // one owner's: they do not trade
                    tell_held();
                    const std::uint64_t would = std::min(in.qty, resting.qty);
                    const Order met = resting;
                    if (in.prevention != Prevention::Newest) {   // the resting one
                        queue.pop_front();
                        prevented(met, met.qty, would, best->first, in, in.id, true, true);
                    }
                    if (in.prevention != Prevention::Oldest) {   // the arriving one
                        if (replacing_ != 0) replaced(in);
                        prevented(in, in.qty, would, best->first, in, met.id, false, true);
                        in.qty = 0;
                    }
                    continue;
                }
                std::uint64_t fill = std::min(in.qty, showing(resting));
                if (held_ && held_trade_.resting_id == resting.id && held_trade_.price == best->first) {
                    held_trade_.qty += fill;   // shown again with nothing between: the same fill, one match
                } else {
                    tell_held();
                    held_trade_ = Trade{ in.id, resting.id, best->first, fill, ++matches_ };
                    held_trade_.aggressor_side = in.side;   // which side took it
                    if (replacing_ != 0) { held_trade_.replaced = told_replaced_; acknowledge_replaced(in); }   // a replacement's first fill as it arrives: the replace told first, and the fill naming the order it replaced
                    held_ = true;
                }
                traded_ = best->first;   // the last price it traded at, which a cross's price may be tested against
                stop_last_ = best->first;   // the book's last trade, which a stop's trigger is reached by
                flex_traded(best->first, in.side == Side::Buy ? in : resting, in.side == Side::Buy ? resting : in, fill);   // evidence for a flex of the daily price range, and a fill its closing range is averaged from
                average_traded(best->first, fill);   // the last price traded at, and a fill of the window the next base is averaged over
                in.qty -= fill;
                resting.qty -= fill;
                if (resting.floor > 0) resting.display -= std::min(resting.display, fill);
                if (resting.qty == 0) queue.pop_front();
                else if (spent(resting)) renewed(queue, queue.begin());   // what it showed is spent: shown again, behind the shown orders here
            }
            if (queue.empty()) opposite.erase(best);
        }
        tell_held();   // the last fill, told once nothing more of it can follow
    }

    void rest(const Order& given) {
        const Order o = posted(given);   // showing its floor, where it has one and more than it
        if (o.side == Side::Buy) bids_[o.price].push_back(o);
        else                     asks_[o.price].push_back(o);
        if (replacing_ == 0) { on_rest_(o); return; }
        const std::uint64_t id = replacing_;
        replacing_ = 0;
        on_replaced_(id, o);
        if (publishing_) { publishing_ = false; publish_resting(o.side == Side::Buy ? bids_[o.price].back() : asks_[o.price].back()); }   // the feed did not hold the order replaced: it is told of this one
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
    bool lowered(Book& book, std::uint64_t id, std::uint64_t now, std::int64_t price, std::uint64_t qty, std::uint64_t floor, const Order& by) {
        (void)now;   // it keeps its own id
        const auto level = book.find(price);
        if (level == book.end()) return false;
        for (auto& o : level->second) {
            if (o.id != id) continue;
            if (o.carried || o.price == market(o.side)) { return false; }   // entered as a market order: any change of its quantity gives it a new place
            if (qty == 0 || qty > o.qty) return false;   // more than it holds loses its place
            if (by.lifetime == Lifetime::Immediate) return false;   // one never to rest is given as any replace is
            const std::uint64_t part = floor >= qty ? 0 : floor;   // none, or all of it, shows it whole
            if (part != o.floor) {
                const std::uint64_t shows = part > 0 ? part : qty;
                if (shows > showing(o)) return false;   // the book would show more of it: it loses its place
                o.floor = part;
                o.display = part;
            }
            o.qty = qty;
            if (o.floor > 0 && o.qty <= o.display) { o.floor = 0; o.display = 0; }   // nothing behind it now: it stands as any shown order
            o.lifetime = by.lifetime;   // the duration the replace states: its time in force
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
    std::uint64_t refreshes_ = 0;   // the reserve orders shown again, each numbering the id it is shown under
    std::uint64_t matches_ = 0;
    std::map<std::int64_t, std::deque<Order>, std::greater<std::int64_t>> bids_;  // best = highest
    std::map<std::int64_t, std::deque<Order>>                            asks_;  // best = lowest
    Ticks ticks_;                                                        // the prices it steps by, an average rounded to them
    int           daily_ = 0;   // the daily limits, in percent either side of the reference; 0 for none
    std::int64_t  daily_reference_ = 0;
    std::int64_t  daily_lower_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  daily_upper_ = std::numeric_limits<std::int64_t>::max();
    std::int64_t  traded_ = 0;   // the last price it traded at, 0 before it has
};}
