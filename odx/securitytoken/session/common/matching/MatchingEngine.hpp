#pragma once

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
//   Opening   — until the opening cross completes
//   Closing   — until the closing cross completes
enum class Lifetime : std::uint8_t { Session, Canceled, Immediate, Date, Opening, Closing };

struct Order {
    std::uint64_t id;
    Side          side;
    std::int64_t  price;   // in ticks
    std::uint64_t qty;
    Lifetime      lifetime = Lifetime::Session;   // how long it lives, as its time in force means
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
    // other (`both`). Saudi Exchange's Procedures round 1.055 to 1.06 in their Table 4, which is the
    // second case; its feed says otherwise. Of the 32 auctions an average decided on its 2026-06-22,
    // 10-29, 11-03 and 11-05 ITCH days whose whole book the feed showed, four fell on half a price:
    // 15.715 said 15.72 and 22.445 said 22.45 with nothing over, 9.075 said 9.07 and 9.825 said 9.82
    // with both. Two each way: measured, and to be measured again on every day captured.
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

// Continuous price-time-priority matching engine for one instrument.
//   on_trade(Trade)             — a fill was generated (aggressor vs resting)
//   on_rest(const Order&)       — residual quantity now rests in the book
//   on_canceled(const Order&)   — a resting order was removed by a cancel
//   on_eliminated(const Order&) — what was left of an order never to rest was taken out
//   on_accepted(const Order&)   — the book took an order, as it now stands, before anything it makes of it
// Pure logic: no I/O, no threading — the owner drives it and forwards the callbacks
// to the order gateway and the market-data feeds.
template <typename OnTrade, typename OnRest, typename OnCanceled = IgnoreCancel, typename OnEliminated = IgnoreCancel, typename OnAccepted = IgnoreCancel>
class MatchingEngine {
public:
    MatchingEngine(OnTrade on_trade, OnRest on_rest)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(), on_eliminated_(), on_accepted_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(), on_accepted_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnEliminated on_eliminated)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(on_eliminated), on_accepted_() {}

    MatchingEngine(OnTrade on_trade, OnRest on_rest, OnCanceled on_canceled, OnEliminated on_eliminated, OnAccepted on_accepted)
        : on_trade_(on_trade), on_rest_(on_rest), on_canceled_(on_canceled), on_eliminated_(on_eliminated), on_accepted_(on_accepted) {}


