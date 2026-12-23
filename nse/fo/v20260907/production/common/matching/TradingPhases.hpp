#pragma once

// Generated from the Nse Futures and Options Complete engine chart.
// The phases of a trading day, and what an order arriving in each of them
// meets. The book itself is MatchingEngine.hpp.

#include <cstdint>
#include <limits>

#include "MatchingEngine.hpp"

namespace matching {

// The phases the chart states. The day starts in the first of them.
enum class Phase : std::uint8_t { Closed, PreOpen, LimitOnly, EntryClosed, Matched, Open };
// Why a phase refuses an order, where the chart says: each word its refusals give.
enum class Reason : std::uint8_t { Ineligible, Lifetime, Disclosing, Stop, Tick, Limit, UnderLot, Lot, SelfMatch, Type, Unopened, Band, Disclosure, DisclosedUnderLot, DisclosedLot, DisclosedImmediate, TriggerTick, Trigger, Distance, Reached, Untraded, Halt, Locked };

// What the venue announces as its phases change. The owner publishes each
// through every feed it serves, as that feed's own markings say it.
enum class Announcement : std::uint8_t { PreOpenStarted, MarketOrdersRestricted, PreOpenEnded, StartOfMarketHours, EndOfMarketHours, Suspended, Trading };

// The trading day. An order is given to the phase the venue is in, which
// crosses it, takes it out of the book, or refuses it, as the chart says.
template <typename Engine, typename OnRefused, typename OnAnnounced, typename OnCrossed, typename OnIndicated>
class TradingPhases {
public:
    TradingPhases(Engine& engine, OnRefused on_refused, OnAnnounced on_announced, OnCrossed on_crossed, OnIndicated on_indicated)
        : engine_(engine), on_refused_(on_refused), on_announced_(on_announced), on_crossed_(on_crossed), on_indicated_(on_indicated) {}

    Phase phase() const { return phase_; }

    // How many phase changes the day has been through: a venue that halted and
    // resumed is not one that never opened.
    std::uint64_t phases() const { return phases_; }

    // Is the orderbook stopped for a reason outside its phases? Its day goes on underneath: each change moves its
    // phase and is announced, and crosses nothing.
    bool stopped() const { return stopped_; }

    // Stopped: false where it was already.
    bool stop_trading() {
        if (stopped_) return false;
        stopped_ = true;
        on_announced_(Announcement::Suspended);
        return true;
    }

    // Resumed, as the phase it is in has it: false where it was not stopped.
    bool resume_trading() {
        if (!stopped_) return false;
        stopped_ = false;
        on_announced_(Announcement::Trading);
        return true;
    }

    // The time, in nanoseconds, as the owner hands it with each message it gives the day: what its book's price
    // band's periods end by, and its range's flexes are made by. The day keeps no clock of its own.
    void at(std::int64_t now) { engine_.band_at(now); engine_.flex_at(now); }

    // The price an uncross is drawn towards when two prices would cross as much: the
    // orderbook's reference, which the owner sets from what the venue publishes.
    void reference(std::int64_t price) { reference_ = price; engine_.referenced(price); }

    // The prices an uncross may cross at, the owner's to set: the venue's own limits
    // where it states them, else what its rules put around the reference.
    void band(std::int64_t floor, std::int64_t ceiling) { floor_ = floor; ceiling_ = ceiling; }

    // Is an auction collecting? An owner publishes the indicative price while one is.
    bool collecting() const { return !stopped_ && (phase_ == Phase::PreOpen || phase_ == Phase::LimitOnly); }

    // What the auction being collected for would cross at now, told to the owner with which
    // auction it is; nothing while none is collecting.
    void indicate() {
        if (stopped_) return;
        switch (phase_) {
            case Phase::PreOpen: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::LimitOnly: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            default: return;
        }
    }

