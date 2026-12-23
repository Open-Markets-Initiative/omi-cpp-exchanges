#pragma once

// Generated from the Iex Equities Session, Non-IEX-Listed engine chart.
// The phases of a trading day, and what an order arriving in each of them
// meets. The book itself is MatchingEngine.hpp.

#include <cstdint>
#include <limits>
#include <chrono>

#include "../MatchingEngine.hpp"
#include "run/Clock.hpp"

namespace matching::noniexlisted {

// The phases the chart states. The day starts in the first of them.
enum class Phase : std::uint8_t { Closed, PreMarket, Continuous, OperationallyHalted, Halted, PreOpenHalted, OpeningDeferred, PostMarketHalted, PostMarket };
// Why a phase refuses an order, where the chart says: each word its refusals give.
enum class Reason : std::uint8_t { Tick, Lifetime, Cross, Type, Halt };

// What the venue announces as its phases change. The owner publishes each
// through every feed it serves, as that feed's own markings say it.
enum class Announcement : std::uint8_t { StartOfMessages, StartOfSystemHours, StartOfMarketHours, Halted, OperationallyHalted, EndOfMarketHours, OperationallyResumed, Resumed, EndOfSystemHours, EndOfMessages };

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

    // The time, in nanoseconds, as the owner hands it with each message it gives the
    // day: what a timer set now is due from. The day keeps no clock of its own.
    void at(std::int64_t now) { now_ = now; engine_.band_at(now); }   // and the book its price bands' time

    // The time come, as the owner's clock hands it: each timer due by then fires, in
    // the order the chart sets them, and is not set again until the chart sets it.
    void clock(std::int64_t now) {
        now_ = now;
        engine_.lapse(now);   // what expires by a time of its own, its time come
        engine_.band_clock(now);   // and the book's price bands' reference, worked out as things stand now
    }

    // The price an uncross is drawn towards when two prices would cross as much: the
    // orderbook's reference, which the owner sets from what the venue publishes.
    void reference(std::int64_t price) { reference_ = price; engine_.referenced(price); }

    // The prices an uncross may cross at, the owner's to set: the venue's own limits
    // where it states them, else what its rules put around the reference.
    void band(std::int64_t floor, std::int64_t ceiling) { floor_ = floor; ceiling_ = ceiling; }

    // Is an auction collecting? An owner publishes the indicative price while one is.
    bool collecting() const { return phase_ == Phase::PreMarket || phase_ == Phase::OpeningDeferred; }

    // What the auction being collected for would cross at now, told to the owner with which
    // auction it is; nothing while none is collecting.
    void indicate() {
        switch (phase_) {
            case Phase::PreMarket: on_indicated_(Cross::Opening, engine_.indicative(Cross::Opening, reference_, floor_, ceiling_)); return;
            case Phase::OpeningDeferred: on_indicated_(Cross::Opening, engine_.indicative(Cross::Opening, reference_, floor_, ceiling_)); return;
            default: return;
        }
    }

