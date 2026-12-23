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
#include <stdexcept>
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
        void operator()(const matching::Trade& trade) const { self->matched(trade, book); self->tested(trade.price, book); }
    };

    struct OnRested {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_rested(self->emit_, order, Traded[book]); }
    };

    struct OnCanceled {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { self->gone(order); sim::emit_canceled(self->emit_, order, Traded[book]); }
    };

    struct OnEliminated {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { self->gone(order); sim::emit_eliminated(self->emit_, order, Traded[book]); }
    };

    struct OnAccepted {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { self->acknowledge(order, 0, book); }
    };

    struct OnReplaced {
        Engine*     self;
        std::size_t book;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { self->acknowledge(order, replaced, book, self->books_[book].shown_by(order)); }
    };

    struct OnReduced {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order, std::uint64_t taken) const { self->lowered(order, taken); sim::emit_reduced(self->emit_, order, taken, Traded[book]); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced, OnReduced>;

    // The books, one for each instrument the engine trades and in the venue's order, and the
    // routing between them: an order goes to the book of the instrument it names, and a cancel
    // to the book of the instrument its order is for. An order for an instrument the engine
    // does not trade is said so and left alone: the venue has no message for refusing it yet.
    class Books {
    public:
        explicit Books(Engine* self) : books_(made(self, std::make_index_sequence<Traded.size()>{})) {
            for (std::size_t at = 0; at < Traded.size(); ++at) {
                switch (sim::venue_at(Traded[at])) {
                    case 0: books_[at].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } }); books_[at].restricted(true); break;
                    case 1: books_[at].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } }); break;
                    case 2: books_[at].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } }); break;
                    default: break;
                }
            }
        }

        void on_new_order(const matching::Order& order, std::string_view instrument) {
            if (Book* book = find(instrument)) book->on_new_order(order);
            else std::printf("UNTRADED instrument: order %llu left alone\n", (unsigned long long)order.id);
        }

        bool on_cancel(std::uint64_t id, std::string_view instrument) {
            Book* book = find(instrument);
            return book != nullptr && book->on_cancel(id);
        }

        Book& operator[](std::size_t at) { return books_[at]; }

    private:
        // A book for each instrument, each callback knowing which book it is.
        template <std::size_t... At>
        static std::array<Book, sizeof...(At)> made(Engine* self, std::index_sequence<At...>) {
            return { Book(OnTrade{ self, At }, OnRested{ self, At }, OnCanceled{ self, At }, OnEliminated{ self, At }, OnAccepted{ self, At }, OnReplaced{ self, At }, OnReduced{ self, At })... };
        }

        Book* find(std::string_view instrument) {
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
        void operator()(const matching::Order& order, sim::Refusal reason, std::string_view instrument) const { sim::emit_refused(self->emit_, order, reason, instrument); }
                  void pending(std::uint64_t id, std::string_view instrument) const { sim::emit_cancel_pending(self->emit_, id, instrument); }
                  void reduce(std::uint64_t id, std::string_view instrument) const { sim::emit_reduce_refused(self->emit_, id, instrument); }
                  void pending(std::uint64_t id) const { sim::emit_cancel_pending(self->emit_, id, Traded[book]); }
                  void reduce(std::uint64_t id) const { sim::emit_reduce_refused(self->emit_, id, Traded[book]); }
                  // why a phase of matching refused it, as its chart says
                  void operator()(const matching::Order& order, matching::Reason reason) const {
                      switch (reason) {
                          case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick, Traded[book]); return;
                          case matching::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime, Traded[book]); return;
                          case matching::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type, Traded[book]); return;
                          case matching::Reason::Pegging: sim::emit_refused(self->emit_, order, sim::Refusal::Pegging, Traded[book]); return;
                          case matching::Reason::Cross: sim::emit_refused(self->emit_, order, sim::Refusal::Cross, Traded[book]); return;
                          case matching::Reason::Aggressive: sim::emit_refused(self->emit_, order, sim::Refusal::Aggressive, Traded[book]); return;
                          case matching::Reason::Midpoint: sim::emit_refused(self->emit_, order, sim::Refusal::Midpoint, Traded[book]); return;
                          case matching::Reason::Floor: sim::emit_refused(self->emit_, order, sim::Refusal::Floor, Traded[book]); return;
                          case matching::Reason::Halt: sim::emit_refused(self->emit_, order, sim::Refusal::Halt, Traded[book]); return;
                          case matching::Reason::Unreferenced: sim::emit_refused(self->emit_, order, sim::Refusal::Unreferenced, Traded[book]); return;
                          case matching::Reason::Phase: sim::emit_refused(self->emit_, order, sim::Refusal::Phase, Traded[book]); return;
                          case matching::Reason::Slid: sim::emit_refused(self->emit_, order, sim::Refusal::Slid, Traded[book]); return;
                          case matching::Reason::FatFinger: sim::emit_refused(self->emit_, order, sim::Refusal::FatFinger, Traded[book]); return;
                          case matching::Reason::LimitProtection: sim::emit_refused(self->emit_, order, sim::Refusal::LimitProtection, Traded[book]); return;
                      }
                  }
    };

    struct OnAnnounced {
        Engine* self;
        std::size_t book;
        void operator()(matching::Announcement announcement) const { sim::emit_announced(self->emit_, announcement, (*self->days_[book].announced_reason() != '\0' ? std::string_view(self->days_[book].announced_reason()) : self->server_.phase_reason()), self->server_.phase_release(), self->days_[book].collar_reference(), self->days_[book].collar_upper(), self->days_[book].collar_lower(), self->days_[book].collar_extension(), Traded[book]); if (announcement == matching::Announcement::StartOfMessages) { self->restrict_kept(book); } if (announcement == matching::Announcement::EndOfSystemHours) { self->keep_restrictions(book); } }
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
        Days(Engine* self, Books& books) : self_(self), days_(made(self, books, std::make_index_sequence<Traded.size()>{})) {}

        void on_new_order(const matching::Order& order, std::string_view instrument) {
            const Arrival arrival(self_);   // what the order raises, held until it is done
            if (Day* day = find(instrument)) day->on_new_order(order);
            else std::printf("UNTRADED instrument: order %llu left alone\n", (unsigned long long)order.id);
        }

        bool on_cancel(std::uint64_t id, std::string_view instrument) {
            Day* day = find(instrument);
            return day != nullptr && day->on_cancel(id);
        }

                  // A replace, to the day of the instrument it names: the replacement, and the order it replaces.
                  void on_replace(const matching::Order& order, std::uint64_t replaced, std::string_view instrument) {
                      const Arrival arrival(self_);   // what the replace raises, held until it is done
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

                  // A reduce, to the day of the instrument it names: the order, and the size to leave it at.
                  bool on_reduce(std::uint64_t id, std::uint64_t qty, std::string_view instrument) {
                      Day* day = find(instrument);
                      return day != nullptr && day->on_reduce(id, qty);
                  }
                  // And one carrying the order's marking as of it, which the day gives the engine.
                  bool on_reduce_marked(std::uint64_t id, std::uint64_t qty, bool short_sale, std::string_view instrument) {
                      Day* day = find(instrument);
                      return day != nullptr && day->on_reduce_marked(id, qty, short_sale);
                  }

        // An order or a cancel that names no instrument - a test's - is for the venue's first.
        void on_new_order(const matching::Order& order) { const Arrival arrival(self_); days_[0].on_new_order(order); }
        bool on_cancel(std::uint64_t id) { return days_[0].on_cancel(id); }

        bool preopen() { bool moved = false; for (auto& day : days_) moved = day.preopen() || moved; return moved; }
        bool openinglockin() { bool moved = false; for (auto& day : days_) moved = day.openinglockin() || moved; return moved; }
        bool halt() { bool moved = false; for (auto& day : days_) moved = day.halt() || moved; return moved; }
        bool open() { bool moved = false; for (auto& day : days_) moved = day.open() || moved; return moved; }
        bool openinglockout() { bool moved = false; for (auto& day : days_) moved = day.openinglockout() || moved; return moved; }
        bool openinglate() { bool moved = false; for (auto& day : days_) moved = day.openinglate() || moved; return moved; }
        bool preclose() { bool moved = false; for (auto& day : days_) moved = day.preclose() || moved; return moved; }
        bool quote() { bool moved = false; for (auto& day : days_) moved = day.quote() || moved; return moved; }
        bool postpone() { bool moved = false; for (auto& day : days_) moved = day.postpone() || moved; return moved; }
        bool resume() { bool moved = false; for (auto& day : days_) moved = day.resume() || moved; return moved; }
        bool closinglockout() { bool moved = false; for (auto& day : days_) moved = day.closinglockout() || moved; return moved; }
        bool close() { bool moved = false; for (auto& day : days_) moved = day.close() || moved; return moved; }
        bool closingfreeze() { bool moved = false; for (auto& day : days_) moved = day.closingfreeze() || moved; return moved; }
        bool extendedtradingcloseend() { bool moved = false; for (auto& day : days_) moved = day.extendedtradingcloseend() || moved; return moved; }
        bool end() { bool moved = false; for (auto& day : days_) moved = day.end() || moved; return moved; }
        void indicate(bool early, matching::Cross asked) { for (auto& day : days_) day.indicate(early, asked); }
        void at(std::int64_t now) { for (auto& day : days_) day.at(now); }
        void clock(std::int64_t now) { for (auto& day : days_) day.clock(now); }

        Day& operator[](std::size_t at) { return days_[at]; }

                  // Each book's count of changes, and a held halt of each book the change moved, where the change that
                  // starts it names no instrument: a book it found already halted is not held anew.
                  std::array<std::uint64_t, Traded.size()> moves() const { std::array<std::uint64_t, Traded.size()> made{}; for (std::size_t at = 0; at < made.size(); ++at) made[at] = days_[at].phases(); return made; }
                  void holding(matching::Hold hold, const std::array<std::uint64_t, Traded.size()>& before) { for (std::size_t at = 0; at < days_.size(); ++at) days_[at].holding(hold, before[at]); }

        // The day of one instrument, where a change is that instrument's alone; none where the venue lists no such one.
        Day* of(std::string_view instrument) { return find(instrument); }

    private:
        // A day for each book, each callback knowing which book it is.
        template <std::size_t... At>
        static std::array<Day, sizeof...(At)> made(Engine* self, Books& books, std::index_sequence<At...>) {
            return { Day(books[At], OnRefused{ self, At }, OnAnnounced{ self, At }, OnCrossed{ self, At }, OnIndicated{ self, At })... };
        }

        Day* find(std::string_view instrument) {
            for (std::size_t at = 0; at < days_.size(); ++at)
                if (Traded[at] == instrument) return &days_[at];
            return nullptr;
        }

        Engine*                        self_;   // the engine, whose arrival each order's call into the days is
        std::array<Day, Traded.size()> days_;
    };

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          books_(this),
          days_(this, books_),
          server_(days_, OnRefused{ this, 0 }) { for (std::size_t at = 0; at < Traded.size(); ++at) days_[at].reference(sim::reference_of(Traded[at]));  for (std::size_t at = 0; at < Traded.size(); ++at) { switch (sim::venue_at(Traded[at])) { case 0: days_[at].collar(10000, 9500, 10500, 1500); break; case 1: days_[at].collar(10000, 9500, 10500, 1500); break; case 2: days_[at].collar(10000, 9500, 10500, 1500); break; default: break; } }}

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
        return inbound.read([this](std::string_view message) { emit_.to.time = sim::time_of(message); arriving(); server_.on_message(message); listed(message); arrived(); if (server_.book_asked()) told(server_.book_sequence()); if (const auto asked = server_.break_asked()) broke(asked->first, asked->second); if (const auto asked = server_.withdraw_asked()) withdraw(asked->order, asked->instrument); if (std::string taken = server_.exchange_state_taken(); !taken.empty()) { took_exchange_state(taken); } });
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
        for (std::size_t at = 0; at < Traded.size(); ++at) books_[at].band_times(static_cast<std::int64_t>(c.price_band_window_seconds) * 1000000000LL, static_cast<std::int64_t>(c.price_band_hold_seconds) * 1000000000LL);   // the price bands' window and hold, as the settings give them
    }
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
        for (std::size_t book = 0; book < Traded.size(); ++book) books_[book].each([&](const matching::Order& order, char where) { said(order, where, sequence, book); ++orders; });
        sim::emit_book_end(emit_, orders, sequence);
        if (dump_ == nullptr) return;
        std::fprintf(dump_, "# %llu,%llu\n", static_cast<unsigned long long>(sequence), static_cast<unsigned long long>(orders));
        std::fflush(dump_);
    }

    ~Engine() { if (dump_ != nullptr) std::fclose(dump_); }

    // A book's system hours have ended: counted, and as the last of the engine's books whose day started today ends, the
    // securities put under the short sale price test today are said to the exchange state, which keeps the test in effect
    // through the next trading day. Said once a day; a book ending again says nothing more, and one whose day never started
    // holds nothing up.
    void keep_restrictions(std::size_t book) {
        if (exchange_state_ended_.empty()) {
            exchange_state_ended_.assign(Traded.size(), false);
        }
        if (book >= exchange_state_ended_.size() || exchange_state_ended_[book]) {
            return;
        }
        exchange_state_ended_[book] = true;
        if (++exchange_state_ends_ < exchange_state_starts_) {
            return;
        }
        say_exchange_state();
    }

    // What the engine says to the exchange state, each frame counted and summed as it is said.
    struct Counting {
        Engine* self;
        void operator()(const char* frame, std::size_t size) const { self->counted(frame, size); }
    };

    void counted(const char* frame, std::size_t size) {
        said_sum_ = sim::exchange_state::summed(said_sum_, std::string_view(frame, size));
        ++said_count_;
        emit_(frame, size);
    }

    // The securities put under the test today, said to the exchange state under the engine's own name: a start, a
    // restriction for each, and an end counting them with their checksum.
    void say_exchange_state() {
        static constexpr std::string_view part = "engine";
        said_count_ = 0;
        said_sum_ = sim::exchange_state::basis;
        if (!sim::exchange_state::emit_start(emit_, exchange_state_date_, part)) {
            throw std::runtime_error("the engine's part engine is longer than the exchange state's Exchange State Part holds");
        }
        Counting counting{ this };
        for (std::size_t book = 0; book < restricted_today_.size(); ++book) {
            if (restricted_today_[book]) {
                sim::exchange_state::emit_restriction(counting, sim::exchange_state::Restriction{ std::string(Traded[book]), std::string(part) });
            }
        }
        sim::exchange_state::emit_end(emit_, exchange_state_date_, part, said_count_, said_sum_);
        std::printf("EXCHANGE STATE said: %u restrictions as %.*s's\n", said_count_, static_cast<int>(part.size()), part.data());
    }

    // The book an instrument is traded in; past the last where the engine trades none of it.
    static std::size_t restricted_book(std::string_view instrument) {
        for (std::size_t at = 0; at < Traded.size(); ++at) {
            if (Traded[at] == instrument) {
                return at;
            }
        }
        return Traded.size();
    }

    // A message of the exchange state, as the day starts: its start begins what is taken back, each restriction waits for its
    // book's messages to start, and its end is held to what it counted.
    void took_exchange_state(const std::string& frame) {
        const char kind = sim::exchange_state::kind_of(frame);
        if (kind == sim::IpcType::ExchangeStateStart) {
            const auto start = sim::exchange_state::start_of(frame);
            exchange_state_date_ = start ? start->date : 0;
            taken_count_ = 0;
            taken_sum_ = sim::exchange_state::basis;
            return;
        }
        if (kind == sim::IpcType::ExchangeStateEnd) {
            const auto end = sim::exchange_state::end_of(frame);
            if (!end || end->count != taken_count_ || end->checksum != taken_sum_) {
                throw std::runtime_error("the exchange state said " + std::to_string(taken_count_) + " messages, and its end counts " + std::to_string(end ? end->count : 0) + " or its checksum differs: refused");
            }
            std::printf("EXCHANGE STATE %u restrictions taken back for %u\n", taken_count_, exchange_state_date_);
            return;
        }
        ++taken_count_;
        taken_sum_ = sim::exchange_state::summed(taken_sum_, frame);
        if (kind == sim::IpcType::ExchangeStateRestriction) {
            if (const auto kept = sim::exchange_state::restriction_of(frame)) {
                if (const std::size_t book = restricted_book(kept->instrument); book < restricted_kept_.size()) {
                    restricted_kept_[book] = true;
                }
            }
        }
    }

    // A book's messages have started: a security the day before kept under the short sale price test is under it today, said
    // in a Price Test of the reason Continued - after the day's directory and its spin. One the day started under it already
    // is said nothing more.
    void restrict_kept(std::size_t book) {
        if (book < exchange_state_started_.size() && !exchange_state_started_[book]) {
            exchange_state_started_[book] = true;   // a book whose day started today, which the day's end waits for
            ++exchange_state_starts_;
        }
        if (book >= restricted_kept_.size() || !restricted_kept_[book]) {
            return;
        }
        restricted_kept_[book] = false;
        auto& held = books_[book];
        if (held.restricted()) {
            return;
        }
        held.restricted(true);
        sim::emit_price_test(emit_, 'C', Traded[book]);
    }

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
        bool kept = false;
        for (const auto& traded : Traded) kept = kept || traded == instrument;
        if (!kept) {
            // another engine's: every engine hears every instrument the venue lists, and says on only its own
            return;
        }
        // Its listing's tier and previous close, which its book's price bands' Percentage Parameter is chosen by, and the
        // prices that parameter is chosen and capped by and its bands rounded to, in the book's units (Trade.PriceBandSource OwnTrades).
        static constexpr std::array<std::int64_t, 3> band_high_above{ 30000LL, 30000LL, 30000LL };
        static constexpr std::array<std::int64_t, 3> band_middle_from{ 7500LL, 7500LL, 7500LL };
        static constexpr std::array<std::int64_t, 3> band_low_amount{ 1500LL, 1500LL, 1500LL };
        static constexpr std::array<std::int64_t, 3> band_rounding{ 100LL, 100LL, 100LL };
        for (std::size_t at = 0; at < Traded.size(); ++at) {
            if (Traded[at] == instrument) { books_[at].band_listed(static_cast<std::int64_t>(static_cast<char>(m->luld_tier.get().value()) == '1' ? 1LL : static_cast<char>(m->luld_tier.get().value()) == '2' ? 2LL : 0LL), static_cast<std::int64_t>(m->reference.get().value()), band_high_above[sim::venue_at(Traded[at])], band_middle_from[sim::venue_at(Traded[at])], band_low_amount[sim::venue_at(Traded[at])], band_rounding[sim::venue_at(Traded[at])]); }
        }
        emit_(message.data(), message.size());
    }


