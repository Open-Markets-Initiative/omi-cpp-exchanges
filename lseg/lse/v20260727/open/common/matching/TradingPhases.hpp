#pragma once

// Generated from the London Stock Exchange SETS engine chart.
// The phases of a trading day, and what an order arriving in each of them
// meets. The book itself is MatchingEngine.hpp.

#include <cstdint>
#include <limits>
#include <chrono>

#include "MatchingEngine.hpp"
#include "run/Clock.hpp"

namespace matching {

// The phases the chart states. The day starts in the first of them.
enum class Phase : std::uint8_t { PreTrading, OpeningCall, OpeningExtended, OpeningExtendedForMarketOrders, OpeningExtendedForMarketOrdersAndPrice, Regular, Aesp, ClosingCall, ClosingExtended, ClosingExtendedAgain, ClosingExtendedForMarketOrders, ClosingExtendedForMarketOrdersAndPrice, ClosingExtendedForMarketOrdersAndPriceAgain, DelayedCrossing, Crossing, PostClose, Closed };
// Why a phase refuses an order, where the chart says: each word its refusals give.
enum class Reason : std::uint8_t { Unopened, Expired, Lifetime, Tick, Worth, Band, OffClose, Quantity, Gone };

// What the venue announces as its phases change. The owner publishes each
// through every feed it serves, as that feed's own markings say it.
enum class Announcement : std::uint8_t { OpeningCallStarted, OpeningCallExtendedForMarketOrders, OpeningCallExtended, StartOfMarketHours, AespCallStarted, ClosingCallStarted, ClosingCallExtendedForMarketOrders, PostCloseStarted, ClosingCallExtended, ClosingCrossingStarted, PostCloseEnded, EndOfMessages };

// The trading day. An order is given to the phase the venue is in, which
// crosses it, takes it out of the book, or refuses it, as the chart says.
template <typename Engine, typename OnRefused, typename OnAnnounced, typename OnCrossed, typename OnIndicated>
class TradingPhases {
public:
    TradingPhases(Engine& engine, OnRefused on_refused, OnAnnounced on_announced, OnCrossed on_crossed, OnIndicated on_indicated)
        : engine_(engine), on_refused_(on_refused), on_announced_(on_announced), on_crossed_(on_crossed), on_indicated_(on_indicated) {}

    Phase phase() const { return phase_; }

    // When the phase being announced will end, as the timer its change sets says: 0 where it sets none.
    std::int64_t phase_end() const { return phase_end_; }

    // How many phase changes the day has been through: a venue that halted and
    // resumed is not one that never opened.
    std::uint64_t phases() const { return phases_; }

    // The time, in nanoseconds, as the owner hands it with each message it gives the
    // day: what a timer set now is due from. The day keeps no clock of its own.
    void at(std::int64_t now) { now_ = now; }

    // The time come, as the owner's clock hands it: each timer due by then fires, in
    // the order the chart sets them, and is not set again until the chart sets it.
    void clock(std::int64_t now) {
        now_ = now;
        if (!collecting()) engine_.lapse(now);   // what expires by a time of its own, its time come; an auction collecting keeps it until it uncrosses
        if (due_marketorderextension_ != 0 && now >= due_marketorderextension_) {
            due_marketorderextension_ = 0;
            timed_marketorderextension();
        }
        if (due_extension_ != 0 && now >= due_extension_) {
            due_extension_ = 0;
            timed_extension();
        }
        if (due_aesp_ != 0 && now >= due_aesp_) {
            due_aesp_ = 0;
            timed_aesp();
        }
        if (due_crossing_ != 0 && now >= due_crossing_) {
            due_crossing_ = 0;
            timed_crossing();
        }
        indicate_changed();   // and what the auction collecting would cross at, where that has changed
    }