    void on_new_order(Order order) {
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::PreMarket: if (order.only != Cross::None) { on_refused_(order, Reason::Cross); return; } if (order.only != Cross::None && order.instruction != matching::Instruction::Unrouted) { on_refused_(order, Reason::Lifetime); return; } if (order.only != Cross::None) { alone(order); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if ((order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Lifetime); return; } if ((order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.peg == matching::Peg::Near && order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.peg == matching::Peg::Near && order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction != matching::Instruction::Unrouted && order.instruction != matching::Instruction::Routed && !(order.price != market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if (order.instruction != matching::Instruction::Unrouted && order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Sweep && order.lifetime != matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::TradeAt && order.lifetime != matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Discretionary && order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Routed && (order.price == market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if (order.instruction == matching::Instruction::Discretionary && order.lifetime != matching::Lifetime::Session) { on_refused_(order, Reason::Lifetime); return; } if ((order.peg != matching::Peg::None) && order.lifetime == matching::Lifetime::Session) { engine_.hold(order); return; } if ((order.peg != matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if ((order.price == market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if (order.lifetime == matching::Lifetime::Session) { engine_.hold(order); return; } if ((order.price == market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Immediate) { engine_.on_new_order(order); return; } if (order.lifetime == matching::Lifetime::Whole) { engine_.on_new_order(order); return; } if (order.lifetime == matching::Lifetime::Hours) { engine_.on_new_order(order); return; } if (order.lifetime == matching::Lifetime::Timed) { engine_.on_new_order(order); return; } engine_.hold(order); return;
            case Phase::Continuous: if (order.only != Cross::None) { on_refused_(order, Reason::Cross); return; } if (order.only != Cross::None && order.instruction != matching::Instruction::Unrouted) { on_refused_(order, Reason::Lifetime); return; } if (order.only != Cross::None) { alone(order); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if ((order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Lifetime); return; } if ((order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.peg == matching::Peg::Near && order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.peg == matching::Peg::Near && order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction != matching::Instruction::Unrouted && order.instruction != matching::Instruction::Routed && !(order.price != market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if (order.instruction != matching::Instruction::Unrouted && order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Sweep && order.lifetime != matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::TradeAt && order.lifetime != matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Discretionary && order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if ((order.peg != matching::Peg::None)) { engine_.on_new_order(order); return; } if ((order.price != market(order.side) && order.peg == matching::Peg::None)) { engine_.on_new_order(order); return; } if (order.lifetime == matching::Lifetime::Extended) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Hours) { on_refused_(order, Reason::Lifetime); return; } if (order.lifetime == matching::Lifetime::Timed) { on_refused_(order, Reason::Lifetime); return; } engine_.on_new_order(order); return;
            case Phase::OperationallyHalted: on_refused_(order, Reason::Halt); return;
            case Phase::Halted: on_refused_(order, Reason::Halt); return;
            case Phase::PreOpenHalted: on_refused_(order, Reason::Halt); return;
            case Phase::OpeningDeferred: on_refused_(order, Reason::Halt); return;
            case Phase::PostMarketHalted: on_refused_(order, Reason::Halt); return;
            case Phase::PostMarket: if (order.only != Cross::None) { on_refused_(order, Reason::Cross); return; } if (order.only != Cross::None && order.instruction != matching::Instruction::Unrouted) { on_refused_(order, Reason::Lifetime); return; } if (order.only != Cross::None) { alone(order); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if ((order.lifetime == matching::Lifetime::Timed ? order.expires : std::numeric_limits<std::int64_t>::max()) <= now_) { on_refused_(order, Reason::Lifetime); return; } if ((order.lifetime == matching::Lifetime::Timed && date_of(order.expires) != date_of(now_))) { on_refused_(order, Reason::Lifetime); return; } if (order.peg == matching::Peg::Near && order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.peg == matching::Peg::Near && order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction != matching::Instruction::Unrouted && order.instruction != matching::Instruction::Routed && !(order.price != market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if (order.instruction != matching::Instruction::Unrouted && order.lifetime == matching::Lifetime::Whole) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Sweep && order.lifetime != matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::TradeAt && order.lifetime != matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Discretionary && order.lifetime == matching::Lifetime::Immediate) { on_refused_(order, Reason::Lifetime); return; } if (order.instruction == matching::Instruction::Discretionary) { on_refused_(order, Reason::Type); return; } if ((order.peg != matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if ((order.price == market(order.side) && order.peg == matching::Peg::None)) { on_refused_(order, Reason::Type); return; } if (order.lifetime == matching::Lifetime::Session) { on_refused_(order, Reason::Lifetime); return; } engine_.on_new_order(order); return;
        }
    }

    // A cancel, answering whether the order was in the book to take out. A phase
    // that refuses cancels holds nothing to take, so it answers no.
    bool on_cancel(std::uint64_t id) {
        switch (phase_) {
            case Phase::Closed: return false;
            case Phase::PreMarket: return engine_.on_cancel(id);
            case Phase::Continuous: return engine_.on_cancel(id);
            case Phase::OperationallyHalted: return engine_.on_cancel(id);
            case Phase::Halted: return engine_.on_cancel(id);
            case Phase::PreOpenHalted: return engine_.on_cancel(id);
            case Phase::OpeningDeferred: return engine_.on_cancel(id);
            case Phase::PostMarketHalted: return engine_.on_cancel(id);
            case Phase::PostMarket: return engine_.on_cancel(id);
        }
        return false;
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
    void on_replace(Order order, [[maybe_unused]] std::uint64_t replaced) {
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::PreMarket: if (engine_.lower(replaced, replaced, order.price, order.qty, order)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } order.expires = engine_.expires_replaced(); order.min_method = engine_.min_method_replaced(); if (engine_.replaced_waiting() && order.only != Cross::None) { order.shown = false; engine_.rewait(order); return; } engine_.hold(order); engine_.replaced(order); return;
            case Phase::Continuous: if (engine_.lower(replaced, replaced, order.price, order.qty, order)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } order.expires = engine_.expires_replaced(); order.min_method = engine_.min_method_replaced(); if (engine_.replaced_waiting() && order.only != Cross::None) { order.shown = false; engine_.rewait(order); return; } engine_.on_new_order(order); engine_.replaced(order); return;
            case Phase::OperationallyHalted: on_refused_(order, Reason::Halt); return;
            case Phase::Halted: on_refused_(order, Reason::Halt); return;
            case Phase::PreOpenHalted: on_refused_(order, Reason::Halt); return;
            case Phase::OpeningDeferred: on_refused_(order, Reason::Halt); return;
            case Phase::PostMarketHalted: on_refused_(order, Reason::Halt); return;
            case Phase::PostMarket: if (order.lifetime == matching::Lifetime::Session) { on_refused_(order, Reason::Lifetime); return; } if (engine_.lower(replaced, replaced, order.price, order.qty, order)) return; if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } order.expires = engine_.expires_replaced(); order.min_method = engine_.min_method_replaced(); if (engine_.replaced_waiting() && order.only != Cross::None) { order.shown = false; engine_.rewait(order); return; } engine_.on_new_order(order); engine_.replaced(order); return;
        }
    }

    // PreOpen: Closed to PreMarket
    bool preopen() {
        if (moved(Phase::Closed, Phase::PreMarket)) {
            on_announced_(Announcement::StartOfMessages);
            on_announced_(Announcement::StartOfSystemHours);
            engine_.join(Cross::Opening);   // what waits for its cross joins it as it collects
            return true;
        }
        return false;
    }

    // Open: PreMarket to Continuous, PreOpenHalted to OpeningDeferred
    bool open() {
        if (moved(Phase::PreMarket, Phase::Continuous)) {
            engine_.band_start(now_);   // the price bands from now, the next trade the first reference
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.ended(Cross::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        if (moved(Phase::PreOpenHalted, Phase::OpeningDeferred)) {
            on_announced_(Announcement::StartOfMarketHours);
            engine_.join(Cross::Opening);   // what waits for its cross joins it as it collects
            return true;
        }
        return false;
    }

    // Halt: PreMarket to PreOpenHalted, Continuous to Halted, PostMarket to PostMarketHalted
    bool halt() {
        if (moved(Phase::PreMarket, Phase::PreOpenHalted)) {
            on_announced_(Announcement::Halted);
            return true;
        }
        if (moved(Phase::Continuous, Phase::Halted)) {
            engine_.band_stop();   // and none from now
            on_announced_(Announcement::Halted);
            return true;
        }
        if (moved(Phase::PostMarket, Phase::PostMarketHalted)) {
            on_announced_(Announcement::Halted);
            return true;
        }
        return false;
    }

    // OperationalHalt: Continuous to OperationallyHalted
    bool operationalhalt() {
        if (moved(Phase::Continuous, Phase::OperationallyHalted)) {
            on_announced_(Announcement::OperationallyHalted);
            return true;
        }
        return false;
    }

    // Close: Continuous to PostMarket, Halted to PostMarket, OpeningDeferred to PostMarket
    bool close() {
        if (moved(Phase::Continuous, Phase::PostMarket)) {
            engine_.band_stop();   // and none from now
            engine_.expire(matching::Lifetime::Session);
            engine_.expire_pegged();
            engine_.expire_instructed(matching::Instruction::Discretionary);
            on_announced_(Announcement::EndOfMarketHours);
            return true;
        }
        if (moved(Phase::Halted, Phase::PostMarket)) {
            engine_.band_stop();   // and none from now
            engine_.expire(matching::Lifetime::Session);
            engine_.expire_pegged();
            engine_.expire_instructed(matching::Instruction::Discretionary);
            on_announced_(Announcement::EndOfMarketHours);
            return true;
        }
        if (moved(Phase::OpeningDeferred, Phase::PostMarket)) {
            engine_.expire(matching::Lifetime::Session);
            engine_.expire_pegged();
            engine_.expire_instructed(matching::Instruction::Discretionary);
            on_announced_(Announcement::EndOfMarketHours);
            return true;
        }
        return false;
    }

    // OperationalResume: OperationallyHalted to Continuous
    bool operationalresume() {
        if (moved(Phase::OperationallyHalted, Phase::Continuous)) {
            on_announced_(Announcement::OperationallyResumed);
            return true;
        }
        return false;
    }

    // Resume: Halted to Continuous, PreOpenHalted to PreMarket, OpeningDeferred to Continuous, PostMarketHalted to PostMarket
    bool resume() {
        if (moved(Phase::Halted, Phase::Continuous)) {
            engine_.band_start(now_);   // the price bands from now, the next trade the first reference
            on_announced_(Announcement::Resumed);
            return true;
        }
        if (moved(Phase::PreOpenHalted, Phase::PreMarket)) {
            on_announced_(Announcement::Resumed);
            engine_.join(Cross::Opening);   // what waits for its cross joins it as it collects
            return true;
        }
        if (moved(Phase::OpeningDeferred, Phase::Continuous)) {
            engine_.band_start(now_);   // the price bands from now, the next trade the first reference
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            engine_.ended(Cross::Opening);
            engine_.eliminate_market();
            on_announced_(Announcement::Resumed);
            return true;
        }
        if (moved(Phase::PostMarketHalted, Phase::PostMarket)) {
            on_announced_(Announcement::Resumed);
            return true;
        }
        return false;
    }

    // End: PostMarketHalted to Closed, PostMarket to Closed
    bool end() {
        if (moved(Phase::PostMarketHalted, Phase::Closed)) {
            engine_.expire(matching::Lifetime::Extended);
            engine_.expire(matching::Lifetime::Hours);
            engine_.expire(matching::Lifetime::Timed);
            on_announced_(Announcement::EndOfSystemHours);
            on_announced_(Announcement::EndOfMessages);
            return true;
        }
        if (moved(Phase::PostMarket, Phase::Closed)) {
            engine_.expire(matching::Lifetime::Extended);
            engine_.expire(matching::Lifetime::Hours);
            engine_.expire(matching::Lifetime::Timed);
            on_announced_(Announcement::EndOfSystemHours);
            on_announced_(Announcement::EndOfMessages);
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

    bool moved(Phase from, Phase to) {
        if (phase_ != from) return false;
        phase_ = to;
        ++phases_;
        return true;
    }

    // An order for one cross alone, which the book never shows: given to its cross while that
    // collects, held aside until it does, and refused once it is done for the day.
    void alone(Order order) {
        order.shown = false;
        if (engine_.done(order.only)) { on_refused_(order); return; }
        if (collects(order.only)) { engine_.hold(order); return; }
        engine_.wait(order);
    }

    // Does the phase the day is in collect for this cross?
    bool collects(Cross cross) const {
        switch (phase_) {
            case Phase::PreMarket: return cross == Cross::Opening;
            case Phase::OpeningDeferred: return cross == Cross::Opening;
            default: return false;
        }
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
    std::uint64_t phases_ = 0;
    std::int64_t  reference_ = 0;
    std::int64_t  floor_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  ceiling_ = std::numeric_limits<std::int64_t>::max();
    std::int64_t  now_ = 0;   // the time the owner last handed, in nanoseconds
};
}
