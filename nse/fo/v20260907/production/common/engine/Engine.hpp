#pragma once

#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"
#include "OrderbookHaltsComponent.hpp"
#include "protocols/ipc/IpcBus.hpp"

#include <array>
#include <cstddef>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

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
            books_[0].ticked(matching::Ticks{ { { -4611686018427387900, 20 } } });
            books_[1].ticked(matching::Ticks{ { { -4611686018427387900, 10 } } });
            books_[2].ticked(matching::Ticks{ { { -4611686018427387900, 100 } } });
            books_[3].ticked(matching::Ticks{ { { -4611686018427387904, 1 } } });
            books_[4].ticked(matching::Ticks{ { { -4611686018427387900, 20 } } });
            books_[5].ticked(matching::Ticks{ { { -4611686018427387900, 10 } } });
            books_[0].daily(10);
            books_[1].daily(10);
            books_[2].daily(10);
            books_[3].daily(10);
            books_[4].daily(10);
            books_[5].daily(10);
            books_[2].closing(3);
            books_[3].closing(3);
            books_[0].lotted(matching::Ticks{ { { 0, 30 } } });
            books_[1].lotted(matching::Ticks{ { { 0, 65 } } });
            books_[2].lotted(matching::Ticks{ { { 0, 50 } } });
            books_[3].lotted(matching::Ticks{ { { 0, 19050 } } });
            books_[4].lotted(matching::Ticks{ { { 0, 30 } } });
            books_[5].lotted(matching::Ticks{ { { 0, 65 } } });
            books_[4].listing(1u);
            books_[5].listing(1u);
            books_[0].market_range(matching::PriceRange{ { { 0LL, 0LL, 10000LL }, { 1000000LL, 100LL, 0LL } } });
            books_[1].market_range(matching::PriceRange{ { { 0LL, 0LL, 10000LL }, { 1000000LL, 100LL, 0LL } } });
            books_[2].market_range(matching::PriceRange{ { { 0LL, 0LL, 150LL }, { 5000LL, 300LL, 0LL } } });
            books_[3].market_range(matching::PriceRange{ { { 0LL, 0LL, 150LL }, { 5000LL, 300LL, 0LL } } });
            books_[4].market_range(matching::PriceRange{ { { 0LL, 0LL, 10000LL }, { 1000000LL, 100LL, 0LL } } });
            books_[5].market_range(matching::PriceRange{ { { 0LL, 0LL, 10000LL }, { 1000000LL, 100LL, 0LL } } });
            books_[0].band_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[1].band_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[2].band_range(matching::PriceRange{ { { 0LL, 0LL, 150LL }, { 5000LL, 300LL, 0LL } } });
            books_[3].band_range(matching::PriceRange{ { { 0LL, 0LL, 150LL }, { 5000LL, 300LL, 0LL } } });
            books_[4].band_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[5].band_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[0].stop_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[1].stop_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[2].stop_range(matching::PriceRange{ { { 0LL, 0LL, 150LL }, { 5000LL, 300LL, 0LL } } });
            books_[3].stop_range(matching::PriceRange{ { { 0LL, 0LL, 150LL }, { 5000LL, 300LL, 0LL } } });
            books_[4].stop_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
            books_[5].stop_range(matching::PriceRange{ { { 0LL, 0LL, 20000LL }, { 1000000LL, 200LL, 0LL } } });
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
                          case matching::Reason::Ineligible: sim::emit_refused(self->emit_, order, sim::Refusal::Ineligible, Traded[book]); return;
                          case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime, Traded[book]); return;
                          case matching::Reason::Disclosing: sim::emit_refused(self->emit_, order, sim::Refusal::Disclosing, Traded[book]); return;
                          case matching::Reason::Stop: sim::emit_refused(self->emit_, order, sim::Refusal::Stop, Traded[book]); return;
                          case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick, Traded[book]); return;
                          case matching::Reason::Limit: sim::emit_refused(self->emit_, order, sim::Refusal::Limit, Traded[book]); return;
                          case matching::Reason::UnderLot: sim::emit_refused(self->emit_, order, sim::Refusal::UnderLot, Traded[book]); return;
                          case matching::Reason::Lot: sim::emit_refused(self->emit_, order, sim::Refusal::Lot, Traded[book]); return;
                          case matching::Reason::SelfMatch: sim::emit_refused(self->emit_, order, sim::Refusal::SelfMatch, Traded[book]); return;
                          case matching::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type, Traded[book]); return;
                          case matching::Reason::Unopened: sim::emit_refused(self->emit_, order, sim::Refusal::Unopened, Traded[book]); return;
                          case matching::Reason::Band: sim::emit_refused(self->emit_, order, sim::Refusal::Band, Traded[book]); return;
                          case matching::Reason::Disclosure: sim::emit_refused(self->emit_, order, sim::Refusal::Disclosure, Traded[book]); return;
                          case matching::Reason::DisclosedUnderLot: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedUnderLot, Traded[book]); return;
                          case matching::Reason::DisclosedLot: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedLot, Traded[book]); return;
                          case matching::Reason::DisclosedImmediate: sim::emit_refused(self->emit_, order, sim::Refusal::DisclosedImmediate, Traded[book]); return;
                          case matching::Reason::TriggerTick: sim::emit_refused(self->emit_, order, sim::Refusal::TriggerTick, Traded[book]); return;
                          case matching::Reason::Trigger: sim::emit_refused(self->emit_, order, sim::Refusal::Trigger, Traded[book]); return;
                          case matching::Reason::Distance: sim::emit_refused(self->emit_, order, sim::Refusal::Distance, Traded[book]); return;
                          case matching::Reason::Reached: sim::emit_refused(self->emit_, order, sim::Refusal::Reached, Traded[book]); return;
                          case matching::Reason::Untraded: sim::emit_refused(self->emit_, order, sim::Refusal::Untraded, Traded[book]); return;
                          case matching::Reason::Halt: sim::emit_refused(self->emit_, order, sim::Refusal::Halt, Traded[book]); return;
                          case matching::Reason::Locked: sim::emit_refused(self->emit_, order, sim::Refusal::Locked, Traded[book]); return;
                      }
                  }
                  // why the phase refused a cancel, as its chart says
                  void cancel(std::uint64_t id, matching::Reason reason) const {
                      switch (reason) {
                          case matching::Reason::Locked: sim::emit_cancel_refused(self->emit_, id, Traded[book], sim::Refusal::Locked); return;
                          case matching::Reason::Unopened: sim::emit_cancel_refused(self->emit_, id, Traded[book], sim::Refusal::Unopened); return;
                          default: break;   // a reason it refuses orders for alone
                      }
                      sim::emit_cancel_refused(self->emit_, id, Traded[book]);
                  }
    };

    struct OnAnnounced {
        Engine* self;
        std::size_t book;
        void operator()(matching::Announcement announcement) const { sim::emit_announced(self->emit_, announcement, Traded[book]); }
    };

    struct OnCrossed {
        Engine* self;
        std::size_t book;
        void operator()(matching::Cross cross, const matching::Indicative& at, std::uint64_t match) const { sim::emit_crossed(self->emit_, cross, at, match == 0 ? 0 : ++self->matched_, Traded[book]); }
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

        bool preopen() { bool moved = false; for (auto& day : days_) moved = day.preopen() || moved; return moved; }
        bool limitonly() { bool moved = false; for (auto& day : days_) moved = day.limitonly() || moved; return moved; }
        bool entryclose() { bool moved = false; for (auto& day : days_) moved = day.entryclose() || moved; return moved; }
        bool ordermatching() { bool moved = false; for (auto& day : days_) moved = day.ordermatching() || moved; return moved; }
        bool open() { bool moved = false; for (auto& day : days_) moved = day.open() || moved; return moved; }
        bool lasthalfhour() { bool moved = false; for (auto& day : days_) moved = day.lasthalfhour() || moved; return moved; }
        bool closingrangehalfhour() { bool moved = false; for (auto& day : days_) moved = day.closingrangehalfhour() || moved; return moved; }
        bool closingrangewindow() { bool moved = false; for (auto& day : days_) moved = day.closingrangewindow() || moved; return moved; }
        bool closingrange() { bool moved = false; for (auto& day : days_) moved = day.closingrange() || moved; return moved; }
        bool close() { bool moved = false; for (auto& day : days_) moved = day.close() || moved; return moved; }
        void indicate() { for (auto& day : days_) day.indicate(); }
        void at(std::int64_t now) { for (auto& day : days_) day.at(now); }

        // A book's day stopped or resumed for a reason outside its phases, by its place in the venue's order.
        bool stop_trading(std::size_t book) { return book < days_.size() && stopped(days_[book], true); }
        bool resume_trading(std::size_t book) { return book < days_.size() && stopped(days_[book], false); }

        bool decided(const sim::ipc_ns::market_state_decision_message& decision, std::int32_t named, std::string_view symbol, bool security) {
            static constexpr std::array<std::string_view, Traded.size()> symbols{ { "BANKNIFTY26DEC", "NIFTY26DEC", "MARUTI26DEC", "SUZLON26DEC", "BANKNIFTY27JAN", "NIFTY27JAN" } };   // each book's, as its listing declares it
            bool answered = true;
            for (std::size_t book = 0; book < Traded.size(); ++book) {
                if (security ? symbols[book] != symbol : Traded[book] != named) continue;
                const bool was = halts_.find({ static_cast<std::uint64_t>(book) }) != nullptr;
                if (!halts_.on(decision, static_cast<std::uint64_t>(book))) {
                    std::printf("HALT REFUSED: the halts of orderbook %lld do not answer the decision\n", static_cast<long long>(Traded[book]));
                    answered = false;
                    continue;
                }
                const bool now = halts_.find({ static_cast<std::uint64_t>(book) }) != nullptr;
                if (!was && now) stop_trading(book);
                if (was && !now) resume_trading(book);
            }
            return answered;
        }

    private:
        static bool stopped(Day& day, bool stop) {
            if constexpr (requires { day.stop_trading(); day.resume_trading(); }) { return stop ? day.stop_trading() : day.resume_trading(); }
            else { (void)day; (void)stop; return false; }
        }

    public:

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
                  sim::engine::orderbookhalts::Instances halts_;   // each book's open halts, by its place in the venue's order
    };

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          books_(this),
          days_(this, books_),
          server_(days_, OnRefused{ this, 0 }) { for (std::size_t at = 0; at < Traded.size(); ++at) days_[at].reference(sim::reference_of(Traded[at]));  for (std::size_t at = 0; at < Traded.size(); ++at) books_[at].triggered([this, at](const matching::Order& order) { sim::emit_triggered(emit_, order, Traded[at]); });  for (std::size_t at = 0; at < Traded.size(); ++at) books_[at].published([this, at](const matching::Order& order) { sim::emit_published(emit_, order, Traded[at]); }); }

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
        return inbound.read([this](std::string_view message) { emit_.time = sim::time_of(message); server_.on_message(message); if (const auto asked = server_.break_asked()) broke(asked->first, asked->second); if (const auto asked = server_.withdraw_asked()) withdraw(asked->order, asked->instrument); });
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
        for (std::size_t at = 0; at < Traded.size(); ++at) books_[at].band_times(static_cast<std::int64_t>(c.price_band_period_seconds) * 1000000000LL, static_cast<std::int64_t>(c.price_band_stale_seconds) * 1000000000LL);   // the price band's period, and how long its reference stands with no trade, as the settings give them
        for (std::size_t at = 0; at < Traded.size(); ++at) books_[at].flex_times(static_cast<std::int64_t>(c.band_flexing_first_cooling_seconds) * 1000000000LL, static_cast<std::int64_t>(c.band_flexing_first_late_cooling_seconds) * 1000000000LL, static_cast<std::int64_t>(c.band_flexing_second_cooling_seconds) * 1000000000LL, static_cast<std::int64_t>(c.band_flexing_later_cooling_seconds) * 1000000000LL);   // the flexing's cooling offs, as the settings give them
    }