    void on_new_order(Order order) {
        on_accepted_(order);   // taken, before anything it makes of it
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level <= order.price; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level >= order.price; });

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.price == market(order.side)) on_eliminated_(order);   // never to rest: what is left goes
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
        if (price <= 0) {
            daily_lower_ = std::numeric_limits<std::int64_t>::min();
            daily_upper_ = std::numeric_limits<std::int64_t>::max();
            return;
        }
        // the base plus and minus its band's width, on the tick, the lower never below the lowest price there is
        const std::int64_t width = limit_width(price);
        daily_lower_ = std::max(price - width > 0 ? ticks_.above(price - width) : ticks_.above(1), ticks_.above(1));
        daily_upper_ = ticks_.below(price + width);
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


    // The width of the price limits either side of a base price: its band's, the band the base is above (the venue's LimitTable).
    static std::int64_t limit_width(std::int64_t base) {
        if (base > 300000000) return 25000000;
        if (base > 100000000) return 15000000;
        if (base > 50000000) return 5000000;
        if (base > 30000000) return 2500000;
        if (base > 5000000) return 1500000;
        if (base > 3000000) return 250000;
        return 150000;
    }

    // The day's price limits, as its reference sets them: what the venue announces of its day.
    std::int64_t daily_lower() const { return daily_lower_; }
    std::int64_t daily_upper() const { return daily_upper_; }

    bool on_cancel(std::uint64_t id) {
        Order removed{};
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed)) return false;
        on_canceled_(removed);
        return true;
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

    // The last price the book traded at, as an order arrived or in a cross, 0 before it has.
    std::int64_t traded() const { return traded_; }

    // How many fills the book has made: a day traded where it has made one since the day before's.
    std::uint64_t fills() const { return fills_; }

    // The base price of a day that did not trade, from the orders it leaves: width is the price limits' about the day's
    // base, and the move from it is held within cap ticks of the tick at that base. Where none of the cases holds, the
    // base carries over.
    std::int64_t untraded_base(std::int64_t base, std::int64_t width, std::int64_t cap) const {
        const auto distance = [](std::int64_t a, std::int64_t b) { return a > b ? a - b : b - a; };
        const bool market_buys = !bids_.empty() && bids_.begin()->first == market(Side::Buy);
        const bool market_sells = !asks_.empty() && asks_.begin()->first == market(Side::Sell);
        bool buys = false, sells = false;   // a limit order on the side
        std::int64_t best_buy = 0, best_sell = 0;
        for (const auto& level : bids_) if (level.first != market(Side::Buy)) { best_buy = level.first; buys = true; break; }
        for (const auto& level : asks_) if (level.first != market(Side::Sell)) { best_sell = level.first; sells = true; break; }
        const std::int64_t upper = base + width;
        const std::int64_t lower = std::max(base - width, ticks_.above(1));   // never below the lowest price there is
        // The price midway between two, on the tick and strictly between them - or, where the middle is no tick, the two
        // either side of it: of those the lower (pick below 0), the higher (above 0), or the nearer the base, the lower
        // where as near (0). None, 0, where no tick lies between them.
        const auto midway = [&](std::int64_t low, std::int64_t high, int pick) -> std::int64_t {
            if (low >= high) return 0;
            const std::int64_t below = ticks_.below((low + high) / 2);
            const std::int64_t above = ticks_.above((low + high + 1) / 2);
            const bool below_in = below > low && below < high;
            const bool above_in = above > low && above < high;
            if (!below_in && !above_in) return 0;
            if (!below_in) return above;
            if (!above_in || below == above || pick < 0) return below;
            if (pick > 0) return above;
            return distance(base, below) <= distance(above, base) ? below : above;
        };
        std::int64_t next = base;
        if (!market_buys && !market_sells && buys && sells) {
            // (1) limit orders alone, on both sides and uncrossed: their midpoint, the nearer the base where two; where they
            // stand a tick apart, whichever of them is nearer the base
            if (ticks_.step(best_buy, 1) == best_sell) next = distance(best_buy, base) <= distance(best_sell, base) ? best_buy : best_sell;
            else if (const std::int64_t mid = midway(best_buy, best_sell, 0); mid != 0) next = mid;
        } else if (market_sells && sells && !market_buys && !buys) {
            // (2) sells alone, market and limit: midway between the lowest limit and the lower price limit, the lower where
            // two; the lowest limit where there is no midway
            const std::int64_t mid = midway(lower, best_sell, -1);
            next = mid != 0 ? mid : best_sell;
        } else if (market_buys && buys && !market_sells && !sells) {
            // (3) buys alone, market and limit: midway between the highest limit and the upper price limit, the higher
            // where two; the highest limit where there is no midway
            const std::int64_t mid = midway(best_buy, upper, 1);
            next = mid != 0 ? mid : best_buy;
        } else if (sells && !market_sells && !market_buys && !buys) {
            next = best_sell;   // (4) sell limits alone: the lowest
        } else if (buys && !market_buys && !market_sells && !sells) {
            next = best_buy;    // (5) buy limits alone: the highest
        } else if (market_sells && !sells && !market_buys && !buys) {
            // (6) market sells alone: midway between the base and the lower price limit, the lower where two
            if (const std::int64_t mid = midway(lower, base, -1); mid != 0) next = mid;
        } else if (market_buys && !buys && !market_sells && !sells) {
            // (7) market buys alone: midway between the base and the upper price limit, the higher where two
            if (const std::int64_t mid = midway(base, upper, 1); mid != 0) next = mid;
        }
        const std::int64_t reach = ticks_.at(base).second * cap;
        return std::clamp(next, base - reach, base + reach);
    }

    // The ticks this book's prices step by - its instrument's tick table - which an auction's
    // average is rounded to and a market order sweeps through. A book handed none steps by one.
    void ticked(Ticks ticks) { ticks_ = std::move(ticks); }

    // An order held without crossing: an auction collects, and nothing trades until it uncrosses.
    // The book may stand crossed while it does.
    // An order never to rest has nothing it could trade with as it arrives, so it is eliminated - the
    // simulator's reading of a time in force no venue document here states for an auction.
    void hold(Order order) { on_accepted_(order); if (order.lifetime == Lifetime::Immediate) on_eliminated_(order); else rest(order); }

    // The price an auction would cross at now, inside the band [floor, ceiling]. Of every price an
    // order is limited to - one beyond the band at the limit it is willing at, a buy above the
    // ceiling at the ceiling and a sell below the floor at the floor; a market order has no price
    // of its own:
    //   the most quantity executable,
    //   then the least surplus left on the heavier side,
    //   then the market's pressure: the higher price when buyers are left over, the lower when
    //   sellers are,
    //   then the nearest the settlement price, which is weighed whether or not an order rests
    //   there,
    //   then the higher price.
    // Checked against a venue's feed rather than assumed. Over one captured trading day, wherever the
    // book its feed showed was all the auction held, this is the price and quantity it published in
    // 9,481 of 9,484 indicatives (opening, intraday and closing; band 10% of the reference, rounded
    // in to a tick). Two that differ balance exactly, with no surplus to press either way, and the
    // venue's choice between those prices is not this rule's; the third is not explained. One day
    // was not enough to say more.
    Indicative indicative(std::int64_t reference,
                          std::int64_t floor   = std::numeric_limits<std::int64_t>::min(),
                          std::int64_t ceiling = std::numeric_limits<std::int64_t>::max()) const {
        Indicative best{};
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
                distance(price) != distance(best.price) ? distance(price) < distance(best.price) :
                                          price > best.price;
            if (best.qty == 0 || better) best = Indicative{ price, qty, surplus, buyers };
        };
        for (const auto& level : bids_) {
            if (level.first != market(Side::Buy) && level.first >= floor) take(std::min(level.first, ceiling));
        }
        for (const auto& level : asks_) {
            if (level.first != market(Side::Sell) && level.first <= ceiling) take(std::max(level.first, floor));
        }
        if (reference >= floor && reference <= ceiling) take(reference);  // the settlement price, whether or not an order rests there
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
            traded_ = at.price;   // the last price it traded at, which a cross's price may be tested against
            ++fills_;   // and one more fill: the day traded
            buy.qty  -= fill;
            sell.qty -= fill;
            left     -= fill;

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
        on_accepted_(order);   // taken, before anything it makes of it
        order.price = price;
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level == price; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level == price; });

        if (order.qty == 0) return;
        if (order.lifetime == Lifetime::Immediate || order.price == market(order.side)) on_eliminated_(order);   // never to rest: what is left goes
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
                on_trade_(Trade{ in.id, resting.id, best->first, fill, ++matches_ });
                traded_ = best->first;   // the last price it traded at, which a cross's price may be tested against
                ++fills_;   // and one more fill: the day traded
                in.qty -= fill;
                resting.qty -= fill;
                if (resting.qty == 0) queue.pop_front();
            }
            if (queue.empty()) opposite.erase(best);
        }
    }

    void rest(const Order& o) {
        if (o.side == Side::Buy) bids_[o.price].push_back(o);
        else                     asks_[o.price].push_back(o);
        on_rest_(o);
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

    OnTrade    on_trade_;
    OnRest     on_rest_;
    OnCanceled on_canceled_;
    OnEliminated on_eliminated_;
    OnAccepted   on_accepted_;
    std::uint64_t matches_ = 0;
    std::map<std::int64_t, std::deque<Order>, std::greater<std::int64_t>> bids_;  // best = highest
    std::map<std::int64_t, std::deque<Order>>                            asks_;  // best = lowest
    Ticks ticks_;                                                        // the prices it steps by, an average rounded to them
    int           daily_ = 0;   // the daily limits, in percent either side of the reference; 0 for none
    std::int64_t  daily_reference_ = 0;
    std::int64_t  daily_lower_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  daily_upper_ = std::numeric_limits<std::int64_t>::max();
    std::int64_t  traded_ = 0;   // the last price it traded at, 0 before it has
    std::uint64_t fills_ = 0;   // how many fills it has made, which say whether a day traded
};}