    // What the auction being collected for would cross at, told where it differs from what was
    // last told: the venue's feed says an orderbook's indicative as each order changes it, and
    // never twice the same. Nothing is said while nothing crosses and nothing was said to; once a
    // crossing that was said goes away, that is said - nothing, at no price.
    void indicate_changed() {
        Cross cross = Cross::None;
        switch (phase_) {
            case Phase::OpeningCall: cross = Cross::Opening; break;
            case Phase::OpeningExtended: cross = Cross::Opening; break;
            case Phase::OpeningExtendedForMarketOrders: cross = Cross::Opening; break;
            case Phase::OpeningExtendedForMarketOrdersAndPrice: cross = Cross::Opening; break;
            case Phase::Aesp: cross = Cross::Intraday; break;
            case Phase::ClosingCall: cross = Cross::Closing; break;
            case Phase::ClosingExtended: cross = Cross::Closing; break;
            case Phase::ClosingExtendedAgain: cross = Cross::Closing; break;
            case Phase::ClosingExtendedForMarketOrders: cross = Cross::Closing; break;
            case Phase::ClosingExtendedForMarketOrdersAndPrice: cross = Cross::Closing; break;
            case Phase::ClosingExtendedForMarketOrdersAndPriceAgain: cross = Cross::Closing; break;
            default: told_ = Indicative{}; return;   // no auction collects: the next starts afresh
        }
        const Indicative at = engine_.indicative(reference_, floor_, ceiling_);
        if (at.qty == 0 && told_.qty == 0) return;
        if (at.price == told_.price && at.qty == told_.qty && at.surplus == told_.surplus && at.buyers == told_.buyers) return;
        told_ = at;
        on_indicated_(cross, at);
    }

    // The MarketOrderExtension timer's wait, in nanoseconds, and the seconds it may fire past it at random:
    // the chart's 120s and 30s unless the venue's settings say otherwise.
    void timer_marketorderextension(std::int64_t wait, int within) {
        wait_marketorderextension_ = wait;
        within_marketorderextension_ = within;
    }

    // The Extension timer's wait, in nanoseconds, and the seconds it may fire past it at random:
    // the chart's 300s and 30s unless the venue's settings say otherwise.
    void timer_extension(std::int64_t wait, int within) {
        wait_extension_ = wait;
        within_extension_ = within;
    }

    // The Aesp timer's wait, in nanoseconds, and the seconds it may fire past it at random:
    // the chart's 300s and 30s unless the venue's settings say otherwise.
    void timer_aesp(std::int64_t wait, int within) {
        wait_aesp_ = wait;
        within_aesp_ = within;
    }

    // The Crossing timer's wait, in nanoseconds, and the seconds it may fire past it at random:
    // the chart's 300s and 0s unless the venue's settings say otherwise.
    void timer_crossing(std::int64_t wait, int within) {
        wait_crossing_ = wait;
        within_crossing_ = within;
    }

    // The price an uncross is drawn towards when two prices would cross as much: the
    // orderbook's reference, which the owner sets from what the venue publishes.
    void reference(std::int64_t price) { reference_ = price; engine_.referenced(price); engine_.dynamic_reference(price); }

    // The prices an uncross may cross at, the owner's to set: the venue's own limits
    // where it states them, else what its rules put around the reference.
    void band(std::int64_t floor, std::int64_t ceiling) { floor_ = floor; ceiling_ = ceiling; }

    // What the closing auction crossed at, which trade at last trades at.
    std::int64_t closing_price() const { return close_; }

    // Is an auction collecting? An owner publishes the indicative price while one is.
    bool collecting() const { return phase_ == Phase::OpeningCall || phase_ == Phase::OpeningExtended || phase_ == Phase::OpeningExtendedForMarketOrders || phase_ == Phase::OpeningExtendedForMarketOrdersAndPrice || phase_ == Phase::Aesp || phase_ == Phase::ClosingCall || phase_ == Phase::ClosingExtended || phase_ == Phase::ClosingExtendedAgain || phase_ == Phase::ClosingExtendedForMarketOrders || phase_ == Phase::ClosingExtendedForMarketOrdersAndPrice || phase_ == Phase::ClosingExtendedForMarketOrdersAndPriceAgain; }

