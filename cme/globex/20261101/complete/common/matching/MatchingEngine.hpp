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
enum class Lifetime : std::uint8_t { Session, Canceled, Immediate, Date };

struct Order {
    std::uint64_t id;
    Side          side;
    std::int64_t  price;   // in ticks
    std::uint64_t qty;
    std::uint64_t maker = 0;  // the lead market maker that entered it, by the number the venue gives it; 0 for none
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
    std::uint64_t event = 0;     // the match event it is part of: the aggression that made it, numbered by its book and then by the venue
    std::uint64_t execution = 0; // the venue's own number for the fill, unique across its books and engines, given by the engine that made it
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

// The algorithms a book may allocate a price level by, each as its allocation chart draws it.
// price_time is time order alone, which a book given nothing allocates by.
enum class Algorithm : std::uint8_t { price_time, fifo, pro_rata, allocation, threshold_pro_rata, threshold_pro_rata_with_lmm, fifo_with_top_order_and_lmm, fifo_with_lmm, configurable };

// A product's lead market maker: the number the venue gives it, which its orders carry, and the
// percent of a match it is allotted.
struct Lmm {
    std::uint64_t maker;
    std::uint64_t percentage;
};

// A book's algorithm and the parameters its product is configured with. An allocation below
// pro_rata_minimum is no allocation; an order is TOP only with at least top_minimum lots, and takes
// no more than top_maximum lots as TOP - zero is no limit - nor more of an aggressor than
// top_percentage percent of it. A split designates fifo_percentage percent to time order and the
// rest to Pro Rata, and leveling says whether what Pro Rata leaves by rounding is leveled. top says
// whether the product takes TOP at all, where its algorithm lets TOP be configured off.
struct Allocation {
    Algorithm     algorithm        = Algorithm::price_time;
    std::uint64_t pro_rata_minimum = 1;
    std::uint64_t top_minimum      = 1;
    std::uint64_t top_maximum      = 0;
    std::uint64_t top_percentage   = 100;
    std::uint64_t fifo_percentage  = 100;
    bool          leveling         = false;
    bool          top              = true;
    std::vector<Lmm> lmms          = {};   // none where the product has no lead market maker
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


    // The algorithm this book allocates a level by, and the parameters its product is configured
    // with; a book given none allocates in time order.
    void allocate(Allocation allocation) { allocation_ = allocation; }
    void on_new_order(Order order) {
        on_accepted_(order);   // taken, before anything it makes of it
        const std::uint64_t matched = matches_;
        if (order.side == Side::Buy)
            cross(order, asks_, [&](std::int64_t level) { return level <= order.price; });
        else
            cross(order, bids_, [&](std::int64_t level) { return level >= order.price; });
        if (matches_ != matched) ++events_;   // it traded: one match event, every fill of it numbered so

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

    bool on_cancel(std::uint64_t id) {
        Order removed{};
        if (!erase(bids_, id, removed) && !erase(asks_, id, removed)) return false;
        uncrown(id);   // canceling the TOP order gives TOP to no one
        on_canceled_(removed);
        return true;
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
    // Held to the venue's published indicatives rather than assumed (opening, intraday and closing;
    // band 10% of the reference, rounded in to a tick). Where two prices balance exactly, with no
    // surplus to press either way, the venue's choice between them is not this rule's.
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
            level(in, queue, best->first);
            if (queue.empty()) opposite.erase(best);
        }
    }

