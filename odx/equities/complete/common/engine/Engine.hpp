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
#include <vector>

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
        void operator()(const matching::Order& order) const { self->gone(order); sim::emit_canceled(self->emit_, order); }
    };

    struct OnEliminated {
        Engine* self;
        void operator()(const matching::Order& order) const { self->gone(order); sim::emit_eliminated(self->emit_, order); }
    };

    struct OnAccepted {
        Engine* self;
        void operator()(const matching::Order& order) const { self->acknowledge(order, 0, 0); }
    };

    struct OnReplaced {
        Engine* self;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { self->acknowledge(order, replaced, 0); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced>;

    // The day's callbacks: an order a phase does not accept, what the venue announces as its
    // phases change, each auction it uncrosses, and what the auction it collects for would cross
    // at when asked, all framed onto the Ipc for the gateway and the feeds.
    struct OnRefused {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_refused(self->emit_, order, sim::Refusal::Phase); }
        void operator()(const matching::Order& order, sim::Refusal reason) const { sim::emit_refused(self->emit_, order, reason); }
        // why the phase refused it, as its chart says
        void operator()(const matching::Order& order, matching::Reason reason) const {
            switch (reason) {
                case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick); return;
                case matching::Reason::Limit: sim::emit_refused(self->emit_, order, sim::Refusal::Limit); return;
                case matching::Reason::Lot: sim::emit_refused(self->emit_, order, sim::Refusal::Lot); return;
                case matching::Reason::PostOnly: sim::emit_refused(self->emit_, order, sim::Refusal::PostOnly); return;
                case matching::Reason::Halt: sim::emit_refused(self->emit_, order, sim::Refusal::Halt); return;
            }
        }
    };

    struct OnAnnounced {
        Engine* self;
        void operator()(matching::Announcement announcement) const { sim::emit_announced(self->emit_, announcement); }
    };

    using Day = matching::TradingPhases<Book, OnRefused, OnAnnounced>;

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          book_(OnTrade{this}, OnRested{this}, OnCanceled{this}, OnEliminated{this}, OnAccepted{this}, OnReplaced{this}),
          day_(book_, OnRefused{this}, OnAnnounced{this}),
          server_(day_, OnRefused{ this }) { book_.ticked(matching::Ticks{ { { 0, 1 }, { 30000, 5 }, { 50000, 10 }, { 100000, 10 }, { 300000, 50 }, { 500000, 100 }, { 1000000, 100 }, { 3000000, 500 }, { 5000000, 1000 }, { 10000000, 1000 } } });  book_.referenced(sim::instrument_reference);  book_.daily(30); }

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
        return inbound.read([this](std::string_view message) { arriving(); server_.on_message(message); arrived(); });
    }

    // The book itself, for a test that puts an order in without going through a link.
    Book& book() { return book_; }

    // The trading day, for a test that walks it by hand.
    Day& day() { return day_; }

