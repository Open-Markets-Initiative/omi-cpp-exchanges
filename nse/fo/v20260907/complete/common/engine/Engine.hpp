#pragma once

#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"
#include "protocols/ipc/IpcBus.hpp"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>

namespace sim::components {

// The matching engine as a component: framed Ipc orders in from one link, framed Ipc events out
// through `emit`, and a book of its own that nothing else touches.
template <typename Emit>
class Engine {
    // The book's callbacks, as named types rather than lambdas.
    //
    // MatchingEngine takes its callbacks as template arguments so that a match calls through
    // nothing, and the venue deduces them from the lambdas it passes. A component cannot: a
    // lambda capturing `this` has no name to declare a member with. So each callback is a struct
    // holding the component it belongs to, which deduces the same way and costs the same
    // nothing - a std::function here would put an indirect call on every trade.
    struct OnTrade {
        Engine* self;
        void operator()(const matching::Trade& trade) const { self->matched(trade); }
    };

    struct OnRested {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_rested(self->emit_, order); }
    };

    struct OnCanceled {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_canceled(self->emit_, order); }
    };

    struct OnEliminated {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_eliminated(self->emit_, order); }
    };

    struct OnAccepted {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_accepted(self->emit_, order); }
    };

    struct OnReplaced {
        Engine* self;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { sim::emit_replaced(self->emit_, replaced, order); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced>;

    // The day's callbacks: an order a phase does not accept, what the venue announces as its
    // phases change, each auction it uncrosses, and what the auction it collects for would cross
    // at when asked, all framed onto the Ipc for the gateway and the feeds.
    struct OnRefused {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_refused(self->emit_, order, sim::Refusal::Phase); }
        void operator()(const matching::Order& order, sim::Refusal reason) const { sim::emit_refused(self->emit_, order, reason); }
                  void cancel(std::uint64_t id) const { sim::emit_cancel_refused(self->emit_, id); }
        // why the phase refused it, as its chart says
        void operator()(const matching::Order& order, matching::Reason reason) const {
            switch (reason) {
                case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime); return;
                case matching::Reason::Disclosing: sim::emit_refused(self->emit_, order, sim::Refusal::Disclosing); return;
                case matching::Reason::Stop: sim::emit_refused(self->emit_, order, sim::Refusal::Stop); return;
                case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick); return;
                case matching::Reason::Limit: sim::emit_refused(self->emit_, order, sim::Refusal::Limit); return;
                case matching::Reason::UnderLot: sim::emit_refused(self->emit_, order, sim::Refusal::UnderLot); return;
                case matching::Reason::Lot: sim::emit_refused(self->emit_, order, sim::Refusal::Lot); return;
                case matching::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type); return;
                case matching::Reason::Disclosure: sim::emit_refused(self->emit_, order, sim::Refusal::Disclosure); return;
                case matching::Reason::DisclosedUnderLot: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedUnderLot); return;
                case matching::Reason::DisclosedLot: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedLot); return;
                case matching::Reason::DisclosedImmediate: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedImmediate); return;
                case matching::Reason::TriggerTick: sim::emit_refused(self->emit_, order, sim::Refusal::TriggerTick); return;
                case matching::Reason::Trigger: sim::emit_refused(self->emit_, order, sim::Refusal::Trigger); return;
                case matching::Reason::Reached: sim::emit_refused(self->emit_, order, sim::Refusal::Reached); return;
                case matching::Reason::Untraded: sim::emit_refused(self->emit_, order, sim::Refusal::Untraded); return;
            }
        }
    };

    struct OnAnnounced {
        Engine* self;
        void operator()(matching::Announcement announcement) const { sim::emit_announced(self->emit_, announcement); }
    };

    struct OnCrossed {
        Engine* self;
        void operator()(matching::Cross cross, const matching::Indicative& at, std::uint64_t match) const { sim::emit_crossed(self->emit_, cross, at, match); }
    };
    struct OnIndicated {
        Engine* self;
        void operator()(matching::Cross cross, const matching::Indicative& at) const { sim::emit_indicated(self->emit_, cross, at); }
    };
    using Day = matching::TradingPhases<Book, OnRefused, OnAnnounced, OnCrossed, OnIndicated>;

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          book_(OnTrade{this}, OnRested{this}, OnCanceled{this}, OnEliminated{this}, OnAccepted{this}, OnReplaced{this}),
          day_(book_, OnRefused{this}, OnAnnounced{this}, OnCrossed{this}, OnIndicated{this}),
          server_(day_, OnRefused{ this }) { day_.reference(sim::instrument_reference);  book_.ticked(matching::Ticks{ { { 0, 5 } } });  book_.daily(10);  book_.triggered([this](const matching::Order& order) { sim::emit_triggered(emit_, order); }); }

    // The callbacks hold the component itself, so it stays where it was built.
    Engine(const Engine&)            = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&)                 = delete;
    Engine& operator=(Engine&&)      = delete;

    // One pass: at most one message off the link - an order matched, or a change of phase made -
    // and its events emitted. False when there was nothing there, which is what tells a component
    // thread to back off.
    template <typename Inbound>
    bool step(Inbound& inbound) {
        return inbound.read([this](std::string_view message) { emit_.time = sim::time_of(message); server_.on_message(message); });
    }

    // The book itself, for a test that puts an order in without going through a link.
    Book& book() { return book_; }

    // The trading day, for a test that walks it by hand.
    Day& day() { return day_; }

private:
    void matched(const matching::Trade& trade) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        sim::emit_trade(emit_, trade);
    }

    // What the engine says, stamped with the time its sequencer put the message it answers in
    // order rather than the time it says it, and handed on to where `emit` writes: the day its
    // sequencer's journal holds is then said the same each time it is read again. A message no
    // sequencer numbered - a test's - is answered as it is said.
    struct Stamping {
        explicit Stamping(Emit to) : emit(std::move(to)) {}

        void operator()(const char* bytes, std::size_t length) {
            if (time == 0) {
                emit(bytes, length);
                return;
            }
            frame.assign(bytes, length);
            sim::stamp_time(frame.data(), frame.size(), time);
            emit(frame.data(), frame.size());
        }

        Emit         emit;
        std::int64_t time = 0;   // when the message being answered was put in order; 0 for none
        std::string  frame;      // the event being stamped, kept so it costs no allocation once grown
    };

    Stamping                    emit_;
    std::atomic<std::uint64_t>& trades_;
    Book                        book_;
    Day                         day_;
    sim::IpcEngineServer<Day, OnRefused>  server_;
};

}