private:
    void matched(const matching::Trade& trade, std::size_t book) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        books_[book].band_traded(trade.price);   // a price its book's price bands' reference is the mean of
                  noted(trade);   // what it takes of an order not yet acknowledged
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        // The venue's own number for the match: a book numbers only its own, and the venue counts once
                  // over all its orderbooks, so a number names one match venue-wide.
                  matching::Trade numbered = trade;
                  numbered.match_id = ++matched_;
                  // Each order a cross fills is numbered apart, as the venue declares: the sell side by the
                  // match's number, the buy side, which the trade names its aggressor, by the next.
                  const std::uint64_t aggressor = uncrossed(trade.cross) ? ++matched_ : numbered.match_id;
                  sim::emit_trade(emit_, numbered, Traded[book], aggressor, session(book));
                  remember(numbered, book, aggressor);
    }

    // Each match the engine made today, by the numbers its fills were told under - the match's own and its
    // aggressor's, one number but for a cross fill - its two orders and its book. A match is broken once, by either
    // number, and forgotten then by both; one never broken is kept the day.
    struct Made {
        std::uint64_t aggressor;
        std::uint64_t resting;
        std::size_t   book;
        std::uint64_t match;             // the match's own number
        std::uint64_t aggressor_match;   // its aggressor's: the match's own, but where the venue numbered it apart
    };

    void remember(const matching::Trade& trade, std::size_t book, std::uint64_t aggressor) {
        const Made made{ trade.aggressor_id, trade.resting_id, book, trade.match_id, aggressor };
        made_[trade.match_id] = made;
        made_[aggressor] = made;
    }

    // A match broken, as a supervisor asked by either of its numbers: told with its two orders and both numbers, the
    // book unchanged. A number the engine gave no match - or one already broken - is refused, and nothing is said.
    void broke(std::uint64_t match, char reason) {
        const auto found = made_.find(match);
        if (found == made_.end()) {
            std::printf("BREAK refused: no match %llu\n", static_cast<unsigned long long>(match));
            return;
        }
        const Made made = found->second;
        std::printf("BREAK match=%llu reason=%c\n", static_cast<unsigned long long>(made.match), reason);
        sim::emit_trade_broken(emit_, made.match, made.aggressor, made.resting, reason, Traded[made.book], made.aggressor_match);
        made_.erase(made.match);
        made_.erase(made.aggressor_match);
    }

    std::unordered_map<std::uint64_t, Made> made_;

    // Is a trade a fill of an uncross, whose two orders both waited for it: one of the crosses the day runs, not a
    // trade of continuous trading or of a book trading orders as they arrive (Cross::Extended, Cross::ExtendedLife).
    static bool uncrossed(matching::Cross cross) {
        return cross == matching::Cross::Opening || cross == matching::Cross::Intraday || cross == matching::Cross::Closing;
    }

    // An exchange's own withdrawal, as its supervisor asked: every order a book holds - resting, or held for an auction
    // - that the order, the orderbook and the firm it names each match, none where 0 or blank, canceled and told so,
    // Withdrawn, whatever the phase. One matching nothing says nothing. The books are left as they stand otherwise.
    void withdraw(std::uint64_t order, std::string_view instrument) {
        std::size_t withdrawn = 0;
        for (std::size_t book = 0; book < Traded.size(); ++book) {
            if (!instrument.empty() && Traded[book] != instrument) continue;
            std::vector<std::uint64_t> found;
            books_[book].each([&](const matching::Order& held, char) {
                if ((order == 0 || held.id == order)) found.push_back(held.id);
            });
            for (const std::uint64_t id : found) {
                if (books_[book].on_cancel(id, matching::Elimination::Withdrawn)) ++withdrawn;
            }
        }
        std::printf("WITHDRAW order=%llu instrument=%.*s: %zu withdrawn\n", static_cast<unsigned long long>(order), static_cast<int>(instrument.size()), instrument.data(), withdrawn);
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

    // The market session the day of a book is in, as the Ipc codes it: the value it marks with each phase.
    std::int64_t session(std::size_t book) {
        switch (days_[book].phase()) {
            case matching::Phase::Closed: return 'C';
            case matching::Phase::PreOpen: return 'P';
            case matching::Phase::OpeningLockIn: return 'P';
            case matching::Phase::OpeningLockOut: return 'P';
            case matching::Phase::OpeningLate: return 'P';
            case matching::Phase::Continuous: return 'R';
            case matching::Phase::Halted: return 'R';
            case matching::Phase::Quoting: return 'R';
            case matching::Phase::PreClose: return 'R';
            case matching::Phase::ClosingLockOut: return 'R';
            case matching::Phase::ClosingFreeze: return 'R';
            case matching::Phase::PostMarket: return 'A';
            case matching::Phase::HaltedPreClose: return 'R';
            case matching::Phase::HaltedClosingLockOut: return 'R';
            case matching::Phase::HaltedClosingFreeze: return 'R';
        }
        return 'C';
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
        if (acknowledged_replaced_ == 0) sim::emit_accepted(emit_.to, acknowledged_, Traded[acknowledged_book_], done);
        else sim::emit_replaced(emit_.to, acknowledged_replaced_, acknowledged_, Traded[acknowledged_book_], done, acknowledged_showing_);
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

    // A trade at or below its security's trigger - its declared percent under its reference - puts the security
    // under the short sale price test for the rest of the day, said once (Rule 201 of Regulation SHO): the
    // trade's price times 10000 against its reference times what is left of 10000 hundredths of a percent.
    void tested(std::int64_t price, std::size_t book) {
        static constexpr std::array<std::int64_t, 3> triggers{ 90000000LL, 90000000LL, 90000000LL };
        auto& traded = books_[book];
        if (traded.restricted() || price * 10000 > triggers[sim::venue_at(Traded[book])]) return;
        traded.restricted(true);
                restricted_today_[book] = true;   // kept through the next trading day
        sim::emit_price_test(emit_, 'T', Traded[book]);
    }

    Holding<Stamping>           emit_;
    std::atomic<std::uint64_t>& trades_;
    Books                       books_;
    std::uint64_t               matched_ = 0;   // the last match number it gave, one count over all its books
    Days                        days_;
    sim::IpcEngineServer<Days, OnRefused>  server_;
    // A template, so what it says of an order shown is said only where the venue's orders say so.
    template <typename Held>
    void said(const Held& order, char where, std::uint64_t sequence, std::size_t book) {
        sim::emit_book_order(emit_, order, where, sequence, Traded[book]);
        if (dump_ == nullptr) return;
        int shown = 1;
        if constexpr (requires { order.shown; }) shown = order.shown ? 1 : 0;
        unsigned long long showing = shown ? static_cast<unsigned long long>(order.qty) : 0;
        if (shown) showing = static_cast<unsigned long long>(matching::showing(order));   // a reserve order shows its floor's worth
        std::fprintf(dump_, "%llu,%zu,%c,%c,%lld,%llu,%llu,%d,%llu\n", static_cast<unsigned long long>(sequence), sim::venue_at(Traded[book]), where,
                     order.side == matching::Side::Buy ? 'B' : 'S', static_cast<long long>(order.price),
                     static_cast<unsigned long long>(order.qty), static_cast<unsigned long long>(order.id), shown, showing);
    }

    std::FILE* dump_ = nullptr;   // the file its book is also written to, where its settings name one
    std::vector<bool> restricted_today_ = std::vector<bool>(Traded.size(), false);   // the books put under the short sale price test today
    std::vector<bool> restricted_kept_ = std::vector<bool>(Traded.size(), false);    // the books the day before kept under it, until their messages start
    std::uint32_t exchange_state_date_ = 0;             // the business date the exchange state said as the day started; 0 where it said none
    std::vector<bool> exchange_state_started_ = std::vector<bool>(Traded.size(), false);   // which books' messages have started today
    std::size_t exchange_state_starts_ = 0;             // and how many
    std::vector<bool> exchange_state_ended_;            // which books' system hours have ended today
    std::size_t exchange_state_ends_ = 0;               // and how many
    std::uint32_t said_count_ = 0;                      // what it has said to the exchange state today, and its checksum
    std::uint64_t said_sum_ = sim::exchange_state::basis;
    std::uint32_t taken_count_ = 0;                     // what the exchange state being taken back has said so far, and its checksum
    std::uint64_t taken_sum_ = sim::exchange_state::basis;
};

}