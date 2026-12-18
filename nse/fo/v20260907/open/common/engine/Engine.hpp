#pragma once

#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"
#include "protocols/ipc/IpcBus.hpp"

#include <atomic>
#include <cstdint>
#include <cstdio>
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

    // The day's callback: an order the phase it arrived in does not accept, framed onto the Ipc
    // for the gateway.
    struct OnRefused {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_refused(self->emit_, order, sim::Refusal::Phase); }
        void operator()(const matching::Order& order, sim::Refusal reason) const { sim::emit_refused(self->emit_, order, reason); }
                  void cancel(std::uint64_t id) const { sim::emit_cancel_refused(self->emit_, id); }
        // why the phase refused it, as its chart says
        void operator()(const matching::Order& order, matching::Reason reason) const {
            switch (reason) {
                case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick); return;
                case matching::Reason::Limit: sim::emit_refused(self->emit_, order, sim::Refusal::Limit); return;
                case matching::Reason::UnderLot: sim::emit_refused(self->emit_, order, sim::Refusal::UnderLot); return;
                case matching::Reason::Lot: sim::emit_refused(self->emit_, order, sim::Refusal::Lot); return;
                case matching::Reason::Disclosure: sim::emit_refused(self->emit_, order, sim::Refusal::Disclosure); return;
                case matching::Reason::DisclosedUnderLot: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedUnderLot); return;
                case matching::Reason::DisclosedLot: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedLot); return;
                case matching::Reason::DisclosedImmediate: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedImmediate); return;
                case matching::Reason::TriggerTick: sim::emit_refused(self->emit_, order, sim::Refusal::TriggerTick); return;
                case matching::Reason::Trigger: sim::emit_refused(self->emit_, order, sim::Refusal::Trigger); return;
                case matching::Reason::Distance: sim::emit_refused(self->emit_, order, sim::Refusal::Distance); return;
                case matching::Reason::Reached: sim::emit_refused(self->emit_, order, sim::Refusal::Reached); return;
                case matching::Reason::Untraded: sim::emit_refused(self->emit_, order, sim::Refusal::Untraded); return;
            }
        }
    };

    using Day = matching::TradingPhases<Book, OnRefused>;

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          book_(OnTrade{this}, OnRested{this}, OnCanceled{this}, OnEliminated{this}, OnAccepted{this}, OnReplaced{this}),
          day_(book_, OnRefused{this}),
          server_(day_, OnRefused{ this }) { book_.ticked(matching::Ticks{ { { -4611686018427387900, 20 } } });  book_.referenced(sim::instrument_reference);  book_.daily(10);  book_.market_range(matching::PriceRange{ { { 0LL, 0LL, 10000LL }, { 1000000LL, 100LL, 0LL } } });  book_.stop_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });  book_.triggered([this](const matching::Order& order) { sim::emit_triggered(emit_, order); });  book_.published([this](const matching::Order& order) { sim::emit_published(emit_, order); }); }

    // The callbacks hold the component itself, so it stays where it was built.
    Engine(const Engine&)            = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&)                 = delete;
    Engine& operator=(Engine&&)      = delete;

    // One pass: at most one order off the link, matched and its events emitted. False when there
    // was nothing there, which is what tells a component thread to back off.
    template <typename Inbound>
    bool step(Inbound& inbound) {
        return inbound.read([this](std::string_view message) { server_.on_message(message); });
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

    Emit                        emit_;
    std::atomic<std::uint64_t>& trades_;
    Book                        book_;
    Day                         day_;
    sim::IpcEngineServer<Day, OnRefused>  server_;
};

}