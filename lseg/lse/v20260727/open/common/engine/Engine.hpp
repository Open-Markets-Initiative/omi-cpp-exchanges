#pragma once

#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"
#include "protocols/ipc/IpcBus.hpp"

#include <array>
#include <cstddef>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>

namespace sim::components {

// The matching engine as a component: framed Ipc orders in from one link, framed Ipc events out
// through `emit`, and a book of its own that nothing else touches.
template <typename Emit, const auto& Traded>
class Engine {
    // The book's callbacks, as named types rather than lambdas.
    //
    // MatchingEngine takes its callbacks as template arguments so that a match calls through
    // nothing, and the venue deduces them from the lambdas it passes. A component cannot: a
    // lambda capturing `this` has no name to declare a member with. So each callback is a struct
    // holding the component it belongs to, which deduces the same way and costs the same
    // nothing - a std::function here would put an indirect call on every trade.
    struct OnTrade {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Trade& trade) const { self->matched(trade, book); }
    };

    struct OnRested {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_rested(self->emit_, order, Traded[book]); }
    };

    struct OnCanceled {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_canceled(self->emit_, order, Traded[book]); }
    };

    struct OnEliminated {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_eliminated(self->emit_, order, Traded[book]); }
    };

    struct OnAccepted {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_accepted(self->emit_, order, Traded[book]); }
    };

    struct OnReplaced {
        Engine*     self;
        std::size_t book;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { sim::emit_replaced(self->emit_, replaced, order, Traded[book]); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced>;

    // The books, one for each instrument the engine trades and in the venue's order, and the
    // routing between them: an order goes to the book of the instrument it names, and a cancel
    // to the book of the instrument its order is for. An order for an instrument the engine
    // does not trade is said so and left alone: the venue has no message for refusing it yet.
    class Books {
    public:
        explicit Books(Engine* self) : books_(made(self, std::make_index_sequence<Traded.size()>{})) {
            books_[0].ticked(matching::Ticks{ { { -4611686018427380000, 10000 }, { 10000000, 10000 }, { 20000000, 10000 }, { 50000000, 20000 }, { 100000000, 50000 }, { 200000000, 100000 }, { 500000000, 200000 }, { 1000000000, 500000 }, { 2000000000, 1000000 }, { 5000000000, 2000000 }, { 10000000000, 5000000 }, { 20000000000, 10000000 }, { 50000000000, 20000000 }, { 100000000000, 50000000 }, { 200000000000, 100000000 }, { 500000000000, 200000000 }, { 1000000000000, 500000000 }, { 2000000000000, 1000000000 }, { 5000000000000, 2000000000 } } });
            books_[1].ticked(matching::Ticks{ { { -4611686018427380000, 10000 }, { 10000000, 10000 }, { 20000000, 20000 }, { 50000000, 50000 }, { 100000000, 100000 }, { 200000000, 200000 }, { 500000000, 500000 }, { 1000000000, 1000000 }, { 2000000000, 2000000 }, { 5000000000, 5000000 }, { 10000000000, 10000000 }, { 20000000000, 20000000 }, { 50000000000, 50000000 }, { 100000000000, 100000000 }, { 200000000000, 200000000 }, { 500000000000, 500000000 }, { 1000000000000, 1000000000 }, { 2000000000000, 2000000000 }, { 5000000000000, 5000000000 } } });
            books_[2].ticked(matching::Ticks{ { { -4611686018427380000, 10000 }, { 10000000, 20000 }, { 20000000, 50000 }, { 50000000, 100000 }, { 100000000, 200000 }, { 200000000, 500000 }, { 500000000, 1000000 }, { 1000000000, 2000000 }, { 2000000000, 5000000 }, { 5000000000, 10000000 }, { 10000000000, 20000000 }, { 20000000000, 50000000 }, { 50000000000, 100000000 }, { 100000000000, 200000000 }, { 200000000000, 500000000 }, { 500000000000, 1000000000 }, { 1000000000000, 2000000000 }, { 2000000000000, 5000000000 }, { 5000000000000, 10000000000 } } });
            books_[0].monitor(3, 8);
            books_[1].monitor(5, 10);
            books_[2].monitor(5, 10);
            books_[0].tolerate(matching::Tolerance::AuctionPriceCollar, 90);
            books_[1].tolerate(matching::Tolerance::AuctionPriceCollar, 90);
            books_[2].tolerate(matching::Tolerance::AuctionPriceCollar, 90);
            books_[0].tolerate(matching::Tolerance::OpeningPriceMonitoring, 5);
            books_[1].tolerate(matching::Tolerance::OpeningPriceMonitoring, 5);
            books_[2].tolerate(matching::Tolerance::OpeningPriceMonitoring, 5);
            books_[0].tolerate(matching::Tolerance::RegularPriceCollar, 50);
            books_[1].tolerate(matching::Tolerance::RegularPriceCollar, 50);
            books_[2].tolerate(matching::Tolerance::RegularPriceCollar, 50);
            books_[0].tolerate(matching::Tolerance::ClosingFirstPriceMonitoring, 1);
            books_[1].tolerate(matching::Tolerance::ClosingFirstPriceMonitoring, 3);
            books_[2].tolerate(matching::Tolerance::ClosingFirstPriceMonitoring, 3);
            books_[0].tolerate(matching::Tolerance::ClosingSecondPriceMonitoring, 2);
            books_[1].tolerate(matching::Tolerance::ClosingSecondPriceMonitoring, 6);
            books_[2].tolerate(matching::Tolerance::ClosingSecondPriceMonitoring, 6);
            books_[0].most(matching::MostValue::MaximumOrderValue, 1500000000000000000LL);
            books_[1].most(matching::MostValue::MaximumOrderValue, 17190000000000000LL);
            books_[2].most(matching::MostValue::MaximumOrderValue, 1000000000000000000LL);
        }

        void on_new_order(const matching::Order& order, std::int32_t instrument) {
            if (Book* book = find(instrument)) book->on_new_order(order);
            else std::printf("UNTRADED instrument: order %llu left alone\n", (unsigned long long)order.id);
        }

        bool on_cancel(std::uint64_t id, std::int32_t instrument) {
            Book* book = find(instrument);
            return book != nullptr && book->on_cancel(id);
        }

        Book& operator[](std::size_t at) { return books_[at]; }

    private:
        // A book for each instrument, each callback knowing which book it is.
        template <std::size_t... At>
        static std::array<Book, sizeof...(At)> made(Engine* self, std::index_sequence<At...>) {
            return { Book(OnTrade{ self, At }, OnRested{ self, At }, OnCanceled{ self, At }, OnEliminated{ self, At }, OnAccepted{ self, At }, OnReplaced{ self, At })... };
        }

        Book* find(std::int32_t instrument) {
            for (std::size_t at = 0; at < books_.size(); ++at)
                if (Traded[at] == instrument) return &books_[at];
            return nullptr;
        }

        std::array<Book, Traded.size()> books_;
    };

    // The day's callbacks: an order a phase does not accept, what the venue announces as its
    // phases change, each auction it uncrosses, and what the auction it collects for would cross
    // at when asked, all framed onto the Ipc for the gateway and the feeds.
    struct OnRefused {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_refused(self->emit_, order, sim::Refusal::Phase, Traded[book]); }
        void operator()(const matching::Order& order, sim::Refusal reason, std::int32_t instrument) const { sim::emit_refused(self->emit_, order, reason, instrument); }
                  void cancel(std::uint64_t id, std::int32_t instrument) const { sim::emit_cancel_refused(self->emit_, id, instrument); }
                  void cancel(std::uint64_t id) const { sim::emit_cancel_refused(self->emit_, id, Traded[book]); }
                  // why a phase of matching refused it, as its chart says
                  void operator()(const matching::Order& order, matching::Reason reason) const {
                      switch (reason) {
                          case matching::Reason::Unopened: sim::emit_refused(self->emit_, order, sim::Refusal::Unopened, Traded[book]); return;
                          case matching::Reason::Expired: sim::emit_refused(self->emit_, order, sim::Refusal::Expired, Traded[book]); return;
                          case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime, Traded[book]); return;
                          case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick, Traded[book]); return;
                          case matching::Reason::Worth: sim::emit_refused(self->emit_, order, sim::Refusal::Worth, Traded[book]); return;
                          case matching::Reason::Band: sim::emit_refused(self->emit_, order, sim::Refusal::Band, Traded[book]); return;
                          case matching::Reason::OffClose: sim::emit_refused(self->emit_, order, sim::Refusal::OffClose, Traded[book]); return;
                          case matching::Reason::Quantity: sim::emit_refused(self->emit_, order, sim::Refusal::Quantity, Traded[book]); return;
                          case matching::Reason::Gone: sim::emit_refused(self->emit_, order, sim::Refusal::Gone, Traded[book]); return;
                      }
                  }
    };

    struct OnAnnounced {
        Engine* self;
        std::size_t book;
        void operator()(matching::Announcement announcement) const { sim::emit_announced(self->emit_, announcement, self->days_[book].phase_end(), Traded[book]); }
    };

    struct OnCrossed {
        Engine* self;
        std::size_t book;
        void operator()(matching::Cross cross, const matching::Indicative& at, std::uint64_t match) const { sim::emit_crossed(self->emit_, cross, at, match, Traded[book]); }
    };
    struct OnIndicated {
        Engine* self;
        std::size_t book;
        void operator()(matching::Cross cross, const matching::Indicative& at) const { sim::emit_indicated(self->emit_, cross, at, Traded[book]); }
    };
    using Day = matching::TradingPhases<Book, OnRefused, OnAnnounced, OnCrossed, OnIndicated>;
    // A day for each book, in the venue's order: an order goes to the day of the instrument it
    // names, and each change of phase is made in every day.
    class Days {
    public:
        Days(Engine* self, Books& books) : days_(made(self, books, std::make_index_sequence<Traded.size()>{})) {}

        void on_new_order(const matching::Order& order, std::int32_t instrument) {
            if (Day* day = find(instrument)) day->on_new_order(order);
            else std::printf("UNTRADED instrument: order %llu left alone\n", (unsigned long long)order.id);
        }

        bool on_cancel(std::uint64_t id, std::int32_t instrument) {
            Day* day = find(instrument);
            return day != nullptr && day->on_cancel(id);
        }

                  // A replace, to the day of the instrument it names: the replacement, and the order it replaces.
                  void on_replace(const matching::Order& order, std::uint64_t replaced, std::int32_t instrument) {
                      // A day whose chart describes no replace takes none: the venue's Ipc may carry
                      // one its basic day does not answer.
                      if constexpr (requires(Day& day) { day.on_replace(order, replaced); }) {
                          if (Day* day = find(instrument)) { day->on_replace(order, replaced); return; }
                          std::printf("UNTRADED instrument: replace of order %llu left alone\n", (unsigned long long)replaced);
                      } else {
                          (void)order; (void)instrument;
                          std::printf("UNANSWERED replace: the day's chart describes none, order %llu left alone\n", (unsigned long long)replaced);
                      }
                  }

        // An order or a cancel that names no instrument - a test's - is for the venue's first.
        void on_new_order(const matching::Order& order) { days_[0].on_new_order(order); }
        bool on_cancel(std::uint64_t id) { return days_[0].on_cancel(id); }

        bool openingcall() { bool moved = false; for (auto& day : days_) moved = day.openingcall() || moved; return moved; }
        bool regulartrading() { bool moved = false; for (auto& day : days_) moved = day.regulartrading() || moved; return moved; }
        bool closingcall() { bool moved = false; for (auto& day : days_) moved = day.closingcall() || moved; return moved; }
        bool closingcrossing() { bool moved = false; for (auto& day : days_) moved = day.closingcrossing() || moved; return moved; }
        bool postclose() { bool moved = false; for (auto& day : days_) moved = day.postclose() || moved; return moved; }
        bool end() { bool moved = false; for (auto& day : days_) moved = day.end() || moved; return moved; }
        void indicate() { for (auto& day : days_) day.indicate(); }
        void at(std::int64_t now) { for (auto& day : days_) day.at(now); }
        void clock(std::int64_t now) { for (auto& day : days_) day.clock(now); }
        auto& each() { return days_; }

        Day& operator[](std::size_t at) { return days_[at]; }

        // The day of one instrument, where a change is that instrument's alone; none where the venue lists no such one.
        Day* of(std::int32_t instrument) { return find(instrument); }

    private:
        // A day for each book, each callback knowing which book it is.
        template <std::size_t... At>
        static std::array<Day, sizeof...(At)> made(Engine* self, Books& books, std::index_sequence<At...>) {
            return { Day(books[At], OnRefused{ self, At }, OnAnnounced{ self, At }, OnCrossed{ self, At }, OnIndicated{ self, At })... };
        }

        Day* find(std::int32_t instrument) {
            for (std::size_t at = 0; at < days_.size(); ++at)
                if (Traded[at] == instrument) return &days_[at];
            return nullptr;
        }

        std::array<Day, Traded.size()> days_;
    };

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          books_(this),
          days_(this, books_),
          server_(days_, OnRefused{ this, 0 }) { for (std::size_t at = 0; at < Traded.size(); ++at) days_[at].reference(sim::reference_of(Traded[at])); }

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
        return inbound.read([this](std::string_view message) { emit_.time = sim::time_of(message); server_.on_message(message); stated(); });
    }

    // A book, for a test that puts an order in without going through a link: the venue's first
    // where it names none.
    Book& book(std::size_t at = 0) { return books_[at]; }

    // The trading day, for a test that walks it by hand.
    Days& day() { return days_; }

    // The venue's trading rules as its settings give them, set before it trades: each instrument's
    // static limits, and each board's timers and how far a market order sweeps. One nothing sets
    // them for keeps what its declaration and charts give.
    template <typename Settings>
    void rule(const Settings& c) {
        for (auto& day : days_.each()) { day.timer_marketorderextension(static_cast<std::int64_t>(c.rules_marketorderextension_seconds) * 1000000000LL, c.rules_marketorderextension_within); day.timer_extension(static_cast<std::int64_t>(c.rules_extension_seconds) * 1000000000LL, c.rules_extension_within); day.timer_aesp(static_cast<std::int64_t>(c.rules_aesp_seconds) * 1000000000LL, c.rules_aesp_within); day.timer_crossing(static_cast<std::int64_t>(c.rules_crossing_seconds) * 1000000000LL, c.rules_crossing_within); }
    }
    // Each orderbook's prices the message just taken set again, one message each, for the feeds to
    // publish: its static band - an auction, a limit reached, or the reference before the first
    // auction - its static price and its limits, from a book that keeps one; and its closing price,
    // as its day closes it.
    void stated() {
        for (std::size_t at = 0; at < Traded.size(); ++at) {
            auto& book = books_[at];
            if (book.opened()) {
                sim::emit_orderbook_price(emit_, sim::OrderbookPriceType::Open, book.opening_price(), Traded[at], book.opening_source());
            }
            if (book.closed()) {
                sim::emit_orderbook_price(emit_, sim::OrderbookPriceType::Close, book.closing_price(), Traded[at], book.closing_source());
            }
        }
    }


