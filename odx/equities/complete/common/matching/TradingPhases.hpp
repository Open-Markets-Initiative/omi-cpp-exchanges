#pragma once

// Generated from the Odx Equities Complete engine chart.
// The phases of a trading day, and what an order arriving in each of them
// meets. The book itself is MatchingEngine.hpp.

#include <cstdint>

#include "MatchingEngine.hpp"

namespace matching {

// The phases the chart states. The day starts in the first of them.
enum class Phase : std::uint8_t { Closed, Started, PreOpen, Continuous, Suspended, PostClose };
// Why a phase refuses an order, where the chart says: each word its refusals give.
enum class Reason : std::uint8_t { Tick, Limit, Lot, PostOnly, Halt };

// What the venue announces as its phases change. The owner publishes each
// through every feed it serves, as that feed's own markings say it.
enum class Announcement : std::uint8_t { StartOfMessages, Trading, StartOfSystemHours, StartOfMarketHours, Suspended, EndOfMarketHours, EndOfSystemHours, EndOfMessages };

// The trading day. An order is given to the phase the venue is in, which
// crosses it, takes it out of the book, or refuses it, as the chart says.
template <typename Engine, typename OnRefused, typename OnAnnounced>
class TradingPhases {
public:
    TradingPhases(Engine& engine, OnRefused on_refused, OnAnnounced on_announced)
        : engine_(engine), on_refused_(on_refused), on_announced_(on_announced) {}

    Phase phase() const { return phase_; }

    // How many phase changes the day has been through: a venue that halted and
    // resumed is not one that never opened.
    std::uint64_t phases() const { return phases_; }

    void on_new_order(Order order) {
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::Started: on_refused_(order); return;
            case Phase::PreOpen: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (order.qty % 100 != 0) { on_refused_(order, Reason::Lot); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order); return; } if (engine_.marketable(order)) { on_refused_(order); return; } engine_.on_new_order(order); return;
            case Phase::Continuous: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (engine_.beyond(order)) { on_refused_(order, Reason::Limit); return; } if (order.qty % 100 != 0) { on_refused_(order, Reason::Lot); return; } if (order.post_only && engine_.marketable(order)) { on_refused_(order, Reason::PostOnly); return; } engine_.on_new_order(order); return;
            case Phase::Suspended: on_refused_(order, Reason::Halt); return;
            case Phase::PostClose: on_refused_(order); return;
        }
    }

    // A cancel, answering whether the order was in the book to take out. A phase
    // that refuses cancels holds nothing to take, so it answers no.
    bool on_cancel(std::uint64_t id) {
        switch (phase_) {
            case Phase::Closed: return engine_.on_cancel(id);
            case Phase::Started: return engine_.on_cancel(id);
            case Phase::PreOpen: return engine_.on_cancel(id);
            case Phase::Continuous: return engine_.on_cancel(id);
            case Phase::Suspended: return engine_.on_cancel(id);
            case Phase::PostClose: return engine_.on_cancel(id);
        }
        return false;
    }

    // A replace: the order as it now stands, under the id it already has. It is taken
    // out and given again as the phase it arrives in says, so it loses its place; one
    // that was not in the book to take out is refused.
    // A replace: the replacement as it is to stand, under its own id, and the order it replaces.
    // One that only lowers the quantity, at the price the order rests at, is lowered where it
    // stands and keeps its place and its id. Any other takes the order out and gives the
    // replacement as the phase it arrives in gives an order: what of it rests is the replace,
    // and one that rests nothing is the replace with nothing left. A refusal leaves the order
    // as it rests.
    void on_replace(Order order, [[maybe_unused]] std::uint64_t replaced) {
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::Started: on_refused_(order); return;
            case Phase::PreOpen: if (engine_.off_tick(order)) { engine_.on_cancel(replaced, matching::Elimination::Tick); return; } if (engine_.beyond(order)) { engine_.on_cancel(replaced, matching::Elimination::Limit); return; } if (order.qty % 100 != 0) { engine_.on_cancel(replaced, matching::Elimination::Lot); return; } if (order.lifetime == matching::Lifetime::Immediate) { on_refused_(order); return; } if (engine_.marketable(order)) { on_refused_(order); return; } if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } engine_.on_new_order(order); engine_.replaced(order); return;
            case Phase::Continuous: if (engine_.off_tick(order)) { engine_.on_cancel(replaced, matching::Elimination::Tick); return; } if (engine_.beyond(order)) { engine_.on_cancel(replaced, matching::Elimination::Limit); return; } if (order.qty % 100 != 0) { engine_.on_cancel(replaced, matching::Elimination::Lot); return; } if (order.post_only && engine_.marketable(order)) { engine_.on_cancel(replaced, matching::Elimination::PostOnly); return; } if (!engine_.take_replaced(replaced)) { on_refused_(order); return; } engine_.on_new_order(order); engine_.replaced(order); return;
            case Phase::Suspended: on_refused_(order); return;
            case Phase::PostClose: on_refused_(order); return;
        }
    }

    // Start: Closed to Started
    bool start() {
        if (moved(Phase::Closed, Phase::Started)) {
            on_announced_(Announcement::StartOfMessages);
            on_announced_(Announcement::Trading);
            return true;
        }
        return false;
    }

    // PreOpen: Started to PreOpen
    bool preopen() {
        if (moved(Phase::Started, Phase::PreOpen)) {
            on_announced_(Announcement::StartOfSystemHours);
            return true;
        }
        return false;
    }

    // Open: PreOpen to Continuous
    bool open() {
        if (moved(Phase::PreOpen, Phase::Continuous)) {
            on_announced_(Announcement::StartOfMarketHours);
            return true;
        }
        return false;
    }

    // Halt: Continuous to Suspended
    bool halt() {
        if (moved(Phase::Continuous, Phase::Suspended)) {
            on_announced_(Announcement::Suspended);
            return true;
        }
        return false;
    }

    // Close: Continuous to PostClose, Suspended to PostClose
    bool close() {
        if (moved(Phase::Continuous, Phase::PostClose)) {
            on_announced_(Announcement::EndOfMarketHours);
            return true;
        }
        if (moved(Phase::Suspended, Phase::PostClose)) {
            on_announced_(Announcement::EndOfMarketHours);
            return true;
        }
        return false;
    }

    // Resume: Suspended to Continuous
    bool resume() {
        if (moved(Phase::Suspended, Phase::Continuous)) {
            on_announced_(Announcement::Trading);
            return true;
        }
        return false;
    }

    // End: PostClose to Closed
    bool end() {
        if (moved(Phase::PostClose, Phase::Closed)) {
            on_announced_(Announcement::EndOfSystemHours);
            on_announced_(Announcement::EndOfMessages);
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

    Engine&       engine_;
    OnRefused     on_refused_;
    OnAnnounced   on_announced_;
    Phase         phase_ = Phase::Closed;
    std::uint64_t phases_ = 0;
};
}