    void rest(const Order& o) {
        crown(o);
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

    // One price level a match reaches, allocated as the chart of the book's algorithm draws it, from
    // the state it starts in; a book given none allocates in time order.
    void level(Order& in, std::deque<Order>& queue, std::int64_t price) {
        switch (allocation_.algorithm) {
            case Algorithm::fifo: allocate_fifo_fifo(in, queue, price); break;
            case Algorithm::pro_rata: allocate_pro_rata_exception(in, queue, price); break;
            case Algorithm::allocation: allocate_allocation_exception(in, queue, price); break;
            case Algorithm::threshold_pro_rata: allocate_threshold_pro_rata_exception(in, queue, price); break;
            case Algorithm::threshold_pro_rata_with_lmm: allocate_threshold_pro_rata_with_lmm_exception(in, queue, price); break;
            case Algorithm::fifo_with_top_order_and_lmm: allocate_fifo_with_top_order_and_lmm_exception(in, queue, price); break;
            case Algorithm::fifo_with_lmm: allocate_fifo_with_lmm_exception(in, queue, price); break;
            case Algorithm::configurable: allocate_configurable_exception(in, queue, price); break;
            default: fifo(in, queue, price); break;
        }
    }

    // What rests at the level.
    static std::uint64_t resting(const std::deque<Order>& queue) {
        std::uint64_t resting = 0;
        for (const auto& o : queue) resting += o.qty;
        return resting;
    }

    void fill(Order& in, Order& resting, std::int64_t price, std::uint64_t qty) {
        on_trade_(Trade{ in.id, resting.id, price, qty, ++matches_, Cross::None, events_ + 1 });
        in.qty -= qty;
        resting.qty -= qty;
    }

    // Time order, earliest first.
    void fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        while (in.qty > 0 && !queue.empty()) {
            Order& resting = queue.front();
            fill(in, resting, price, std::min(in.qty, resting.qty));
            if (resting.qty == 0) { uncrown(resting.id); queue.pop_front(); }
        }
    }

    // What a step filled completely leaves the level.
    void sweep(std::deque<Order>& queue) {
        for (auto at = queue.begin(); at != queue.end();) {
            if (at->qty == 0) { uncrown(at->id); at = queue.erase(at); }
            else ++at;
        }
    }

    // FIFO (F), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_fifo_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // Pro-Rata (C), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_pro_rata_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_pro_rata_fifo(in, queue, price); return; }
        if (in.qty < resting(queue)) { allocate_pro_rata_pro_rata(in, queue, price); return; }
    }