private:
    void matched(const matching::Trade& trade) {
        trades_.fetch_add(1, std::memory_order_relaxed);
                  noted(trade);   // what it takes of an order not yet acknowledged
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        sim::emit_trade(emit_, trade);
    }

    // What the engine says, held from an order's acknowledgement until the order's arrival is done,
    // each event as it was framed, and handed on then in the order it was said.
    template <typename To>
    struct Holding {
        explicit Holding(Emit emit) : to(std::move(emit)) {}

        void operator()(const char* bytes, std::size_t length) {
            if (!holding) {
                to(bytes, length);
                return;
            }
            held.append(bytes, length);
            ends.push_back(held.size());
        }

        // What was held, handed on an event at a time; kept so it costs no allocation once grown.
        void release() {
            holding = false;
            std::size_t from = 0;
            for (const std::size_t end : ends) {
                to(held.data() + from, end - from);
                from = end;
            }
            held.clear();
            ends.clear();
        }

        To                       to;
        bool                     holding = false;
        std::string              held;   // the events said since the acknowledgement, one after another
        std::vector<std::size_t> ends;   // where each ends
    };

    // An order acknowledged - accepted, or a replace of one, its old id beside it - held while the engine
    // goes on with it: OUCH 5.0's Order State says whether it is still live then.
    void acknowledge(const matching::Order& order, std::uint64_t replaced, std::size_t book) {
        acknowledged();   // one held before it is said first
        acknowledged_ = order;
        acknowledged_replaced_ = replaced;
        acknowledged_book_ = book;
        acknowledged_taken_ = 0;
        acknowledged_gone_ = order.qty == 0;   // a replacement with nothing left of it
        for (const Unacknowledged& raised : unacknowledged_) {   // what its arrival raised of it before: a replace is raised once its replacement is done
            if (raised.id != order.id) continue;
            acknowledged_taken_ += raised.taken;
            acknowledged_gone_ = acknowledged_gone_ || raised.gone;
        }
        acknowledging_ = true;
        emit_.holding = true;
        if (arriving_ == 0) {   // raised outside any arrival - a test's call straight into a book: nothing would end it,
            acknowledged();     // so it is said at once, as the order stands, and what follows is said as it is raised
        }
    }

    // An order's arrival, as long as what it raises is held: from where the engine is handed it - a message off
    // its link, or a call into its days - to where that is done. Arrivals nest, a message's around its day's, and
    // what was held is said as the outermost ends, whichever path reached the engine.
    void arriving() {
        if (arriving_++ == 0) emit_.holding = true;   // all it raises held: a replace is raised once its replacement is done, and is said first
    }
    void arrived() {
        if (--arriving_ == 0) {
            acknowledged();
            emit_.release();   // what it raised that no acknowledgement held, as it was said
            unacknowledged_.clear();
        }
    }

    // An arrival open for as long as a call into the days lasts, however it returns.
    struct Arrival {
        explicit Arrival(Engine* engine) : self(engine) { self->arriving(); }
        ~Arrival() { self->arrived(); }
        Arrival(const Arrival&)            = delete;
        Arrival& operator=(const Arrival&) = delete;
        Engine* self;
    };

    // What the engine takes of the order acknowledged, either side of a trade, and the order taken out.
    void noted(const matching::Trade& trade) {
        if (acknowledging_ && (trade.aggressor_id == acknowledged_.id || trade.resting_id == acknowledged_.id)) acknowledged_taken_ += trade.qty;
        if (!acknowledging_ && arriving_ > 0) { unacknowledged_.push_back({ trade.aggressor_id, trade.qty, false }); unacknowledged_.push_back({ trade.resting_id, trade.qty, false }); }
    }
    void gone(const matching::Order& order) {
        if (acknowledging_ && order.id == acknowledged_.id) {
            acknowledged_gone_ = true;
        }
        if (!acknowledging_ && arriving_ > 0) unacknowledged_.push_back({ order.id, 0, true });
    }
    void lowered(const matching::Order& order, std::uint64_t taken) {
        if (acknowledging_ && order.id == acknowledged_.id) acknowledged_taken_ += taken;
        if (!acknowledging_ && arriving_ > 0) unacknowledged_.push_back({ order.id, taken, false });
    }

    // The arrival done: the acknowledgement said, and then what followed it. It is said done where the order was
    // taken out having traded nothing, and nothing more is to be told of it - "Order Dead means that the order
    // was accepted and automatically canceled", after which "no additional messages will be received for that
    // order" (OUCH 5.0, 3.2): an IOC that traded nothing. One that traded is live, its fills and what took out
    // the rest told after it (user ruling 2026-11-22: Order State D only where nothing follows).
    void acknowledged() {
        if (!acknowledging_) return;
        acknowledging_ = false;
        emit_.holding = false;
        const bool done = acknowledged_gone_ && acknowledged_taken_ == 0;
        if (acknowledged_replaced_ == 0) sim::emit_accepted(emit_.to, acknowledged_, done);
        else sim::emit_replaced(emit_.to, acknowledged_replaced_, acknowledged_, done);
        emit_.release();
    }

    matching::Order acknowledged_{};             // the order acknowledged, as the engine took it
    std::uint64_t   acknowledged_replaced_ = 0;  // the id it replaced, where it is a replacement
    std::size_t     acknowledged_book_ = 0;      // the book it is in
    std::uint64_t   acknowledged_taken_ = 0;     // what has been taken of it since: filled, or lowered
    bool            acknowledged_gone_ = false;  // has it been taken out: canceled, or eliminated
    bool            acknowledging_ = false;      // is an acknowledgement held
    std::size_t     arriving_ = 0;               // the arrivals open, one inside another
    struct Unacknowledged { std::uint64_t id; std::uint64_t taken; bool gone; };   // what an arrival raised of an order before its acknowledgement
    std::vector<Unacknowledged> unacknowledged_;   // each, until the arrival is done

    Holding<Emit>               emit_;
    std::atomic<std::uint64_t>& trades_;
    Book                        book_;
    Day                         day_;
    sim::IpcEngineServer<Day, OnRefused>  server_;
};

}