private:
    void matched(const matching::Trade& trade, std::size_t book) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        sim::emit_trade(emit_, trade, Traded[book]);
    }

    // What the engine says, each event of a kind a gateway answers a client upon stamped with the partition of the
    // venue's matching system the engine is and, in each field it holds for a message to a client, the next of the
    // one sequence the partition keeps across every client - in the order the event holds them, a Trade's one for
    // each order it executes - and handed on to where `emit` writes. Every gateway answering it writes the numbers
    // the engine gave, whichever gateway it is: "the Sequence No will be a sequence number assigned to messages of
    // the given partition" (MIT203 21.3, 5.2.1). Any other frame is handed on as it is.
    struct Numbering {
        explicit Numbering(Emit to) : emit(std::move(to)) {}

        static constexpr std::uint64_t partition = 1;   // the partition the engine is, as the venue numbers it

        template <typename Field>
        using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

        void operator()(const char* bytes, std::size_t length) {
            frame.assign(bytes, length);
            stamp(frame.data(), frame.size());
                    if (time != 0) sim::stamp_time(frame.data(), frame.size(), time);   // as its sequencer's journal says it again
            emit(frame.data(), frame.size());
        }

        void stamp(char* bytes, std::size_t length) {
            if (length < 3) return;
            std::byte* data = reinterpret_cast<std::byte*>(bytes) + 3;
            switch (bytes[2]) {
                case sim::IpcType::OrderCanceled: { if (length < 3 + sizeof(sim::ipc_ns::order_canceled_message)) return; auto* m = sim::ipc_ns::order_canceled_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::Trade: { if (length < 3 + sizeof(sim::ipc_ns::trade_message)) return; auto* m = sim::ipc_ns::trade_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->resting_sequence.set(static_cast<value_of<decltype(m->resting_sequence)>>(next++)); m->aggressor_sequence.set(static_cast<value_of<decltype(m->aggressor_sequence)>>(next++)); return; }
                case sim::IpcType::OrderRefused: { if (length < 3 + sizeof(sim::ipc_ns::order_refused_message)) return; auto* m = sim::ipc_ns::order_refused_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::OrderEliminated: { if (length < 3 + sizeof(sim::ipc_ns::order_eliminated_message)) return; auto* m = sim::ipc_ns::order_eliminated_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::OrderAccepted: { if (length < 3 + sizeof(sim::ipc_ns::order_accepted_message)) return; auto* m = sim::ipc_ns::order_accepted_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::OrderReplaced: { if (length < 3 + sizeof(sim::ipc_ns::order_replaced_message)) return; auto* m = sim::ipc_ns::order_replaced_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                case sim::IpcType::CancelRefused: { if (length < 3 + sizeof(sim::ipc_ns::cancel_refused_message)) return; auto* m = sim::ipc_ns::cancel_refused_message::parse(data); m->partition.set(static_cast<value_of<decltype(m->partition)>>(partition)); m->partition_sequence.set(static_cast<value_of<decltype(m->partition_sequence)>>(next++)); return; }
                default: return;
            }
        }

        Emit          emit;
        std::uint64_t next = 1;   // the partition's next number: its first message to a client is 1
                std::int64_t  time = 0;   // when the message being answered was put in order, which each event is stamped with; 0 for none, a test's
        std::string   frame;      // the event being stamped, kept so it costs no allocation once grown
    };

    Numbering                   emit_;
    std::atomic<std::uint64_t>& trades_;
    Books                       books_;
    Days                        days_;
    sim::IpcEngineServer<Days, OnRefused>  server_;
};

}