    void allocate_pro_rata_pro_rata(Order& in, std::deque<Order>& queue, std::int64_t price) {
        pro_rata(in, queue, price, allocation_.pro_rata_minimum);
        if (in.qty > 0) { allocate_pro_rata_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_pro_rata_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // Allocation (A), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_allocation_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_allocation_fifo(in, queue, price); return; }
        if (in.qty < resting(queue)) { allocate_allocation_top(in, queue, price); return; }
    }

    void allocate_allocation_top(Order& in, std::deque<Order>& queue, std::int64_t price) {
        top(in, queue, price, allocation_.top_maximum, 100);
        if (in.qty > 0) { allocate_allocation_pro_rata(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_allocation_pro_rata(Order& in, std::deque<Order>& queue, std::int64_t price) {
        pro_rata(in, queue, price, allocation_.pro_rata_minimum);
        if (in.qty > 0) { allocate_allocation_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_allocation_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // Threshold Pro-Rata (O), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_threshold_pro_rata_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_threshold_pro_rata_fifo(in, queue, price); return; }
        if (in.qty < resting(queue)) { allocate_threshold_pro_rata_top(in, queue, price); return; }
    }

    void allocate_threshold_pro_rata_top(Order& in, std::deque<Order>& queue, std::int64_t price) {
        top(in, queue, price, allocation_.top_maximum, allocation_.top_percentage);
        if (in.qty > 0) { allocate_threshold_pro_rata_pro_rata(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_threshold_pro_rata_pro_rata(Order& in, std::deque<Order>& queue, std::int64_t price) {
        pro_rata(in, queue, price, allocation_.pro_rata_minimum);
        if (in.qty > 0) { allocate_threshold_pro_rata_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_threshold_pro_rata_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // Threshold Pro-Rata with LMM (Q), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_threshold_pro_rata_with_lmm_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_threshold_pro_rata_with_lmm_fifo(in, queue, price); return; }
        if (in.qty < resting(queue)) { allocate_threshold_pro_rata_with_lmm_top(in, queue, price); return; }
    }

    void allocate_threshold_pro_rata_with_lmm_top(Order& in, std::deque<Order>& queue, std::int64_t price) {
        top(in, queue, price, allocation_.top_maximum, allocation_.top_percentage);
        if (in.qty > 0) { allocate_threshold_pro_rata_with_lmm_lmm(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_threshold_pro_rata_with_lmm_lmm(Order& in, std::deque<Order>& queue, std::int64_t price) {
        lmm(in, queue, price);
        if (in.qty > 0) { allocate_threshold_pro_rata_with_lmm_pro_rata(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_threshold_pro_rata_with_lmm_pro_rata(Order& in, std::deque<Order>& queue, std::int64_t price) {
        pro_rata(in, queue, price, allocation_.pro_rata_minimum);
        if (in.qty > 0) { allocate_threshold_pro_rata_with_lmm_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_threshold_pro_rata_with_lmm_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // FIFO with Top Order and LMM (S), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_fifo_with_top_order_and_lmm_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_fifo_with_top_order_and_lmm_fifo(in, queue, price); return; }
        if (in.qty < resting(queue)) { allocate_fifo_with_top_order_and_lmm_top(in, queue, price); return; }
    }

    void allocate_fifo_with_top_order_and_lmm_top(Order& in, std::deque<Order>& queue, std::int64_t price) {
        top(in, queue, price, allocation_.top_maximum, 100);
        if (in.qty > 0) { allocate_fifo_with_top_order_and_lmm_lmm(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_fifo_with_top_order_and_lmm_lmm(Order& in, std::deque<Order>& queue, std::int64_t price) {
        lmm(in, queue, price);
        if (in.qty > 0) { allocate_fifo_with_top_order_and_lmm_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_fifo_with_top_order_and_lmm_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // FIFO with LMM (T), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_fifo_with_lmm_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_fifo_with_lmm_fifo(in, queue, price); return; }
        if (in.qty < resting(queue)) { allocate_fifo_with_lmm_lmm(in, queue, price); return; }
    }

    void allocate_fifo_with_lmm_lmm(Order& in, std::deque<Order>& queue, std::int64_t price) {
        lmm(in, queue, price);
        if (in.qty > 0) { allocate_fifo_with_lmm_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_fifo_with_lmm_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // Configurable (K), as its allocation chart draws it: a function for each
    // state, which takes the steps it is entered with and leaves by the first transition whose
    // guard holds.
    void allocate_configurable_exception(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty >= resting(queue)) { allocate_configurable_fifo(in, queue, price); return; }
        if (in.qty < resting(queue) && allocation_.top == true) { allocate_configurable_top(in, queue, price); return; }
        if (in.qty < resting(queue) && allocation_.top == false) { allocate_configurable_lmm(in, queue, price); return; }
    }

    void allocate_configurable_top(Order& in, std::deque<Order>& queue, std::int64_t price) {
        top(in, queue, price, allocation_.top_maximum, allocation_.top_percentage);
        if (in.qty > 0) { allocate_configurable_lmm(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_configurable_lmm(Order& in, std::deque<Order>& queue, std::int64_t price) {
        lmm(in, queue, price);
        if (in.qty > 0) { allocate_configurable_split(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_configurable_split(Order& in, std::deque<Order>& queue, std::int64_t price) {
        split(in, queue, price, allocation_.fifo_percentage);
        if (in.qty > 0) { allocate_configurable_pro_rata(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_configurable_pro_rata(Order& in, std::deque<Order>& queue, std::int64_t price) {
        pro_rata(in, queue, price, allocation_.pro_rata_minimum);
        if (in.qty > 0 && allocation_.leveling == true) { allocate_configurable_leveling(in, queue, price); return; }
        if (in.qty > 0 && allocation_.leveling == false) { allocate_configurable_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_configurable_leveling(Order& in, std::deque<Order>& queue, std::int64_t price) {
        leveling(in, queue, price);
        if (in.qty > 0) { allocate_configurable_fifo(in, queue, price); return; }
        if (in.qty == 0) return;   // Done
    }

    void allocate_configurable_fifo(Order& in, std::deque<Order>& queue, std::int64_t price) {
        fifo(in, queue, price);
    }

    // Pro Rata: each order's working quantity over the level's, times what the aggressor has left,
    // rounded down - every share worked out before any is filled - and a share below minimum is no
    // share. What rounding leaves goes on to the next step.
    void pro_rata(Order& in, std::deque<Order>& queue, std::int64_t price, std::uint64_t minimum) {
        unshared_.clear();
        if (in.qty == 0) return;
        const std::uint64_t working = resting(queue);
        if (working == 0) return;
        const std::uint64_t match = std::min(in.qty, working);
        std::vector<std::uint64_t> shares;
        shares.reserve(queue.size());
        for (const auto& o : queue) {
            // Widened for the product: two quantities may not fit a 64 bit product between them.
            const auto share = static_cast<std::uint64_t>(static_cast<unsigned __int128>(o.qty) * match / working);
            shares.push_back(share >= minimum ? share : 0);
            if (shares.back() == 0) unshared_.push_back(o.id);   // worked out, and given nothing
        }
        for (std::size_t at = 0; at < queue.size() && in.qty > 0; ++at)
            if (shares[at] > 0) fill(in, queue[at], price, std::min(shares[at], in.qty));
        sweep(queue);
    }

    // TOP: the order that bettered its side of the market, with at least the product's minimum,
    // takes what it can before anyone else at its price: no more than maximum lots as TOP - zero is
    // no limit - nor more than percentage percent of what the aggressor has left, rounded down.
    void top(Order& in, std::deque<Order>& queue, std::int64_t price, std::uint64_t maximum, std::uint64_t percentage) {
        std::uint64_t& crowned = in.side == Side::Buy ? top_ask_ : top_bid_;   // the resting side's
        std::uint64_t& taken   = in.side == Side::Buy ? top_ask_taken_ : top_bid_taken_;
        if (crowned == 0 || in.qty == 0) return;
        // Widened for the product: a quantity times a percentage may not fit 64 bits.
        const auto share = static_cast<std::uint64_t>(static_cast<unsigned __int128>(in.qty) * percentage / 100);
        for (auto& o : queue) {
            if (o.id != crowned) continue;
            const std::uint64_t room = maximum == 0 ? o.qty : std::min(o.qty, maximum - taken);
            const std::uint64_t qty = std::min(share, room);
            if (qty == 0) break;
            fill(in, o, price, qty);
            taken += qty;
            // TOP is held until the order is filled, or has taken the product's maximum.
            if (maximum != 0 && taken >= maximum) crowned = 0;
            break;
        }
        sweep(queue);
    }

    // A side's best level while it can still crown an order that joins it: established by an order
    // that bettered the side but was too small to be TOP, and with no TOP order there since.
    struct Untopped {
        bool         open = false;
        std::int64_t price = 0;
    };

    // An order resting is TOP, given at least the product's minimum, where it betters its side - a
    // new best bid or offer - or joins the side's best level when that level was "established
    // without a TOP order" and "there has not been a TOP order at that price level since it was
    // established" (CME Globex Matching Algorithm Steps - TOP Min). One order a side, and a new TOP
    // takes it from the one before. Any order establishing a level at the marked price marks it
    // afresh, so a level that emptied and came back holds nothing of the one before.
    void crown(const Order& o) {
        if (!allocation_.top || !(allocation_.algorithm == Algorithm::allocation || allocation_.algorithm == Algorithm::threshold_pro_rata || allocation_.algorithm == Algorithm::threshold_pro_rata_with_lmm || allocation_.algorithm == Algorithm::fifo_with_top_order_and_lmm || allocation_.algorithm == Algorithm::configurable)) return;
        const bool buy = o.side == Side::Buy;
        const bool betters = buy
            ? bids_.empty() || o.price > bids_.begin()->first
            : asks_.empty() || o.price < asks_.begin()->first;
        const bool establishes = buy ? bids_.count(o.price) == 0 : asks_.count(o.price) == 0;
        const bool qualifies = o.qty >= allocation_.top_minimum;
        Untopped& untopped = buy ? untopped_bid_ : untopped_ask_;
        const bool joins = !establishes && untopped.open && untopped.price == o.price
                           && (buy ? bids_.begin()->first : asks_.begin()->first) == o.price;
        if (establishes && (betters || untopped.price == o.price)) untopped = Untopped{ betters && !qualifies, o.price };
        if (!qualifies || !(betters || joins)) return;
        untopped.open = false;
        (buy ? top_bid_ : top_ask_) = o.id;
        (buy ? top_bid_taken_ : top_ask_taken_) = 0;
    }

    // An order out of the book is TOP no longer, and gives TOP to no one.
    void uncrown(std::uint64_t id) {
        if (top_bid_ == id) top_bid_ = 0;
        if (top_ask_ == id) top_ask_ = 0;
    }

    // LMM: each lead market maker with orders here is allotted its percentage of what the aggressor
    // had at this step, rounded down to no less than one lot, and its orders here fill that earliest
    // first. The maker whose order here came first is allotted first, so where there is not enough
    // for every one the earlier has it.
    // The TOP order was matched as TOP, and is not one of a maker's orders here.
    void lmm(Order& in, std::deque<Order>& queue, std::int64_t price) {
        if (in.qty == 0) return;
        const std::uint64_t match = in.qty;
        const std::uint64_t crowned = in.side == Side::Buy ? top_ask_ : top_bid_;
        std::vector<const Lmm*> makers;   // each with an order here, in the order its first arrived
        for (const auto& o : queue)
            for (const auto& lmm : allocation_.lmms)
                if (lmm.maker == o.maker && std::find(makers.begin(), makers.end(), &lmm) == makers.end()) makers.push_back(&lmm);
        for (const Lmm* maker : makers) {
            // Widened for the product: a quantity times a percentage may not fit 64 bits.
            std::uint64_t allotted = std::max<std::uint64_t>(1, static_cast<std::uint64_t>(static_cast<unsigned __int128>(match) * maker->percentage / 100));
            for (auto& o : queue) {
                if (in.qty == 0 || allotted == 0) break;
                if (o.maker != maker->maker || o.qty == 0 || o.id == crowned) continue;
                const std::uint64_t qty = std::min({ allotted, o.qty, in.qty });
                fill(in, o, price, qty);
                allotted -= qty;
            }
        }
        sweep(queue);
    }

    // Split, and the time order it designates: of what the aggressor has left, percentage percent -
    // rounded up to the whole lot - is filled in time order now, and the rest is what the Pro Rata
    // after it shares. Split itself fills nothing; the time order it designates is taken here,
    // because what it leaves to Pro Rata is all the aggressor then has.
    void split(Order& in, std::deque<Order>& queue, std::int64_t price, std::uint64_t percentage) {
        // Widened for the product: a quantity times a percentage may not fit 64 bits.
        const auto designated = static_cast<std::uint64_t>((static_cast<unsigned __int128>(in.qty) * percentage + 99) / 100);
        const std::uint64_t left = in.qty - std::min(in.qty, designated);
        while (in.qty > left && !queue.empty()) {
            Order& resting = queue.front();
            fill(in, resting, price, std::min(in.qty - left, resting.qty));
            if (resting.qty == 0) { uncrown(resting.id); queue.pop_front(); }
        }
    }

    // Leveling: what the Pro Rata before it left by rounding, at most a lot each to the orders it
    // worked a share out for and gave nothing - the larger first, then the earlier - while any is left.
    void leveling(Order& in, std::deque<Order>& queue, std::int64_t price) {
        std::vector<Order*> unshared;
        for (auto& o : queue)
            if (o.qty > 0 && std::find(unshared_.begin(), unshared_.end(), o.id) != unshared_.end()) unshared.push_back(&o);
        // The level is in time order, so a stable sort by size keeps the earlier first among equals.
        std::stable_sort(unshared.begin(), unshared.end(), [](const Order* a, const Order* b) { return a->qty > b->qty; });
        for (Order* o : unshared) {
            if (in.qty == 0) break;
            fill(in, *o, price, 1);
        }
        sweep(queue);
    }

    Allocation    allocation_;
    std::uint64_t top_bid_ = 0, top_ask_ = 0;               // the TOP order of each side, 0 for none
    std::uint64_t top_bid_taken_ = 0, top_ask_taken_ = 0;   // what each has taken as TOP
    Untopped      untopped_bid_{}, untopped_ask_{};         // each side's best level established without TOP, while it has had none
    std::vector<std::uint64_t> unshared_;   // the orders the last Pro Rata worked a share out for and gave nothing
    OnTrade    on_trade_;
    OnRest     on_rest_;
    OnCanceled on_canceled_;
    OnEliminated on_eliminated_;
    OnAccepted   on_accepted_;
    std::uint64_t matches_ = 0;
    std::uint64_t events_ = 0;    // the match events it has made, one an aggression that traded
    std::map<std::int64_t, std::deque<Order>, std::greater<std::int64_t>> bids_;  // best = highest
    std::map<std::int64_t, std::deque<Order>>                            asks_;  // best = lowest
    Ticks ticks_;                                                        // the prices it steps by, an average rounded to them
    int           daily_ = 0;   // the daily limits, in percent either side of the reference; 0 for none
    std::int64_t  daily_reference_ = 0;
    std::int64_t  daily_lower_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  daily_upper_ = std::numeric_limits<std::int64_t>::max();
};}
