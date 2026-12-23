#pragma once

// Generated from the Cme Globex Futures and Options Complete engine chart.
// The phases of a trading day, and what an order arriving in each of them
// meets. The book itself is MatchingEngine.hpp.

#include <cstdint>
#include <limits>

#include "MatchingEngine.hpp"

namespace matching {

// The phases the chart states. The day starts in the first of them.
enum class Phase : std::uint8_t { Closed, PreOpen, NoCancel, Open, Pause, CloseNotFinal };
// Why a phase refuses an order, where the chart says: each word its refusals give.
enum class Reason : std::uint8_t { Tick };

// What the venue announces as its phases change. The owner publishes each
// through every feed it serves, as that feed's own markings say it.
enum class Announcement : std::uint8_t { PreOpen, Pause, NoCancel, Opening, Open, CloseNotFinal, Close };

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

    // The price an uncross is drawn towards when two prices would cross as much: the
    // orderbook's reference, which the owner sets from what the venue publishes.
    void reference(std::int64_t price) { reference_ = price; engine_.referenced(price); }

    // The prices an uncross may cross at, the owner's to set: the venue's own limits
    // where it states them, else what its rules put around the reference.
    void band(std::int64_t floor, std::int64_t ceiling) { floor_ = floor; ceiling_ = ceiling; }

    // Is an auction collecting? An owner publishes the indicative price while one is.
    bool collecting() const { return phase_ == Phase::PreOpen || phase_ == Phase::NoCancel; }

    // What the auction being collected for would cross at now, told to the owner with which
    // auction it is; nothing while none is collecting.
    void indicate() {
        switch (phase_) {
            case Phase::PreOpen: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            case Phase::NoCancel: on_indicated_(Cross::Opening, engine_.indicative(reference_, floor_, ceiling_)); return;
            default: return;
        }
    }

    void on_new_order(Order order) {
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::PreOpen: if (order.price == market(order.side)) { on_refused_(order); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } engine_.hold(order); return;
            case Phase::NoCancel: if (order.price == market(order.side)) { on_refused_(order); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } engine_.hold(order); return;
            case Phase::Open: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } engine_.on_new_order(order); return;
            case Phase::Pause: on_refused_(order); return;
            case Phase::CloseNotFinal: on_refused_(order); return;
        }
    }

    // A cancel, answering whether the order was in the book to take out. A phase
    // that refuses cancels holds nothing to take, so it answers no.
    bool on_cancel(std::uint64_t id) {
        switch (phase_) {
            case Phase::Closed: return false;
            case Phase::PreOpen: return engine_.on_cancel(id);
            case Phase::NoCancel: return false;
            case Phase::Open: return engine_.on_cancel(id);
            case Phase::Pause: return engine_.on_cancel(id);
            case Phase::CloseNotFinal: return false;
        }
        return false;
    }

    // A replace: the order as it now stands, under the id it already has. It is taken
    // out and given again as the phase it arrives in says, so it loses its place; one
    // that was not in the book to take out is refused.
    void on_replace(Order order) {
        switch (phase_) {
            case Phase::Closed: on_refused_(order); return;
            case Phase::PreOpen: if (order.price == market(order.side)) { on_refused_(order); return; } if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (!engine_.on_cancel(order.id)) { on_refused_(order); return; } engine_.hold(order); return;
            case Phase::NoCancel: on_refused_(order); return;
            case Phase::Open: if (engine_.off_tick(order)) { on_refused_(order, Reason::Tick); return; } if (!engine_.on_cancel(order.id)) { on_refused_(order); return; } engine_.on_new_order(order); return;
            case Phase::Pause: on_refused_(order); return;
            case Phase::CloseNotFinal: on_refused_(order); return;
        }
    }

    // PreOpen: Closed to PreOpen, Pause to PreOpen, CloseNotFinal to PreOpen
    bool preopen() {
        if (moved(Phase::Closed, Phase::PreOpen)) {
            on_announced_(Announcement::PreOpen);
            return true;
        }
        if (moved(Phase::Pause, Phase::PreOpen)) {
            on_announced_(Announcement::PreOpen);
            return true;
        }
        if (moved(Phase::CloseNotFinal, Phase::PreOpen)) {
            on_announced_(Announcement::PreOpen);
            return true;
        }
        return false;
    }

    // Pause: Closed to Pause, Open to Pause
    bool pause() {
        if (moved(Phase::Closed, Phase::Pause)) {
            on_announced_(Announcement::Pause);
            return true;
        }
        if (moved(Phase::Open, Phase::Pause)) {
            on_announced_(Announcement::Pause);
            return true;
        }
        return false;
    }

    // NoCancel: PreOpen to NoCancel
    bool nocancel() {
        if (moved(Phase::PreOpen, Phase::NoCancel)) {
            on_announced_(Announcement::NoCancel);
            return true;
        }
        return false;
    }

    // Open: PreOpen to Open, NoCancel to Open, Pause to Open
    bool open() {
        if (moved(Phase::PreOpen, Phase::Open)) {
            on_announced_(Announcement::Opening);
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            on_announced_(Announcement::Open);
            return true;
        }
        if (moved(Phase::NoCancel, Phase::Open)) {
            on_announced_(Announcement::Opening);
            crossed(Cross::Opening, engine_.uncross(Cross::Opening, reference_, floor_, ceiling_));
            on_announced_(Announcement::Open);
            return true;
        }
        if (moved(Phase::Pause, Phase::Open)) {
            on_announced_(Announcement::Open);
            return true;
        }
        return false;
    }

    // CloseNotFinal: Open to CloseNotFinal
    bool closenotfinal() {
        if (moved(Phase::Open, Phase::CloseNotFinal)) {
            on_announced_(Announcement::CloseNotFinal);
            return true;
        }
        return false;
    }

    // Close: Open to Closed, Pause to Closed, CloseNotFinal to Closed
    bool close() {
        if (moved(Phase::Open, Phase::Closed)) {
            on_announced_(Announcement::Close);
            return true;
        }
        if (moved(Phase::Pause, Phase::Closed)) {
            on_announced_(Announcement::Close);
            return true;
        }
        if (moved(Phase::CloseNotFinal, Phase::Closed)) {
            on_announced_(Announcement::Close);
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
    std::uint64_t phases_ = 0;
    std::int64_t  reference_ = 0;
    std::int64_t  floor_ = std::numeric_limits<std::int64_t>::min();
    std::int64_t  ceiling_ = std::numeric_limits<std::int64_t>::max();
};
}
