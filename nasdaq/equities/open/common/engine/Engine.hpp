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
        void operator()(std::uint64_t replaced, const matching::Order& order) const { self->acknowledge(order, replaced, 0, self->book_.shown_by(order)); }
    };

    struct OnReduced {
        Engine* self;
        void operator()(const matching::Order& order, std::uint64_t taken) const { self->lowered(order, taken); sim::emit_reduced(self->emit_, order, taken); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced, OnReduced>;

    // The day's callback: an order the phase it arrived in does not accept, framed onto the Ipc
    // for the gateway.
    struct OnRefused {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_refused(self->emit_, order, sim::Refusal::Phase); }
        void operator()(const matching::Order& order, sim::Refusal reason) const { sim::emit_refused(self->emit_, order, reason); }
                  void pending(std::uint64_t id) const { sim::emit_cancel_pending(self->emit_, id); }
                  void reduce(std::uint64_t id) const { sim::emit_reduce_refused(self->emit_, id); }
        // why the phase refused it, as its chart says
        void operator()(const matching::Order& order, matching::Reason reason) const {
            switch (reason) {
                case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime); return;
                case matching::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type); return;
                case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick); return;
                case matching::Reason::Midpoint: sim::emit_refused(self->emit_, order, sim::Refusal::Midpoint); return;
                case matching::Reason::Slid: sim::emit_refused(self->emit_, order, sim::Refusal::Slid); return;
                case matching::Reason::FatFinger: sim::emit_refused(self->emit_, order, sim::Refusal::FatFinger); return;
                case matching::Reason::LimitProtection: sim::emit_refused(self->emit_, order, sim::Refusal::LimitProtection); return;
            }
        }
    };

    using Day = matching::TradingPhases<Book, OnRefused>;

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          book_(OnTrade{this}, OnRested{this}, OnCanceled{this}, OnEliminated{this}, OnAccepted{this}, OnReplaced{this}, OnReduced{this}),
          day_(book_, OnRefused{this}),
          server_(day_, OnRefused{ this }) { book_.ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } });  book_.restricted(true); }

    // The callbacks hold the component itself, so it stays where it was built.
    Engine(const Engine&)            = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&)                 = delete;
    Engine& operator=(Engine&&)      = delete;

    // One pass: at most one order off the link, matched and its events emitted. False when there
    // was nothing there, which is what tells a component thread to back off.
    template <typename Inbound>
    bool step(Inbound& inbound) {
        return inbound.read([this](std::string_view message) { arriving(); server_.on_message(message); listed(message); arrived(); if (server_.book_asked()) told(server_.book_sequence()); });
    }

    // The book itself, for a test that puts an order in without going through a link.
    Book& book() { return book_; }

    // The trading day, for a test that walks it by hand.
    Day& day() { return day_; }
    // The file the engine's book is also written to as it is said; none where the path is empty. A
    // line is
    //   sequence,book,where,side,price,quantity,order,shown,showing
    // the place of the request answered in the sequencer's order, 0 where none numbered it; the
    // book, the venue's instruments in the order it declares them, from 0; where the engine holds
    // the order (MatchingEngine.hpp, each()); B or S; the price in the engine's own units, a market
    // order's the engine's own sentinel; what is left of it; its number; 1 where the book shows it;
    // and how much of it the book shows - all of it, a reserve order's floor, or nothing - which is
    // what a book built from the venue's feed is held against.
    // Each answer ends with a line "# sequence,orders".
    void dump(const std::string& path) {
        if (path.empty()) return;
        dump_ = std::fopen(path.c_str(), "w");
        if (dump_ == nullptr) { std::printf("BOOK dump: cannot write %s\n", path.c_str()); return; }
        std::fprintf(dump_, "sequence,book,where,side,price,quantity,order,shown,showing\n");
    }

    // Its own book, said as of the message that asked: every order it holds, then the end of them.
    void told(std::uint64_t sequence) {
        std::uint64_t orders = 0;
        book_.each([&](const matching::Order& order, char where) { said(order, where, sequence, 0); ++orders; });
        sim::emit_book_end(emit_, orders, sequence);
        if (dump_ == nullptr) return;
        std::fprintf(dump_, "# %llu,%llu\n", static_cast<unsigned long long>(sequence), static_cast<unsigned long long>(orders));
        std::fflush(dump_);
    }

    ~Engine() { if (dump_ != nullptr) std::fclose(dump_); }

    // An instrument the venue's store said, put in order before anything about it and taken by the Ipc server as
    // any message is, for its place in that order: one of its books, said on as it came to the gateways and the
    // feeds; one it keeps no book of, said loudly and not said on. Any other message is left as it is.
    void listed(std::string_view message) {
        if (message.size() < 3 || message[2] != sim::IpcType::Instrument) return;
        if (message.size() < 3 + sizeof(sim::ipc_ns::instrument_message)) {
            std::printf("INSTRUMENT message of %zu bytes, too short to say one\n", message.size());
            return;
        }
        const auto* m = sim::ipc_ns::instrument_message::parse(reinterpret_cast<const std::byte*>(message.data()) + 3);
        const auto instrument = m->symbol.get_trimmed().value();
        const bool kept = instrument == sim::instrument_symbol;
        if (!kept) {
            std::printf("INSTRUMENT %.*s is none this engine trades: not said on\n", static_cast<int>(instrument.size()), instrument.data());
            return;
        }
        // Its listing's tier and previous close, which its book's price bands' Percentage Parameter is chosen by, and the
        // prices that parameter is chosen and capped by and its bands rounded to, in the book's units (Trade.PriceBandSource OwnTrades).
        book_.band_listed(static_cast<std::int64_t>(static_cast<char>(m->luld_tier.get().value()) == '1' ? 1LL : static_cast<char>(m->luld_tier.get().value()) == '2' ? 2LL : 0LL), static_cast<std::int64_t>(m->reference.get().value()), 30000LL, 7500LL, 1500LL, 100LL);
        emit_(message.data(), message.size());
    }