    // What the auction being collected for would cross at now, told to the owner with which
    // auction it is; nothing while none is collecting.
    void indicate() {
        switch (phase_) {
            case Phase::OpeningCall: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::OpeningExtended: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::OpeningExtendedForMarketOrders: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::OpeningExtendedForMarketOrdersAndPrice: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::Aesp: on_indicated_(Cross::Intraday, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::ClosingCall: on_indicated_(Cross::Closing, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::ClosingExtended: on_indicated_(Cross::Closing, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::ClosingExtendedAgain: on_indicated_(Cross::Closing, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::ClosingExtendedForMarketOrders: on_indicated_(Cross::Closing, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::ClosingExtendedForMarketOrdersAndPrice: on_indicated_(Cross::Closing, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::ClosingExtendedForMarketOrdersAndPriceAgain: on_indicated_(Cross::Closing, engine_.indicative(reference_, floor_, ceiling_)); return;
            default: return;
        }
    }

    void answer_on_new_order(Order order) {
        order.total = order.qty;   // what it is for, all told
        switch (phase_) {
            case Phase::PreTrading: on_refused_(order, Reason::Unopened); return;
            case Phase::OpeningCall: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::OpeningExtended: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::OpeningExtendedForMarketOrders: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::OpeningExtendedForMarketOrdersAndPrice: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::Regular: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::RegularPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.on_new_order(order); return;
            case Phase::Aesp: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::ClosingCall: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::ClosingExtended: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::ClosingExtendedAgain: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::ClosingExtendedForMarketOrders: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::ClosingExtendedForMarketOrdersAndPrice: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::ClosingExtendedForMarketOrdersAndPriceAgain: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } engine_.hold(order); return;
            case Phase::DelayedCrossing: if (order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.price != close_ && order.price != market(order.side)) { on_refused_(order, Reason::OffClose); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } order.for_phase = true; engine_.on_new_order_at(order, close_); return;
            case Phase::Crossing: if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Expired); return; } if (order.lifetime == matching::Lifetime::Timed && (order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Opening) { on_refused_(order, Reason::Lifetime); return; } if (order.price != close_ && order.price != market(order.side)) { on_refused_(order, Reason::OffClose); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } order.for_phase = true; engine_.on_new_order_at(order, close_); return;
            case Phase::PostClose: on_refused_(order); return;
            case Phase::Closed: on_refused_(order); return;
        }
    }

    // An order the book would trade at or past its static limit is not traded there: the
    // book says so once the phase has given it the order, and the day moves as the chart says.
    void on_new_order(Order order) {
        answer_on_new_order(order);
        if (engine_.limited()) {
            limited();
        }
        indicate_changed();   // what the auction collecting would cross at, told as soon as an order changes it
    }

    // A cancel, answering whether the order was in the book to take out. A phase
    // that refuses cancels holds nothing to take, so it answers no.
    bool answer_on_cancel(std::uint64_t id) {
        switch (phase_) {
            case Phase::PreTrading: return false;
            case Phase::OpeningCall: return engine_.on_cancel(id);
            case Phase::OpeningExtended: return engine_.on_cancel(id);
            case Phase::OpeningExtendedForMarketOrders: return engine_.on_cancel(id);
            case Phase::OpeningExtendedForMarketOrdersAndPrice: return engine_.on_cancel(id);
            case Phase::Regular: return engine_.on_cancel(id);
            case Phase::Aesp: return engine_.on_cancel(id);
            case Phase::ClosingCall: return engine_.on_cancel(id);
            case Phase::ClosingExtended: return engine_.on_cancel(id);
            case Phase::ClosingExtendedAgain: return engine_.on_cancel(id);
            case Phase::ClosingExtendedForMarketOrders: return engine_.on_cancel(id);
            case Phase::ClosingExtendedForMarketOrdersAndPrice: return engine_.on_cancel(id);
            case Phase::ClosingExtendedForMarketOrdersAndPriceAgain: return engine_.on_cancel(id);
            case Phase::DelayedCrossing: return engine_.on_cancel(id);
            case Phase::Crossing: return engine_.on_cancel(id);
            case Phase::PostClose: return engine_.on_cancel(id);
            case Phase::Closed: return false;
        }
        return false;
    }

    // What the auction collecting would cross at, told once the phase has answered.
    bool on_cancel(std::uint64_t id) {
        const bool answered = answer_on_cancel(id);
        indicate_changed();   // what the auction collecting would cross at, told as soon as an order changes it
        return answered;
    }

    // A replace: the order as it now stands, under the id it already has. It is taken
    // out and given again as the phase it arrives in says, so it loses its place; one
    // that was not in the book to take out is refused.
    // One that only lowers the quantity, at the price it rests at, is lowered where it
    // stands, and keeps its place.
    // A replace: the replacement as it is to stand, under its own id, and the order it replaces.
    // One that only lowers the quantity, at the price the order rests at, is lowered where it
    // stands and keeps its place and its id. Any other takes the order out and gives the
    // replacement as the phase it arrives in gives an order: what of it rests is the replace,
    // and one that rests nothing is the replace with nothing left. A refusal leaves the order
    // as it rests.
    void answer_on_replace(Order order, [[maybe_unused]] std::uint64_t replaced) {
        switch (phase_) {
            case Phase::PreTrading: on_refused_(order, Reason::Unopened); return;
            case Phase::OpeningCall: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::OpeningExtended: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::OpeningExtendedForMarketOrders: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::OpeningExtendedForMarketOrdersAndPrice: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::Regular: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::RegularPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.on_new_order(order); engine_.replaced(order); return;
            case Phase::Aesp: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::ClosingCall: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::ClosingExtended: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::ClosingExtendedAgain: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::ClosingExtendedForMarketOrders: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::ClosingExtendedForMarketOrdersAndPrice: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::ClosingExtendedForMarketOrdersAndPriceAgain: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (engine_.marketable(order) && engine_.beyond(order, Tolerance::AuctionPriceCollar)) { on_refused_(order, Reason::Band); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price, order.qty)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.hold(order); engine_.replaced(order); return;
            case Phase::DelayedCrossing: if (order.price != close_ && order.price != market(order.side)) { on_refused_(order, Reason::OffClose); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price == market(order.side) ? close_ : order.price, order.qty)) return; order.for_phase = engine_.for_phase(replaced); if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.on_new_order_at(order, close_); engine_.replaced(order); return;
            case Phase::Crossing: if (order.price != close_ && order.price != market(order.side)) { on_refused_(order, Reason::OffClose); return; } if (engine_.exceeds(order, MostValue::MaximumOrderValue)) { on_refused_(order, Reason::Worth); return; } if (const std::uint64_t done = engine_.executed(replaced); order.qty <= done) { on_refused_(order, Reason::Quantity); return; } else { order.total = order.qty; order.qty -= done; } if (engine_.lower(replaced, replaced, order.price == market(order.side) ? close_ : order.price, order.qty)) return; order.for_phase = engine_.for_phase(replaced); if (!engine_.take_replaced(replaced)) { on_refused_(order, Reason::Gone); return; } order.expires = engine_.expires_replaced(); engine_.on_new_order_at(order, close_); engine_.replaced(order); return;
            case Phase::PostClose: on_refused_(order); return;
            case Phase::Closed: on_refused_(order); return;
        }
    }

    // An order the book would trade at or past its static limit is not traded there: the
    // book says so once the phase has given it the order, and the day moves as the chart says.
    void on_replace(Order order, std::uint64_t replaced) {
        answer_on_replace(order, replaced);
        if (engine_.limited()) {
            limited();
        }
        indicate_changed();   // what the auction collecting would cross at, told as soon as an order changes it
    }

    // OpeningCall: PreTrading to OpeningCall
    bool openingcall() {
        if (moved(Phase::PreTrading, Phase::OpeningCall)) {
            engine_.begin();   // the book's day began: its next trade sets its opening price
            on_announced_(Announcement::OpeningCallStarted);
            return true;
        }
        return false;
    }

    // RegularTrading: OpeningCall to OpeningExtendedForMarketOrders, OpeningCall to OpeningExtended, OpeningCall to Regular
    bool regulartrading() {
        if (phase_ == Phase::OpeningCall && engine_.markets_unmatched(engine_.indicative(reference_, floor_, ceiling_)) && moved(Phase::OpeningCall, Phase::OpeningExtendedForMarketOrders)) {
            phase_end_ = now_ + wait_marketorderextension_;   // when what is announced ends: the MarketOrderExtension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::OpeningCallExtendedForMarketOrders);
            due_marketorderextension_ = now_ + wait_marketorderextension_ + drawn(now_, within_marketorderextension_);   // the MarketOrderExtension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::OpeningCall && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::OpeningPriceMonitoring) && moved(Phase::OpeningCall, Phase::OpeningExtended)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::OpeningCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::OpeningCall, Phase::Regular)) {
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            engine_.expire(matching::Lifetime::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        return false;
    }

    // ClosingCall: Regular to ClosingCall, Aesp to ClosingCall
    bool closingcall() {
        if (moved(Phase::Regular, Phase::ClosingCall)) {
            engine_.open_marked_window();   // the closing window, the midpoint noted: its trades from now are what it closes at
            on_announced_(Announcement::ClosingCallStarted);
            return true;
        }
        if (moved(Phase::Aesp, Phase::ClosingCall)) {
            engine_.open_marked_window();   // the closing window, the midpoint noted: its trades from now are what it closes at
            on_announced_(Announcement::ClosingCallStarted);
            return true;
        }
        return false;
    }

    // ClosingCrossing: ClosingCall to ClosingExtendedForMarketOrders, ClosingCall to PostClose, ClosingCall to ClosingExtended, ClosingCall to Crossing
    bool closingcrossing() {
        if (phase_ == Phase::ClosingCall && engine_.markets_unmatched(engine_.indicative(reference_, floor_, ceiling_)) && moved(Phase::ClosingCall, Phase::ClosingExtendedForMarketOrders)) {
            phase_end_ = now_ + wait_marketorderextension_;   // when what is announced ends: the MarketOrderExtension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtendedForMarketOrders);
            due_marketorderextension_ = now_ + wait_marketorderextension_ + drawn(now_, within_marketorderextension_);   // the MarketOrderExtension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingCall && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingCall, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (phase_ == Phase::ClosingCall && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::ClosingFirstPriceMonitoring) && moved(Phase::ClosingCall, Phase::ClosingExtended)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::ClosingCall, Phase::Crossing)) {
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            return true;
        }
        return false;
    }

    // PostClose: Crossing to PostClose
    bool postclose() {
        if (moved(Phase::Crossing, Phase::PostClose)) {
            engine_.expire_for_phase();   // what was entered to live until the phase ended
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        return false;
    }

    // End: PostClose to Closed
    bool end() {
        if (moved(Phase::PostClose, Phase::Closed)) {
            engine_.expire(matching::Lifetime::Session);
            on_announced_(Announcement::PostCloseEnded);
            on_announced_(Announcement::EndOfMessages);
            return true;
        }
        return false;
    }

    // Timer MarketOrderExtension: OpeningExtendedForMarketOrders to OpeningExtendedForMarketOrdersAndPrice, OpeningExtendedForMarketOrders to Regular, OpeningExtendedForMarketOrdersAndPrice to Regular, ClosingExtendedForMarketOrders to PostClose, ClosingExtendedForMarketOrders to ClosingExtendedForMarketOrdersAndPrice, ClosingExtendedForMarketOrders to DelayedCrossing, ClosingExtendedForMarketOrdersAndPrice to PostClose, ClosingExtendedForMarketOrdersAndPrice to ClosingExtendedForMarketOrdersAndPriceAgain, ClosingExtendedForMarketOrdersAndPrice to DelayedCrossing, ClosingExtendedForMarketOrdersAndPriceAgain to PostClose, ClosingExtendedForMarketOrdersAndPriceAgain to DelayedCrossing
    bool timed_marketorderextension() {
        if (phase_ == Phase::OpeningExtendedForMarketOrders && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::OpeningPriceMonitoring) && moved(Phase::OpeningExtendedForMarketOrders, Phase::OpeningExtendedForMarketOrdersAndPrice)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::OpeningCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::OpeningExtendedForMarketOrders, Phase::Regular)) {
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            engine_.expire(matching::Lifetime::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        if (moved(Phase::OpeningExtendedForMarketOrdersAndPrice, Phase::Regular)) {
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            engine_.expire(matching::Lifetime::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrders && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtendedForMarketOrders, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrders && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::ClosingFirstPriceMonitoring) && moved(Phase::ClosingExtendedForMarketOrders, Phase::ClosingExtendedForMarketOrdersAndPrice)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::ClosingExtendedForMarketOrders, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrdersAndPrice && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtendedForMarketOrdersAndPrice, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrdersAndPrice && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::ClosingSecondPriceMonitoring) && moved(Phase::ClosingExtendedForMarketOrdersAndPrice, Phase::ClosingExtendedForMarketOrdersAndPriceAgain)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::ClosingExtendedForMarketOrdersAndPrice, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrdersAndPriceAgain && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtendedForMarketOrdersAndPriceAgain, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (moved(Phase::ClosingExtendedForMarketOrdersAndPriceAgain, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        return false;
    }

    // Timer Extension: OpeningExtended to OpeningExtendedForMarketOrdersAndPrice, OpeningExtended to Regular, OpeningExtendedForMarketOrdersAndPrice to Regular, ClosingExtended to ClosingExtendedForMarketOrdersAndPrice, ClosingExtended to PostClose, ClosingExtended to ClosingExtendedAgain, ClosingExtended to DelayedCrossing, ClosingExtendedAgain to ClosingExtendedForMarketOrdersAndPriceAgain, ClosingExtendedAgain to PostClose, ClosingExtendedAgain to DelayedCrossing, ClosingExtendedForMarketOrdersAndPrice to PostClose, ClosingExtendedForMarketOrdersAndPrice to ClosingExtendedForMarketOrdersAndPriceAgain, ClosingExtendedForMarketOrdersAndPrice to DelayedCrossing, ClosingExtendedForMarketOrdersAndPriceAgain to PostClose, ClosingExtendedForMarketOrdersAndPriceAgain to DelayedCrossing
    bool timed_extension() {
        if (phase_ == Phase::OpeningExtended && engine_.markets_unmatched(engine_.indicative(reference_, floor_, ceiling_)) && moved(Phase::OpeningExtended, Phase::OpeningExtendedForMarketOrdersAndPrice)) {
            phase_end_ = now_ + wait_marketorderextension_;   // when what is announced ends: the MarketOrderExtension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::OpeningCallExtendedForMarketOrders);
            due_marketorderextension_ = now_ + wait_marketorderextension_ + drawn(now_, within_marketorderextension_);   // the MarketOrderExtension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::OpeningExtended, Phase::Regular)) {
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            engine_.expire(matching::Lifetime::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        if (moved(Phase::OpeningExtendedForMarketOrdersAndPrice, Phase::Regular)) {
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            engine_.expire(matching::Lifetime::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        if (phase_ == Phase::ClosingExtended && engine_.markets_unmatched(engine_.indicative(reference_, floor_, ceiling_)) && moved(Phase::ClosingExtended, Phase::ClosingExtendedForMarketOrdersAndPrice)) {
            phase_end_ = now_ + wait_marketorderextension_;   // when what is announced ends: the MarketOrderExtension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtendedForMarketOrders);
            due_marketorderextension_ = now_ + wait_marketorderextension_ + drawn(now_, within_marketorderextension_);   // the MarketOrderExtension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtended && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtended, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (phase_ == Phase::ClosingExtended && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::ClosingSecondPriceMonitoring) && moved(Phase::ClosingExtended, Phase::ClosingExtendedAgain)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::ClosingExtended, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtendedAgain && engine_.markets_unmatched(engine_.indicative(reference_, floor_, ceiling_)) && moved(Phase::ClosingExtendedAgain, Phase::ClosingExtendedForMarketOrdersAndPriceAgain)) {
            phase_end_ = now_ + wait_marketorderextension_;   // when what is announced ends: the MarketOrderExtension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtendedForMarketOrders);
            due_marketorderextension_ = now_ + wait_marketorderextension_ + drawn(now_, within_marketorderextension_);   // the MarketOrderExtension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtendedAgain && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtendedAgain, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (moved(Phase::ClosingExtendedAgain, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrdersAndPrice && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtendedForMarketOrdersAndPrice, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrdersAndPrice && engine_.beyond(engine_.indicative(reference_, floor_, ceiling_), Tolerance::ClosingSecondPriceMonitoring) && moved(Phase::ClosingExtendedForMarketOrdersAndPrice, Phase::ClosingExtendedForMarketOrdersAndPriceAgain)) {
            phase_end_ = now_ + wait_extension_;   // when what is announced ends: the Extension timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::ClosingCallExtended);
            due_extension_ = now_ + wait_extension_ + drawn(now_, within_extension_);   // the Extension timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (moved(Phase::ClosingExtendedForMarketOrdersAndPrice, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        if (phase_ == Phase::ClosingExtendedForMarketOrdersAndPriceAgain && engine_.indicative(reference_, floor_, ceiling_).qty == 0 && moved(Phase::ClosingExtendedForMarketOrdersAndPriceAgain, Phase::PostClose)) {
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        if (moved(Phase::ClosingExtendedForMarketOrdersAndPriceAgain, Phase::DelayedCrossing)) {
            phase_end_ = now_ + wait_crossing_;   // when what is announced ends: the Crossing timer's wait from now, and nothing of what it may wait past it at random
            close_ = closed(crossed(Cross::Closing, engine_.uncross(Cross::Closing, reference_, floor_, ceiling_)));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            close_ = engine_.close_marked(reference_);   // the closing price, which trade at last trades at
            engine_.eliminate_market();
            on_announced_(Announcement::ClosingCrossingStarted);
            due_crossing_ = now_ + wait_crossing_ + drawn(now_, within_crossing_);   // the Crossing timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        return false;
    }

    // Timer Aesp: Aesp to Regular
    bool timed_aesp() {
        if (moved(Phase::Aesp, Phase::Regular)) {
            crossed(Cross::Intraday, engine_.uncross(Cross::Intraday, reference_, floor_, ceiling_));
            engine_.lapse(now_);   // and what the auction kept past its own time leaves the book, now it has uncrossed
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        return false;
    }

    // Timer Crossing: DelayedCrossing to PostClose
    bool timed_crossing() {
        if (moved(Phase::DelayedCrossing, Phase::PostClose)) {
            engine_.expire_for_phase();   // what was entered to live until the phase ended
            on_announced_(Announcement::PostCloseStarted);
            return true;
        }
        return false;
    }

    // Book limited: Regular to Aesp
    bool limited() {
        if (moved(Phase::Regular, Phase::Aesp)) {
            phase_end_ = now_ + wait_aesp_;   // when what is announced ends: the Aesp timer's wait from now, and nothing of what it may wait past it at random
            on_announced_(Announcement::AespCallStarted);
            due_aesp_ = now_ + wait_aesp_ + drawn(now_, within_aesp_);   // the Aesp timer: its wait from now, and up to its seconds at random past it
            phase_end_ = 0;
            return true;
        }
        return false;
    }

private:
    // The date of a time, YYYYMMDD, in the venue's zone ([clock] zone): the day an order's expiry is set against.
    static std::uint32_t date_of(std::int64_t now) {
        const auto local = sim::clock::venue_zone()->to_local(std::chrono::sys_time<std::chrono::nanoseconds>{ std::chrono::nanoseconds{ now } });
        const std::chrono::year_month_day date{ std::chrono::floor<std::chrono::days>(local) };
        return static_cast<std::uint32_t>(static_cast<int>(date.year())) * 10'000 + static_cast<unsigned>(date.month()) * 100 + static_cast<unsigned>(date.day());
    }

    // How far past its wait a timer drawn at random fires, in nanoseconds: within the
    // seconds given, drawn from the time it was set, so the same time draws the same.
    static std::int64_t drawn(std::int64_t set, int within) {
        std::uint64_t mixed = static_cast<std::uint64_t>(set) + 0x9E3779B97F4A7C15ULL;
        mixed = (mixed ^ (mixed >> 30)) * 0xBF58476D1CE4E5B9ULL;
        mixed = (mixed ^ (mixed >> 27)) * 0x94D049BB133111EBULL;
        mixed ^= mixed >> 31;
        const std::uint64_t span = static_cast<std::uint64_t>(within) * std::uint64_t{ 1000000000 } + std::uint64_t{ 1 };
        return static_cast<std::int64_t>(mixed % span);
    }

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

    // With nothing crossed in the closing auction the reference stands; a venue that
    // closes on its last trade sets the reference to it first.
    std::int64_t closed(Indicative at) const { return at.qty > 0 ? at.price : reference_; }

    Engine&       engine_;
    OnRefused     on_refused_;
    OnAnnounced   on_announced_;
    OnCrossed     on_crossed_;
    OnIndicated   on_indicated_;
    Indicative    told_{};   // what the auction collecting was last said to cross at
    Phase         phase_ = Phase::PreTrading;
    std::uint64_t phases_ = 0;
    std::int64_t  reference_ = 0;
    std::int64_t  floor_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  ceiling_ = std::numeric_limits<std::int64_t>::max();
    std::int64_t  close_ = 0;
    std::int64_t  now_ = 0;   // the time the owner last handed, in nanoseconds
    std::int64_t  phase_end_ = 0;   // when the phase being announced will end, 0 while none is or none is told
    std::int64_t  due_marketorderextension_ = 0;   // when the MarketOrderExtension timer fires MarketOrderExtension, 0 while it is not set
    std::int64_t  due_extension_ = 0;   // when the Extension timer fires Extension, 0 while it is not set
    std::int64_t  due_aesp_ = 0;   // when the Aesp timer fires Aesp, 0 while it is not set
    std::int64_t  due_crossing_ = 0;   // when the Crossing timer fires Crossing, 0 while it is not set
    std::int64_t  wait_marketorderextension_ = 120000000000;   // how long the MarketOrderExtension timer waits, in nanoseconds
    int           within_marketorderextension_ = 30;   // and the seconds it may fire past that at random
    std::int64_t  wait_extension_ = 300000000000;   // how long the Extension timer waits, in nanoseconds
    int           within_extension_ = 30;   // and the seconds it may fire past that at random
    std::int64_t  wait_aesp_ = 300000000000;   // how long the Aesp timer waits, in nanoseconds
    int           within_aesp_ = 30;   // and the seconds it may fire past that at random
    std::int64_t  wait_crossing_ = 300000000000;   // how long the Crossing timer waits, in nanoseconds
    int           within_crossing_ = 0;   // and the seconds it may fire past that at random
};
}