    void on_new_order(Order order) {
        if (stopped_) { on_refused_(order, Reason::Halt); return; }   // stopped for a reason outside its phases
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::PreOpen: if (engine_.listed(0)) { on_refused_(order, Reason::Ineligible); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.floor > 0) { on_refused_(order, Reason::Disclosing); return; } if (order.trigger != 0) { on_refused_(order, Reason::Stop); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (engine_.under_lot(order.qty)) { on_refused_(order, Reason::UnderLot); return; } if (engine_.off_lot(order)) { on_refused_(order, Reason::Lot); return; } if (engine_.meets(order)) { engine_.prevent(order); return; } engine_.hold(order); return;
            case Phase::LimitOnly: if (engine_.listed(0)) { on_refused_(order, Reason::Ineligible); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.floor > 0) { on_refused_(order, Reason::Disclosing); return; } if (order.trigger != 0) { on_refused_(order, Reason::Stop); return; } if (order.price == market(order.side)) { on_refused_(order, Reason::Type); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (engine_.under_lot(order.qty)) { on_refused_(order, Reason::UnderLot); return; } if (engine_.off_lot(order)) { on_refused_(order, Reason::Lot); return; } if (engine_.meets(order)) { engine_.prevent(order); return; } engine_.hold(order); return;
            case Phase::EntryClosed: on_refused_(order, Reason::Unopened); return;
            case Phase::Matched: on_refused_(order, Reason::Unopened); return;
            case Phase::Open: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (engine_.beyond_band(order) && !(order.trigger != 0)) { on_refused_(order, Reason::Band); return; } if (engine_.under_lot(order.qty)) { on_refused_(order, Reason::UnderLot); return; } if (engine_.off_lot(order)) { on_refused_(order, Reason::Lot); return; } if (order.floor > order.qty) { on_refused_(order, Reason::Disclosure); return; } if (engine_.under_lot(order.floor)) { on_refused_(order, Reason::DisclosedUnderLot); return; } if (engine_.off_lot(order.floor)) { on_refused_(order, Reason::DisclosedLot); return; } if (order.lifetime == matching::Lifetime::Immediate && order.floor > 0) { on_refused_(order, Reason::DisclosedImmediate); return; } if (engine_.trigger_off_tick(order)) { on_refused_(order, Reason::TriggerTick); return; } if (engine_.trigger_worse(order)) { on_refused_(order, Reason::Trigger); return; } if (engine_.trigger_distant(order)) { on_refused_(order, Reason::Distance); return; } if ((order.trigger != 0 && engine_.reached(order))) { on_refused_(order, Reason::Reached); return; } if (order.price == market(order.side) && !(order.trigger != 0) && engine_.traded() == 0) { on_refused_(order, Reason::Untraded); return; } engine_.on_new_order(order); return;
        }
    }

    // A cancel, answering whether the order was in the book to take out. A phase
    // that refuses cancels holds nothing to take, so it answers no.
    bool on_cancel(std::uint64_t id) {
        switch (phase_) {
            case Phase::Closed: return false;
            case Phase::PreOpen: return engine_.on_cancel(id);
            case Phase::LimitOnly: if (engine_.at_market(id)) { on_refused_.cancel(id, Reason::Locked); return true; } return engine_.on_cancel(id);
            case Phase::EntryClosed: on_refused_.cancel(id, Reason::Unopened); return true;
            case Phase::Matched: on_refused_.cancel(id, Reason::Unopened); return true;
            case Phase::Open: return engine_.on_cancel(id);
        }
        return false;
    }

    // A replace: the order as it now stands, under the id it already has. It is taken
    // out and given again as the phase it arrives in says, so it loses its place; one
    // that was not in the book to take out is refused.
    // One that only lowers the quantity, at the price it rests at, is lowered where it
    // stands, and keeps its place.
    // So does one changing only its duration, at that price for no more than its quantity,
    // taking the duration it states.
    // A replace: the replacement as it is to stand, under its own id, and the order it replaces.
    // One that only lowers the quantity, at the price the order rests at, is lowered where it
    // stands and keeps its place and its id. Any other takes the order out and gives the
    // replacement as the phase it arrives in gives an order: what of it rests is the replace,
    // and one that rests nothing is the replace with nothing left. A refusal leaves the order
    // as it rests.
    void on_replace(Order order, [[maybe_unused]] std::uint64_t replaced) {
        if (stopped_) { on_refused_(order, Reason::Halt); return; }   // stopped for a reason outside its phases
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::PreOpen: if (engine_.listed(0)) { on_refused_(order, Reason::Ineligible); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.floor > 0) { on_refused_(order, Reason::Disclosing); return; } if (order.trigger != 0) { on_refused_(order, Reason::Stop); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (engine_.under_lot(order.qty)) { on_refused_(order, Reason::UnderLot); return; } if (engine_.off_lot(order)) { on_refused_(order, Reason::Lot); return; } if (engine_.meets(order)) { on_refused_(order, Reason::SelfMatch); return; } if (order.trigger == 0 && engine_.lower(replaced, replaced, order.price, order.qty, order.floor, order)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } engine_.hold(order); engine_.replaced(order); return;
            case Phase::LimitOnly: if (engine_.at_market(replaced)) { on_refused_(order, Reason::Locked); return; } if (engine_.listed(0)) { on_refused_(order, Reason::Ineligible); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.floor > 0) { on_refused_(order, Reason::Disclosing); return; } if (order.trigger != 0) { on_refused_(order, Reason::Stop); return; } if (order.price == market(order.side)) { on_refused_(order, Reason::Type); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (engine_.under_lot(order.qty)) { on_refused_(order, Reason::UnderLot); return; } if (engine_.off_lot(order)) { on_refused_(order, Reason::Lot); return; } if (engine_.meets(order)) { on_refused_(order, Reason::SelfMatch); return; } if (order.trigger == 0 && engine_.lower(replaced, replaced, order.price, order.qty, order.floor, order)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } engine_.hold(order); engine_.replaced(order); return;
            case Phase::EntryClosed: on_refused_(order, Reason::Unopened); return;
            case Phase::Matched: on_refused_(order, Reason::Unopened); return;
            case Phase::Open: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (engine_.beyond_band(order) && !(order.trigger != 0)) { on_refused_(order, Reason::Band); return; } if (engine_.under_lot(order.qty)) { on_refused_(order, Reason::UnderLot); return; } if (engine_.off_lot(order)) { on_refused_(order, Reason::Lot); return; } if (order.floor > order.qty) { on_refused_(order, Reason::Disclosure); return; } if (engine_.under_lot(order.floor)) { on_refused_(order, Reason::DisclosedUnderLot); return; } if (engine_.off_lot(order.floor)) { on_refused_(order, Reason::DisclosedLot); return; } if (order.lifetime == matching::Lifetime::Immediate && order.floor > 0) { on_refused_(order, Reason::DisclosedImmediate); return; } if (engine_.trigger_off_tick(order)) { on_refused_(order, Reason::TriggerTick); return; } if (engine_.trigger_worse(order)) { on_refused_(order, Reason::Trigger); return; } if (engine_.trigger_distant(order)) { on_refused_(order, Reason::Distance); return; } if ((order.trigger != 0 && engine_.reached(order))) { on_refused_(order, Reason::Reached); return; } if (order.price == market(order.side) && !(order.trigger != 0) && engine_.traded() == 0) { on_refused_(order, Reason::Untraded); return; } if (order.trigger == 0 && engine_.lower(replaced, replaced, order.price, order.qty, order.floor, order)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } engine_.on_new_order(order); engine_.replaced(order); return;
        }
    }

    // PreOpen: Closed to PreOpen
    bool preopen() {
        if (moved(Phase::Closed, Phase::PreOpen)) {
            on_announced_(Announcement::PreOpenStarted);
            return true;
        }
        return false;
    }

    // LimitOnly: PreOpen to LimitOnly
    bool limitonly() {
        if (moved(Phase::PreOpen, Phase::LimitOnly)) {
            on_announced_(Announcement::MarketOrdersRestricted);
            return true;
        }
        return false;
    }

    // EntryClose: LimitOnly to EntryClosed
    bool entryclose() {
        if (moved(Phase::LimitOnly, Phase::EntryClosed)) return true;
        return false;
    }

    // OrderMatching: EntryClosed to Matched
    bool ordermatching() {
        if (stopped_ && moved(Phase::EntryClosed, Phase::Matched)) {   // stopped: announced, and no auction held
            on_announced_(Announcement::PreOpenEnded);
            return true;
        }
        if (moved(Phase::EntryClosed, Phase::Matched)) {
            const Indicative uncrossed = crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.convert_market(uncrossed.qty > 0 ? uncrossed.price : reference_);   // at the price it crossed at, or the reference where it crossed nothing
            on_announced_(Announcement::PreOpenEnded);
            engine_.publish_collected();   // what the auction left of what it collected, told to the feed
            return true;
        }
        return false;
    }

    // Open: Matched to Open
    bool open() {
        if (moved(Phase::Matched, Phase::Open)) {
            on_announced_(Announcement::StartOfMarketHours);
            engine_.band_start();   // the price band from now
            engine_.flex_start();   // the daily price range flexed from now
            return true;
        }
        return false;
    }

    // LastHalfHour: Open to Open
    bool lasthalfhour() {
        if (moved(Phase::Open, Phase::Open)) {
            engine_.flex_late();   // the last half hour of trading: a flex whose conditions are met from now cools off for less
            engine_.average_open();   // the window the next day's base is averaged over, from now
            return true;
        }
        return false;
    }

    // ClosingRangeHalfHour: Open to Open
    bool closingrangehalfhour() {
        if (moved(Phase::Open, Phase::Open)) {
            engine_.flex_late_closing();   // the last half hour of trading of a book handed a closing range, which ends as its range closes
            return true;
        }
        return false;
    }

    // ClosingRangeWindow: Open to Open
    bool closingrangewindow() {
        if (moved(Phase::Open, Phase::Open)) {
            engine_.flex_window();   // a book handed a closing range averages its fills from now
            return true;
        }
        return false;
    }

    // ClosingRange: Open to Open
    bool closingrange() {
        if (moved(Phase::Open, Phase::Open)) {
            engine_.flex_close();   // and holds its range about that average, flexing no more
            return true;
        }
        return false;
    }

    // Close: Open to Closed
    bool close() {
        if (moved(Phase::Open, Phase::Closed)) {
            on_announced_(Announcement::EndOfMarketHours);
            engine_.band_stop();   // and none from now
            engine_.flex_stop();   // and not from now
            engine_.expire(matching::Lifetime::Session, matching::Elimination::Expired);
            reference_ = engine_.rebased_average(reference_); engine_.referenced(reference_);   // the next day's reference: the average of the window's fills by volume, else the last price traded at, else as it was
            return true;
        }
        return false;
    }

private:
    bool moved(Phase from, Phase to) {
        if (phase_ != from) return false;
        phase_ = to;
        ++phases_;
        return true;
    }

    // An uncross the owner is told of: which auction it ended, what it crossed at, and the
    // match number of its print, numbered after its fills; one that crossed nothing made no
    // execution to number.
    Indicative crossed(Cross cross, Indicative at) {
        on_crossed_(cross, at, at.qty > 0 ? engine_.numbered() : 0);
        return at;
    }

    Engine&       engine_;
    OnRefused     on_refused_;
    OnAnnounced   on_announced_;
    OnCrossed     on_crossed_;
    OnIndicated   on_indicated_;
    Phase         phase_ = Phase::Closed;
    bool          stopped_ = false;   // closed to trading for a reason outside its phases
    std::uint64_t phases_ = 0;
    std::int64_t  reference_ = 0;
    std::int64_t  floor_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  ceiling_ = std::numeric_limits<std::int64_t>::max();
};
}