private:
    void matched(const matching::Trade& trade) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        book_.band_traded(trade.price);   // a price its book's price bands' reference is the mean of
                  noted(trade);   // what it takes of an order not yet acknowledged
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        sim::emit_trade(emit_, trade, session());
    }

    // The market session the day of a book is in, as the Ipc codes it: the value it marks with each phase.
    std::int64_t session() {
        switch (day_.phase()) {
            case matching::Phase::Continuous: return 'R';
        }
        return 'R';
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
    void acknowledge(const matching::Order& order, std::uint64_t replaced, std::size_t book, matching::Showing showing = matching::Showing::Continued) {
        acknowledged();   // one held before it is said first
        acknowledged_ = order;
        acknowledged_showing_ = showing;   // what the book showed of a replace
        acknowledged_replaced_ = replaced;
        acknowledged_book_ = book;
        acknowledged_taken_ = 0;
        acknowledged_gone_ = order.qty == 0;   // a replacement with nothing left of it
        acknowledged_told_ = false;
        acknowledging_ = true;
        emit_.holding = true;
        if (arriving_ == 0) {   // raised outside any arrival - a test's call straight into a book: nothing would end it,
            acknowledged();     // so it is said at once, as the order stands, and what follows is said as it is raised
        }
    }

    // An order's arrival, as long as what it raises is held: from where the engine is handed it - a message off
    // its link, or a call into its days - to where that is done. Arrivals nest, a message's around its day's, and
    // what was held is said as the outermost ends, whichever path reached the engine.
    void arriving() { ++arriving_; }
    void arrived() {
        if (--arriving_ == 0) {
            acknowledged();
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
    }
    void gone(const matching::Order& order) {
        if (acknowledging_ && order.id == acknowledged_.id) {
            acknowledged_gone_ = true;
            acknowledged_told_ = order.prevented.qty > 0;   // a prevented match took it out, which a message of its own tells
        }
    }
    void lowered(const matching::Order& order, std::uint64_t taken) {
        if (acknowledging_ && order.id == acknowledged_.id) acknowledged_taken_ += taken;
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
        const bool done = acknowledged_gone_ && acknowledged_taken_ == 0 && !acknowledged_told_;
        if (acknowledged_replaced_ == 0) sim::emit_accepted(emit_.to, acknowledged_, done);
        else sim::emit_replaced(emit_.to, acknowledged_replaced_, acknowledged_, done, acknowledged_showing_);
        emit_.release();
    }

    matching::Order acknowledged_{};             // the order acknowledged, as the engine took it
    std::uint64_t   acknowledged_replaced_ = 0;  // the id it replaced, where it is a replacement
    std::size_t     acknowledged_book_ = 0;      // the book it is in
    std::uint64_t   acknowledged_taken_ = 0;     // what has been taken of it since: filled, or lowered
    bool            acknowledged_gone_ = false;  // has it been taken out: canceled, or eliminated
    bool            acknowledged_told_ = false;  // was it a prevented match that took it out
    bool            acknowledging_ = false;      // is an acknowledgement held
    std::size_t     arriving_ = 0;               // the arrivals open, one inside another
    matching::Showing acknowledged_showing_ = matching::Showing::Continued;   // what the book showed of it, where it is a replacement

    Holding<Emit>               emit_;
    std::atomic<std::uint64_t>& trades_;
    Book                        book_;
    Day                         day_;
    sim::IpcEngineServer<Day, OnRefused>  server_;
    // A template, so what it says of an order shown is said only where the venue's orders say so.
    template <typename Held>
    void said(const Held& order, char where, std::uint64_t sequence, std::size_t book) {
        sim::emit_book_order(emit_, order, where, sequence);
        if (dump_ == nullptr) return;
        int shown = 1;
        if constexpr (requires { order.shown; }) shown = order.shown ? 1 : 0;
        unsigned long long showing = shown ? static_cast<unsigned long long>(order.qty) : 0;
        if (shown) showing = static_cast<unsigned long long>(matching::showing(order));   // a reserve order shows its floor's worth
        std::fprintf(dump_, "%llu,%zu,%c,%c,%lld,%llu,%llu,%d,%llu\n", static_cast<unsigned long long>(sequence), book, where,
                     order.side == matching::Side::Buy ? 'B' : 'S', static_cast<long long>(order.price),
                     static_cast<unsigned long long>(order.qty), static_cast<unsigned long long>(order.id), shown, showing);
    }

    std::FILE* dump_ = nullptr;   // the file its book is also written to, where its settings name one
};

}