private:
    void matched(const matching::Trade& trade, std::size_t book) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        books_[book].band_traded(trade.price);   // a price its book's price bands' reference is the mean of
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        // The venue's own number for the match: a book numbers only its own, and the venue counts once
                  // over all its orderbooks, so a number names one match venue-wide.
                  matching::Trade numbered = trade;
                  numbered.match_id = ++matched_;
                  sim::emit_trade(emit_, numbered, Traded[book]);
                  remember(numbered, book);
    }

    // Each match the engine made today, by the number its fills were told under: its two orders and
    // its book. A match is broken once, and forgotten then; one never broken is kept the day.
    struct Made {
        std::uint64_t aggressor;
        std::uint64_t resting;
        std::size_t   book;
        matching::Trade trade;            // the trade itself, said again as it is broken
    };

    void remember(const matching::Trade& trade, std::size_t book) {
        made_[trade.match_id] = Made{ trade.aggressor_id, trade.resting_id, book, trade };
    }

    // A match broken, as a supervisor asked: told with its two orders, the book unchanged. A number
    // the engine gave no match - or one already broken - is refused, and nothing is said.
    void broke(std::uint64_t match, char reason) {
        const auto found = made_.find(match);
        if (found == made_.end()) {
            std::printf("BREAK refused: no match %llu\n", static_cast<unsigned long long>(match));
            return;
        }
        std::printf("BREAK match=%llu reason=%c\n", static_cast<unsigned long long>(match), reason);
        sim::emit_trade_broken(emit_, match, found->second.aggressor, found->second.resting, reason, found->second.trade, Traded[found->second.book]);
        made_.erase(found);
    }

    std::unordered_map<std::uint64_t, Made> made_;

    // An exchange's own withdrawal, as its supervisor asked: every order a book holds - resting, or held for an auction
    // - that the order, the orderbook and the firm it names each match, none where 0 or blank, canceled and told so,
    // Withdrawn, whatever the phase. One matching nothing says nothing. The books are left as they stand otherwise.
    void withdraw(std::uint64_t order, std::int32_t instrument) {
        std::size_t withdrawn = 0;
        for (std::size_t book = 0; book < 6; ++book) {
            if (instrument != 0 && Traded[book] != instrument) continue;
            std::vector<std::uint64_t> found;
            books_[book].each([&](const matching::Order& held, char) {
                if ((order == 0 || held.id == order)) found.push_back(held.id);
            });
            for (const std::uint64_t id : found) {
                if (books_[book].on_cancel(id, matching::Elimination::Withdrawn)) ++withdrawn;
            }
        }
        std::printf("WITHDRAW order=%llu instrument=%lld: %zu withdrawn\n", static_cast<unsigned long long>(order), static_cast<long long>(instrument), withdrawn);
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
    Books                       books_;
    std::uint64_t               matched_ = 0;   // the last match number it gave, one count over all its books
    Days                        days_;
    sim::IpcEngineServer<Days, OnRefused>  server_;
};

}