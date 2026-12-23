#pragma once

#include "MatchingEngine.hpp"
#include "TradingPhases.hpp"
#include "protocols/ipc/IpcBus.hpp"

#include <array>
#include <cstddef>
#include <atomic>
#include <cstdint>
#include <cstdio>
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
        void operator()(const matching::Order& order) const { self->raise(Engine::Raising::Rested, matching::Trade{}, order, book); }
    };

    struct OnCanceled {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { self->raise(Engine::Raising::Canceled, matching::Trade{}, order, book); }
    };

    struct OnEliminated {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { self->raise(Engine::Raising::Eliminated, matching::Trade{}, order, book); }
    };

    struct OnAccepted {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { self->raise(Engine::Raising::Accepted, matching::Trade{}, order, book); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted>;

    // The books, one for each instrument the engine trades and in the venue's order, and the
    // routing between them: an order goes to the book of the instrument it names, and a cancel
    // to the book of the instrument its order is for. An order for an instrument the engine
    // does not trade is said so and left alone: the venue has no message for refusing it yet.
    class Books {
    public:
        explicit Books(Engine* self) : books_(made(self, std::make_index_sequence<Traded.size()>{})) {
            for (std::size_t at = 0; at < Traded.size(); ++at) {
                std::size_t venue = 0;   // the venue's place of the book's instrument
                while (venue < sim::instruments.size() && sim::instruments[venue] != Traded[at]) ++venue;
                switch (venue) {
                    case 0: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 1: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 50000000000 }, { -10000000000000, 25000000000 }, { -2000000000000, 10000000000 }, { -500000000000, 5000000000 }, { 500000000000, 10000000000 }, { 2000000000000, 25000000000 }, { 10000000000000, 50000000000 } } }); break;
                    case 2: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 50000000000 }, { -10000000000000, 25000000000 }, { -2000000000000, 10000000000 }, { -500000000000, 5000000000 }, { 500000000000, 10000000000 }, { 2000000000000, 25000000000 }, { 10000000000000, 50000000000 } } }); break;
                    case 3: books_[at].ticked(matching::Ticks{ { { -4611686018250000000, 250000000 } } }); break;
                    case 4: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 500000000 } } }); break;
                    case 5: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 500000000 } } }); break;
                    case 6: books_[at].ticked(matching::Ticks{ { { -4611686018250000000, 250000000 } } }); break;
                    case 7: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 8: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 9: books_[at].ticked(matching::Ticks{ { { -4611686018421875000, 15625000 } } }); break;
                    case 10: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 11: books_[at].ticked(matching::Ticks{ { { -4611686015000000000, 5000000000 } } }); break;
                    case 12: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 13: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 14: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 15: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 16: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 17: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 18: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 19: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 20: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 21: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 22: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 23: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 50000000000 }, { -10000000000000, 25000000000 }, { -2000000000000, 10000000000 }, { -500000000000, 5000000000 }, { 500000000000, 10000000000 }, { 2000000000000, 25000000000 }, { 10000000000000, 50000000000 } } }); break;
                    case 24: books_[at].ticked(matching::Ticks{ { { -4611686000000000000, 25000000000 } } }); break;
                    case 25: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 26: books_[at].ticked(matching::Ticks{ { { -4611686010000000000, 10000000000 } } }); break;
                    case 27: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 28: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 29: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 30: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 31: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 500000000 } } }); break;
                    case 32: books_[at].ticked(matching::Ticks{ { { -4611686018425781250, 3906250 } } }); break;
                    case 33: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 500000000 } } }); break;
                    case 34: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 500000000 } } }); break;
                    case 35: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 36: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    case 37: books_[at].ticked(matching::Ticks{ { { -4611686018000000000, 1000000000 } } }); break;
                    default: break;
                }
            }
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

        // The algorithm an instrument's book allocates by, where the engine trades it.
        void allocate(std::int32_t instrument, const matching::Allocation& allocation) {
            if (Book* book = find(instrument)) book->allocate(allocation);
        }

    private:
        // A book for each instrument, each callback knowing which book it is.
        template <std::size_t... At>
        static std::array<Book, sizeof...(At)> made(Engine* self, std::index_sequence<At...>) {
            return { Book(OnTrade{ self, At }, OnRested{ self, At }, OnCanceled{ self, At }, OnEliminated{ self, At }, OnAccepted{ self, At })... };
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
                  // why a phase of matching refused it, as its chart says
                  void operator()(const matching::Order& order, matching::Reason reason) const {
                      switch (reason) {
                          case matching::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick, Traded[book]); return;
                      }
                  }
    };

    struct OnAnnounced {
        Engine* self;
        std::size_t book;
        // A group's change is announced once, by the first of its books the engine trades.
        static constexpr bool announces(std::size_t book) {
            for (std::size_t at = 0; at < book; ++at) {
                if (sim::group_of(Traded[at]) == sim::group_of(Traded[book])) {
                    return false;
                }
            }
            return true;
        }
        void operator()(matching::Announcement announcement) const { if (!announces(book)) { return; } if (self->days_.held(announcement, book)) { return; } sim::emit_announced(self->emit_, announcement, Traded[book], sim::group_of(Traded[book]), self->days_.ends(announcement)); }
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

        // An order or a cancel that names no instrument - a test's - is for the venue's first.
        void on_new_order(const matching::Order& order) { days_[0].on_new_order(order); }
        bool on_cancel(std::uint64_t id) { return days_[0].on_cancel(id); }

        bool preopen() { bool moved = false; for (auto& day : days_) moved = day.preopen() || moved; return moved; }
        bool pause() { bool moved = false; for (auto& day : days_) moved = day.pause() || moved; return moved; }
        bool nocancel() { bool moved = false; for (auto& day : days_) moved = day.nocancel() || moved; return moved; }
        bool open() { bool moved = false; for (auto& day : days_) moved = day.open() || moved; return moved; }
        bool closenotfinal() { bool moved = false; for (auto& day : days_) moved = day.closenotfinal() || moved; return moved; }
        bool close() { bool moved = false; for (auto& day : days_) moved = day.close() || moved; return moved; }
        void indicate() { for (auto& day : days_) day.indicate(); }
        // A change asked of one security group, made in the days of its books alone: false where the engine trades none of them.
        // Whether it ends its market segment's event is held while it is made, for what it announces last to say.
        bool grouped(std::string_view group, PhaseChange change, bool ends) {
            ending_ = ends;
            bool held = false;
            for (std::size_t at = 0; at < days_.size(); ++at) {
                if (sim::group_of(Traded[at]) != group) {
                    continue;
                }
                held = true;
                change_phase(days_[at], change);
            }
            ending_ = false;
            staged_owed_ = staged_owed_ || (ends && held);   // its segment's event ended in these books: what is held is owed once the change is done
            return held;
        }

        // Does an announcement end its market segment's event: the last a change announces, as the day's chart makes it,
        // of a change the day says ends the event.
        bool ends(matching::Announcement announcement) const { return ending_ && (announcement == matching::Announcement::PreOpen || announcement == matching::Announcement::Pause || announcement == matching::Announcement::NoCancel || announcement == matching::Announcement::Open || announcement == matching::Announcement::CloseNotFinal || announcement == matching::Announcement::Close); }

        // The security groups whose market segment announces a change of several groups in stages (ChangesAnnounced InStages).
        static constexpr std::array<std::string_view, 37> in_stages_{ { "ES", "EW", "EO", "JE", "SS", "ZQ", "YB", "LO", "T1", "BR", "0O", "F0", "SCVX0", "0B", "NQ", "YM", "UC", "CB", "AW", "HW", "PF", "HE", "S5", "G1", "SO", "OG", "PW", "NG", "CL", "PT", "MR", "ZT", "6S", "6L", "01", "0E", "VK" } };

        // Does an announcement wait for its market segment's event to end: what settles a change of a group announced in
        // stages, held in the order made, so every group's first announcement goes out before any group's last.
        bool held(matching::Announcement announcement, std::size_t book) {
            bool staged = false;
            for (const std::string_view group : in_stages_) {
                staged = staged || group == sim::group_of(Traded[book]);
            }
            if (!staged || !(announcement == matching::Announcement::PreOpen || announcement == matching::Announcement::Pause || announcement == matching::Announcement::NoCancel || announcement == matching::Announcement::Open || announcement == matching::Announcement::CloseNotFinal || announcement == matching::Announcement::Close)) {
                return false;
            }
            if (staging_ == staged_.size()) {
                std::printf("STAGED: more held than the engine has books; announced as made\n");
                return false;
            }
            staged_[staging_++] = Staged{ announcement, book };
            return true;
        }

        // Once the engine is done with the change ending its market segment's event, every announcement held, in the order
        // made, the last ending the event.
        void release_staged(Emit& emit) {
            if (!staged_owed_) {
                return;
            }
            staged_owed_ = false;
            for (std::size_t at = 0; at < staging_; ++at) {
                sim::emit_announced(emit, staged_[at].announcement, Traded[staged_[at].book], sim::group_of(Traded[staged_[at].book]), at + 1 == staging_);
            }
            staging_ = 0;
        }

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
                  bool                           ending_ = false;   // does the change being made end its market segment's event
                  struct Staged { matching::Announcement announcement; std::size_t book; };   // an announcement held, and the book that made it
                  std::array<Staged, Traded.size()> staged_{};   // what settles each group's change, held until its segment's event ends
                  std::size_t                    staging_ = 0;   // how many are held
                  bool                           staged_owed_ = false;   // has the change ending the segment's event been made here, what is held owed
    };

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          books_(this),
          days_(this, books_),
          server_(days_, OnRefused{ this, 0 }) { for (std::size_t at = 0; at < Traded.size(); ++at) days_[at].reference(sim::reference_of(Traded[at]));  books_.allocate(10252, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* ESZ6 */  books_.allocate(42301262, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* ESZ6 C7600 */  books_.allocate(42907120, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* EX3Z6 C7600 */  books_.allocate(543860, matching::Allocation{ .algorithm = matching::Algorithm::threshold_pro_rata_with_lmm, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true, .lmms = { { 1, 10 } } }); /* SR3Z6 C9600 */  books_.allocate(254052, matching::Allocation{ .algorithm = matching::Algorithm::allocation, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* SR3Z6 */  books_.allocate(141642, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* ZQZ6 */  books_.allocate(29807, matching::Allocation{ .algorithm = matching::Algorithm::fifo_with_lmm, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true, .lmms = { { 1, 10 } } }); /* SR3:AB 01Y Z6 */  books_.allocate(42131282, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* GBUZ6 C13000 */  books_.allocate(67529, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* LOZ6 C10950 */  books_.allocate(42654683, matching::Allocation{ .algorithm = matching::Algorithm::threshold_pro_rata_with_lmm, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true, .lmms = { { 1, 10 } } }); /* OTNZ6 C1077 */  books_.allocate(42162170, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* FEPOZ6 */  books_.allocate(42196214, matching::Allocation{ .algorithm = matching::Algorithm::threshold_pro_rata, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* OZLZ6 C6600 */  books_.allocate(42709584, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* GFF7 C3400 */  books_.allocate(42000874, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* SCVX0Z6 */  books_.allocate(7525, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* ASRZ26 */  books_.allocate(261401, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* NQZ6 */  books_.allocate(42004778, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* YMZ6 */  books_.allocate(705041, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* CPVZ6 */  books_.allocate(42211895, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* CBZ6 */  books_.allocate(42032528, matching::Allocation{ .algorithm = matching::Algorithm::threshold_pro_rata_with_lmm, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true, .lmms = { { 1, 10 } } }); /* AWZ6 */  books_.allocate(42006429, matching::Allocation{ .algorithm = matching::Algorithm::fifo_with_lmm, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true, .lmms = { { 1, 10 } } }); /* G4J7 */  books_.allocate(42033481, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* PRKZ6 */  books_.allocate(42031480, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* HEZ6 */  books_.allocate(42845996, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* SMEZ6 C7260 */  books_.allocate(42010426, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* 1OZZ6 */  books_.allocate(42812432, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* SOZ6 C7325 */  books_.allocate(42153518, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* OGZ6 C3785 */  books_.allocate(42141409, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* HZ5Z601 */  books_.allocate(16141, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* NNEZ26 */  books_.allocate(447685, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* CLZ6 */  books_.allocate(641009, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* NLSZ6 */  books_.allocate(42003813, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* MGEZ6 */  books_.allocate(42413280, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* ZTZ6 */  books_.allocate(37056, matching::Allocation{ .algorithm = matching::Algorithm::pro_rata, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* 6SH7-6SZ6 */  books_.allocate(255498, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* 6LZ6 */  books_.allocate(42009092, matching::Allocation{ .algorithm = matching::Algorithm::configurable, .pro_rata_minimum = 2, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 40, .leveling = false, .top = true }); /* ZYSIZ6 */  books_.allocate(42002633, matching::Allocation{ .algorithm = matching::Algorithm::fifo, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true }); /* 0EOZ6 */  books_.allocate(42369840, matching::Allocation{ .algorithm = matching::Algorithm::fifo_with_top_order_and_lmm, .pro_rata_minimum = 1, .top_minimum = 1, .top_maximum = 0, .top_percentage = 100, .fifo_percentage = 100, .leveling = false, .top = true, .lmms = { { 1, 10 } } }); /* ECUNEZ6 C0440 */ }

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
        return inbound.read([this](std::string_view message) { begun_ = sim::send_time_nanos(); server_.on_message(message); settled(); days_.release_staged(emit_); });
    }

    // A book, for a test that puts an order in without going through a link: the venue's first
    // where it names none.
    Book& book(std::size_t at = 0) { return books_[at]; }

    // The trading day, for a test that walks it by hand.
    Days& day() { return days_; }

private:
    void matched(const matching::Trade& trade, std::size_t book) {
        trades_.fetch_add(1, std::memory_order_relaxed);
        std::printf("TRADE aggressor=%llu resting=%llu px=%lld qty=%llu\n",
                    (unsigned long long)trade.aggressor_id, (unsigned long long)trade.resting_id,
                    (long long)trade.price, (unsigned long long)trade.qty);
        // The venue's own number for the fill: a book numbers only its own, so the engine numbers
        // across its books, in a range of its own - its market segment in the high bits - so no two
        // engines give one number.
        matching::Trade numbered = trade;
        numbered.execution = ++executions_;
        // And its match event: MDTradeEntryID is "unique across all iLink sessions and market
        // segments per trading week", and a book numbers only its own events, so the engine
        // numbers them across its books in its segment's range. One aggression's fills come
        // together, so a fill of another book, or of another of its book's events, begins one.
        if (book != evented_book_ || trade.event != evented_) {
            ++events_;
            evented_book_ = book;
            evented_ = trade.event;
        }
        numbered.event = events_;
        raise(Raising::Trade, numbered, matching::Order{}, book);
    }

    // Cme publishes all one message makes - its fills, the book as they leave it, the order
    // joining the book - as one MDP 3.0 event, timed when the engine began on the message
    // (TransactTime, the "Start of event processing time"). So each event the engine raises
    // carries that time, and is held until what follows says whether it was the message's
    // last: another event says it was not, and the message done with that it was.
    enum class Raising { Trade, Rested, Canceled, Eliminated, Accepted };

    void raise(Raising kind, const matching::Trade& trade, const matching::Order& order, std::size_t book) {
        if (holding_) release(false);
        held_kind_ = kind;
        held_trade_ = trade;
        held_order_ = order;
        held_book_ = book;
        holding_ = true;
    }

    void release(bool ends) {
        holding_ = false;
        if (held_kind_ == Raising::Trade) sim::emit_trade(emit_, held_trade_, Traded[held_book_], begun_, ends);
        else if (held_kind_ == Raising::Rested) sim::emit_rested(emit_, held_order_, Traded[held_book_], begun_, ends);
        else if (held_kind_ == Raising::Eliminated) sim::emit_eliminated(emit_, held_order_, Traded[held_book_], begun_, ends);
        else if (held_kind_ == Raising::Accepted) sim::emit_accepted(emit_, held_order_, Traded[held_book_]);
        else sim::emit_canceled(emit_, held_order_, Traded[held_book_], begun_, ends);
    }

    void settled() {
        if (holding_) release(true);
    }

    Emit                        emit_;
    std::atomic<std::uint64_t>& trades_;
    Books                       books_;
    std::uint64_t               executions_ = sim::executions_from(Traded[0]);   // the last number it gave a fill
    std::uint64_t               events_ = sim::events_from(Traded[0]);           // the last match event it numbered
    std::size_t                 evented_book_ = Traded.size();                   // the book and book event of it
    std::uint64_t               evented_ = 0;
    std::int64_t                begun_ = 0;                                      // when the engine began on the message it was sent
    Raising                     held_kind_ = Raising::Trade;                     // the event not yet known to end its message's or not
    matching::Trade             held_trade_{};
    matching::Order             held_order_{};
    std::size_t                 held_book_ = 0;
    bool                        holding_ = false;
    Days                        days_;
    sim::IpcEngineServer<Days, OnRefused>  server_;
};

}