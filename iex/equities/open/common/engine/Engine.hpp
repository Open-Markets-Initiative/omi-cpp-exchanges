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
        void operator()(const matching::Order& order) const { sim::emit_rested(self->emit_, order, self->session()); }
    };

    struct OnCanceled {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_canceled(self->emit_, order, self->session()); }
    };

    struct OnEliminated {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_eliminated(self->emit_, order, self->session()); }
    };

    struct OnAccepted {
        Engine* self;
        void operator()(const matching::Order& order) const { sim::emit_accepted(self->emit_, order); }
    };

    struct OnReplaced {
        Engine* self;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { sim::emit_replaced(self->emit_, replaced, order, self->session()); }
    };

    struct OnReduced {
        Engine* self;
        void operator()(const matching::Order& order, std::uint64_t taken) const { sim::emit_reduced(self->emit_, order, taken, self->session()); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced, OnReduced>;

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
                case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime); return;
                case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick); return;
                case matching::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type); return;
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
          server_(day_, OnRefused{ this }) { book_.ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } }); }

    // The callbacks hold the component itself, so it stays where it was built.
    Engine(const Engine&)            = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&)                 = delete;
    Engine& operator=(Engine&&)      = delete;

    // One pass: at most one order off the link, matched and its events emitted. False when there
    // was nothing there, which is what tells a component thread to back off.
    template <typename Inbound>
    bool step(Inbound& inbound) {
        return inbound.read([this](std::string_view message) { emit_.begin(); server_.on_message(message); listed(message); if (server_.book_asked()) told(server_.book_sequence()); emit_.ended(); });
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
        book_.band_listed(static_cast<std::int64_t>(m->luld_tier.get().value_or(static_cast<std::remove_cvref_t<decltype(m->luld_tier.get())>::value_type>(255))), static_cast<std::int64_t>(m->reference.get().value_or(0)), 30000LL, 7500LL, 1500LL, 100LL);
        emit_(message.data(), message.size());
    }


private:
    void matched(const matching::Trade& trade) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        book_.band_traded(trade.price);   // a price its book's price bands' reference is the mean of
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        sim::emit_trade(emit_, trade, session());
    }

    // All one message sent the engine makes is one event, as the venue's Ipc marks where one ends (Ends Event):
    // what the engine says while it is on the message is held, and handed on once it is done with it - each frame
    // of a kind carrying the mark stamped with the time the first of them was said, the last of them marked as
    // ending the event. A frame said outside any message - a test's call straight into a book - is an event of
    // its own.
    struct Evented {
        explicit Evented(Emit to) : emit(std::move(to)) {}

        void operator()(const char* bytes, std::size_t length) {
            if (!open) {
                frame.assign(bytes, length);
                sim::stamp_event(frame.data(), frame.size(), sim::event_time(frame.data(), frame.size()), true);
                emit(frame.data(), frame.size());
                return;
            }
            held.append(bytes, length);
            ends.push_back(held.size());
        }

        // The engine begins on a message: what it says is held until it is done with it.
        void begin() { open = true; }

        // The engine is done with the message: what it said handed on, in order, as one event.
        void ended() {
            open = false;
            std::size_t last = ends.size();
            std::int64_t began = 0;
            std::size_t from = 0;
            for (std::size_t at = 0; at < ends.size(); from = ends[at++]) {
                if (!sim::in_event(held.data() + from, ends[at] - from)) continue;
                if (last == ends.size()) began = sim::event_time(held.data() + from, ends[at] - from);
                last = at;
            }
            from = 0;
            for (std::size_t at = 0; at < ends.size(); from = ends[at++]) {
                if (sim::in_event(held.data() + from, ends[at] - from)) sim::stamp_event(held.data() + from, ends[at] - from, began, at == last);
                emit(held.data() + from, ends[at] - from);
            }
            held.clear();
            ends.clear();
        }

        Emit                     emit;
        bool                     open = false;
        std::string              held;    // what was said since the engine began on the message, one frame after another
        std::vector<std::size_t> ends;    // where each frame ends
        std::string              frame;   // one said outside any message, kept so it costs no allocation once grown
    };

    // The market session the day of a book is in, as the Ipc codes it: the value it marks with each phase.
    std::int64_t session() {
        switch (day_.phase()) {
            case matching::Phase::Continuous: return 'R';
        }
        return 'R';
    }

    Evented                     emit_;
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