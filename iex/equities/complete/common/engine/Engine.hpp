#pragma once

#include "MatchingEngine.hpp"
#include "iexlisted/TradingPhases.hpp"
#include "noniexlisted/TradingPhases.hpp"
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
        void operator()(const matching::Order& order) const { sim::emit_rested(self->emit_, order, Traded[book], self->session(book)); }
    };

    struct OnCanceled {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_canceled(self->emit_, order, Traded[book], self->session(book)); }
    };

    struct OnEliminated {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_eliminated(self->emit_, order, Traded[book], self->session(book)); }
    };

    struct OnAccepted {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order) const { sim::emit_accepted(self->emit_, order, Traded[book]); }
    };

    struct OnReplaced {
        Engine*     self;
        std::size_t book;
        void operator()(std::uint64_t replaced, const matching::Order& order) const { sim::emit_replaced(self->emit_, replaced, order, Traded[book], self->session(book)); }
    };

    struct OnReduced {
        Engine*     self;
        std::size_t book;
        void operator()(const matching::Order& order, std::uint64_t taken) const { sim::emit_reduced(self->emit_, order, taken, Traded[book], self->session(book)); }
    };

    using Book = matching::MatchingEngine<OnTrade, OnRested, OnCanceled, OnEliminated, OnAccepted, OnReplaced, OnReduced>;

    // The books, one for each instrument the engine trades and in the venue's order, and the
    // routing between them: an order goes to the book of the instrument it names, and a cancel
    // to the book of the instrument its order is for. An order for an instrument the engine
    // does not trade is said so and left alone: the venue has no message for refusing it yet.
    class Books {
    public:
        explicit Books(Engine* self) : books_(made(self, std::make_index_sequence<Traded.size()>{})) {
            books_[0].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } });
            books_[1].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } });
            books_[2].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } });
            books_[3].ticked(matching::Ticks{ { { 0, 1 }, { 10000, 100 } } });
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
                  void cancel(std::uint64_t id, std::string_view instrument) const { sim::emit_cancel_refused(self->emit_, id, instrument); }
                  void cancel(std::uint64_t id) const { sim::emit_cancel_refused(self->emit_, id, Traded[book]); }
                  // why a phase of matching::iexlisted refused it, as its chart says
                  void operator()(const matching::Order& order, matching::iexlisted::Reason reason) const {
                      switch (reason) {
                          case matching::iexlisted::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick, Traded[book]); return;
                          case matching::iexlisted::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime, Traded[book]); return;
                          case matching::iexlisted::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type, Traded[book]); return;
                          case matching::iexlisted::Reason::Phase: sim::emit_refused(self->emit_, order, sim::Refusal::Phase, Traded[book]); return;
                          case matching::iexlisted::Reason::Halt: sim::emit_refused(self->emit_, order, sim::Refusal::Halt, Traded[book]); return;
                      }
                  }
                  // why a phase of matching::noniexlisted refused it, as its chart says
                  void operator()(const matching::Order& order, matching::noniexlisted::Reason reason) const {
                      switch (reason) {
                          case matching::noniexlisted::Reason::Tick: sim::emit_refused(self->emit_, order, sim::Refusal::Tick, Traded[book]); return;
                          case matching::noniexlisted::Reason::Lifetime: sim::emit_refused(self->emit_, order, sim::Refusal::Lifetime, Traded[book]); return;
                          case matching::noniexlisted::Reason::Cross: sim::emit_refused(self->emit_, order, sim::Refusal::Cross, Traded[book]); return;
                          case matching::noniexlisted::Reason::Type: sim::emit_refused(self->emit_, order, sim::Refusal::Type, Traded[book]); return;
                          case matching::noniexlisted::Reason::Halt: sim::emit_refused(self->emit_, order, sim::Refusal::Halt, Traded[book]); return;
                      }
                  }
    };

    struct OnAnnounced {
        Engine* self;
        std::size_t book;
        // Each board announces in an Announcement of its own.
        template <typename Announcement>
        void operator()(Announcement announcement) const { sim::emit_announced(self->emit_, announcement, self->server_.phase_reason(), Traded[book]); if constexpr (requires { decltype(announcement)::StartOfMessages; }) { if (announcement == decltype(announcement)::StartOfMessages) { self->restrict_kept(book); } } if constexpr (requires { decltype(announcement)::EndOfSystemHours; }) { if (announcement == decltype(announcement)::EndOfSystemHours) { self->keep_restrictions(book); } } }
    };

    struct OnCrossed {
        Engine* self;
        std::size_t book;
        void operator()(matching::Cross cross, const matching::Indicative& at, std::uint64_t match) const { sim::emit_crossed(self->emit_, cross, at, match == 0 ? 0 : ++self->matched_, Traded[book]); }
    };
    struct OnIndicated {
        Engine* self;
        std::size_t book;
        void operator()(matching::Cross cross, const matching::Indicative& at) const { sim::emit_indicated(self->emit_, cross, at, self->books_[book].collar_reference(), self->books_[book].collar_lower(), self->books_[book].collar_upper(), self->books_[book].collar_extension(), Traded[book]); }
    };
    using IexListedDay = matching::iexlisted::TradingPhases<Book, OnRefused, OnAnnounced, OnCrossed, OnIndicated>;
    using NonIexListedDay = matching::noniexlisted::TradingPhases<Book, OnRefused, OnAnnounced, OnCrossed, OnIndicated>;

    // A day for each book, of the board its instrument is listed on, in the venue's order: an order
    // goes to the day of the instrument it names, and each change of phase is made in every day of
    // the board it is asked of. Each day is handed its instrument's reference, where its board's
    // chart keeps prices.
    class Days {
    public:
        Days(Engine* self, Books& books)
            : iexlisted_{ {
                    IexListedDay(books[0], OnRefused{ self, 0 }, OnAnnounced{ self, 0 }, OnCrossed{ self, 0 }, OnIndicated{ self, 0 }),
                    IexListedDay(books[1], OnRefused{ self, 1 }, OnAnnounced{ self, 1 }, OnCrossed{ self, 1 }, OnIndicated{ self, 1 }),
                    IexListedDay(books[3], OnRefused{ self, 3 }, OnAnnounced{ self, 3 }, OnCrossed{ self, 3 }, OnIndicated{ self, 3 }) } },
              noniexlisted_{ {
                    NonIexListedDay(books[2], OnRefused{ self, 2 }, OnAnnounced{ self, 2 }, OnCrossed{ self, 2 }, OnIndicated{ self, 2 }) } } {
            iexlisted_[0].reference(sim::reference_of(Traded[0]));
            iexlisted_[1].reference(sim::reference_of(Traded[1]));
            iexlisted_[2].reference(sim::reference_of(Traded[3]));
            noniexlisted_[0].reference(sim::reference_of(Traded[2]));
        }

        void on_new_order(const matching::Order& order, std::string_view instrument) {
            if (!with(find(instrument), [&](auto& day) { day.on_new_order(order); return true; }))
                std::printf("UNTRADED instrument: order %llu left alone\n", (unsigned long long)order.id);
        }

        bool on_cancel(std::uint64_t id, std::string_view instrument) {
            return with(find(instrument), [&](auto& day) { return day.on_cancel(id); });
        }

        // A replace, to the day of the instrument it names: the replacement, and the order it replaces.
        void on_replace(const matching::Order& order, std::uint64_t replaced, std::string_view instrument) {
            if (!with(find(instrument), [&](auto& day) { day.on_replace(order, replaced); return true; }))
                std::printf("UNTRADED instrument: replace of order %llu left alone\n", (unsigned long long)replaced);
        }

        // An order or a cancel that names no instrument - a test's - is for the venue's first.
        void on_new_order(const matching::Order& order) { with(0, [&](auto& day) { day.on_new_order(order); return true; }); }
        bool on_cancel(std::uint64_t id) { return with(0, [&](auto& day) { return day.on_cancel(id); }); }

        bool preopen(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.preopen() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.preopen() || moved; break;
                case Board::Every:   // every board's, book by book in the venue's order
                    moved = iexlisted_[0].preopen() || moved;
                    moved = iexlisted_[1].preopen() || moved;
                    moved = noniexlisted_[0].preopen() || moved;
                    moved = iexlisted_[2].preopen() || moved;
                    break;
                default: break;
            }
            return moved;
        }

        bool preopen(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.preopen(); }) { return day.preopen(); } else { return false; } });
        }

        bool openinglockin(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.openinglockin() || moved; break;
                default: break;
            }
            return moved;
        }

        bool openinglockin(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.openinglockin(); }) { return day.openinglockin(); } else { return false; } });
        }

        bool open(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.open() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.open() || moved; break;
                default: break;
            }
            return moved;
        }

        bool open(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.open(); }) { return day.open(); } else { return false; } });
        }

        bool halt(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.halt() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.halt() || moved; break;
                default: break;
            }
            return moved;
        }

        bool halt(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.halt(); }) { return day.halt(); } else { return false; } });
        }

        bool openinglockout(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.openinglockout() || moved; break;
                default: break;
            }
            return moved;
        }

        bool openinglockout(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.openinglockout(); }) { return day.openinglockout(); } else { return false; } });
        }

        bool operationalhalt(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.operationalhalt() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.operationalhalt() || moved; break;
                default: break;
            }
            return moved;
        }

        bool operationalhalt(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.operationalhalt(); }) { return day.operationalhalt(); } else { return false; } });
        }

        bool preclose(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.preclose() || moved; break;
                default: break;
            }
            return moved;
        }

        bool preclose(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.preclose(); }) { return day.preclose(); } else { return false; } });
        }

        bool operationalresume(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.operationalresume() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.operationalresume() || moved; break;
                default: break;
            }
            return moved;
        }

        bool operationalresume(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.operationalresume(); }) { return day.operationalresume(); } else { return false; } });
        }

        bool accept(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.accept() || moved; break;
                default: break;
            }
            return moved;
        }

        bool accept(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.accept(); }) { return day.accept(); } else { return false; } });
        }

        bool resume(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.resume() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.resume() || moved; break;
                default: break;
            }
            return moved;
        }

        bool resume(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.resume(); }) { return day.resume(); } else { return false; } });
        }

        bool close(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.close() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.close() || moved; break;
                default: break;
            }
            return moved;
        }

        bool close(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.close(); }) { return day.close(); } else { return false; } });
        }

        bool end(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.end() || moved; break;
                case Board::NonIexListed: for (auto& day : noniexlisted_) moved = day.end() || moved; break;
                case Board::Every:   // every board's, book by book in the venue's order
                    moved = iexlisted_[0].end() || moved;
                    moved = iexlisted_[1].end() || moved;
                    moved = noniexlisted_[0].end() || moved;
                    moved = iexlisted_[2].end() || moved;
                    break;
                default: break;
            }
            return moved;
        }

        bool end(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.end(); }) { return day.end(); } else { return false; } });
        }

        bool closinglockout(Board board) {
            bool moved = false;
            switch (board) {
                case Board::IexListed: for (auto& day : iexlisted_) moved = day.closinglockout() || moved; break;
                default: break;
            }
            return moved;
        }

        bool closinglockout(Board board, std::string_view instrument) {
            const std::size_t book = find(instrument);
            return book < Traded.size() && board_of_book_[book] == board && with(book, [](auto& day) { if constexpr (requires { day.closinglockout(); }) { return day.closinglockout(); } else { return false; } });
        }

        void indicate() {
            for (auto& day : iexlisted_) day.indicate();
            for (auto& day : noniexlisted_) day.indicate();
        }

        void at(std::int64_t now) {
            for (auto& day : iexlisted_) day.at(now);
            for (auto& day : noniexlisted_) day.at(now);
        }

        void clock(std::int64_t now) {
            for (auto& day : iexlisted_) day.clock(now);
            for (auto& day : noniexlisted_) day.clock(now);
        }

        auto& board_iexlisted() { return iexlisted_; }

        // The market session the day of a book is in, as the Ipc codes it: the value its board's chart marks with each phase.
        std::int64_t session(std::size_t book) const {
            switch (book) {
                case 0: switch (iexlisted_[0].phase()) { case matching::iexlisted::Phase::Closed: return 'C'; case matching::iexlisted::Phase::PreMarket: return 'P'; case matching::iexlisted::Phase::OpeningLockIn: return 'P'; case matching::iexlisted::Phase::OpeningLockOut: return 'P'; case matching::iexlisted::Phase::Continuous: return 'R'; case matching::iexlisted::Phase::OperationallyHalted: return 'H'; case matching::iexlisted::Phase::Halted: return 'H'; case matching::iexlisted::Phase::HaltAccepting: return 'H'; case matching::iexlisted::Phase::PreOpenHalted: return 'X'; case matching::iexlisted::Phase::ClosingHalted: return 'H'; case matching::iexlisted::Phase::ClosingHaltAccepting: return 'H'; case matching::iexlisted::Phase::PostMarketHalted: return 'X'; case matching::iexlisted::Phase::Paused: return 'H'; case matching::iexlisted::Phase::ClosingAuction: return 'R'; case matching::iexlisted::Phase::ClosingLockOut: return 'R'; case matching::iexlisted::Phase::PostMarket: return 'A'; } break;
                case 1: switch (iexlisted_[1].phase()) { case matching::iexlisted::Phase::Closed: return 'C'; case matching::iexlisted::Phase::PreMarket: return 'P'; case matching::iexlisted::Phase::OpeningLockIn: return 'P'; case matching::iexlisted::Phase::OpeningLockOut: return 'P'; case matching::iexlisted::Phase::Continuous: return 'R'; case matching::iexlisted::Phase::OperationallyHalted: return 'H'; case matching::iexlisted::Phase::Halted: return 'H'; case matching::iexlisted::Phase::HaltAccepting: return 'H'; case matching::iexlisted::Phase::PreOpenHalted: return 'X'; case matching::iexlisted::Phase::ClosingHalted: return 'H'; case matching::iexlisted::Phase::ClosingHaltAccepting: return 'H'; case matching::iexlisted::Phase::PostMarketHalted: return 'X'; case matching::iexlisted::Phase::Paused: return 'H'; case matching::iexlisted::Phase::ClosingAuction: return 'R'; case matching::iexlisted::Phase::ClosingLockOut: return 'R'; case matching::iexlisted::Phase::PostMarket: return 'A'; } break;
                case 2: switch (noniexlisted_[0].phase()) { case matching::noniexlisted::Phase::Closed: return 'C'; case matching::noniexlisted::Phase::PreMarket: return 'P'; case matching::noniexlisted::Phase::Continuous: return 'R'; case matching::noniexlisted::Phase::OperationallyHalted: return 'H'; case matching::noniexlisted::Phase::Halted: return 'H'; case matching::noniexlisted::Phase::PreOpenHalted: return 'X'; case matching::noniexlisted::Phase::OpeningDeferred: return 'H'; case matching::noniexlisted::Phase::PostMarketHalted: return 'X'; case matching::noniexlisted::Phase::PostMarket: return 'A'; } break;
                case 3: switch (iexlisted_[2].phase()) { case matching::iexlisted::Phase::Closed: return 'C'; case matching::iexlisted::Phase::PreMarket: return 'P'; case matching::iexlisted::Phase::OpeningLockIn: return 'P'; case matching::iexlisted::Phase::OpeningLockOut: return 'P'; case matching::iexlisted::Phase::Continuous: return 'R'; case matching::iexlisted::Phase::OperationallyHalted: return 'H'; case matching::iexlisted::Phase::Halted: return 'H'; case matching::iexlisted::Phase::HaltAccepting: return 'H'; case matching::iexlisted::Phase::PreOpenHalted: return 'X'; case matching::iexlisted::Phase::ClosingHalted: return 'H'; case matching::iexlisted::Phase::ClosingHaltAccepting: return 'H'; case matching::iexlisted::Phase::PostMarketHalted: return 'X'; case matching::iexlisted::Phase::Paused: return 'H'; case matching::iexlisted::Phase::ClosingAuction: return 'R'; case matching::iexlisted::Phase::ClosingLockOut: return 'R'; case matching::iexlisted::Phase::PostMarket: return 'A'; } break;
                default: break;
            }
            return 'C';
        }

    private:
        // The day of a book, by its place in the venue's order, handed to `act`: false where the
        // engine keeps no such book.
        template <typename Act>
        bool with(std::size_t book, Act act) {
            switch (book) {
                case 0: return act(iexlisted_[0]);
                case 1: return act(iexlisted_[1]);
                case 2: return act(noniexlisted_[0]);
                case 3: return act(iexlisted_[2]);
                default: return false;
            }
        }

        static std::size_t find(std::string_view instrument) {
            for (std::size_t at = 0; at < Traded.size(); ++at)
                if (Traded[at] == instrument) return at;
            return Traded.size();
        }

        // The board each book is listed on, by its place in the venue's order: a change of one book's day is of it.
        static constexpr std::array<Board, Traded.size()> board_of_book_{ { Board::IexListed, Board::IexListed, Board::NonIexListed, Board::IexListed } };

        std::array<IexListedDay, 3>    iexlisted_;
        std::array<NonIexListedDay, 1> noniexlisted_;
    };

public:
    Engine(Emit emit, std::atomic<std::uint64_t>& trades)
        : emit_(std::move(emit)),
          trades_(trades),
          books_(this),
          days_(this, books_),
          server_(days_, OnRefused{ this, 0 }) {}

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
        return inbound.read([this](std::string_view message) { emit_.begin(); emit_.time = sim::time_of(message); server_.on_message(message); listed(message); if (server_.book_asked()) told(server_.book_sequence()); if (const auto asked = server_.break_asked()) broke(asked->first, asked->second); if (std::string taken = server_.exchange_state_taken(); !taken.empty()) { took_exchange_state(taken); } emit_.ended(); });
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
        for (std::size_t at = 0; at < Traded.size(); ++at) books_[at].limit_state_length(static_cast<std::int64_t>(c.price_band_limit_state_seconds) * 1000000000LL);   // and how long a Limit State lasts before trading is paused
        for (auto& day : days_.board_iexlisted()) { day.timer_extension(static_cast<std::int64_t>(c.rules_iexlisted_extension_seconds) * 1000000000LL, c.rules_iexlisted_extension_within); day.timer_indication(static_cast<std::int64_t>(c.rules_iexlisted_indication_seconds) * 1000000000LL, c.rules_iexlisted_indication_within); day.timer_attempt(static_cast<std::int64_t>(c.rules_iexlisted_attempt_seconds) * 1000000000LL, c.rules_iexlisted_attempt_within); }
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
        for (std::size_t book = 0; book < 4; ++book) books_[book].each([&](const matching::Order& order, char where) { said(order, where, sequence, book); ++orders; });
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
            exchange_state_ended_.assign(4, false);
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
        for (std::size_t at = 0; at < 4; ++at) {
            if (Traded[at] == instrument) {
                return at;
            }
        }
        return 4;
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
            std::printf("INSTRUMENT %.*s is none this engine trades: not said on\n", static_cast<int>(instrument.size()), instrument.data());
            return;
        }
        // Its listing's tier and previous close, which its book's price bands' Percentage Parameter is chosen by, and the
        // prices that parameter is chosen and capped by and its bands rounded to, in the book's units (Trade.PriceBandSource OwnTrades).
        static constexpr std::array<std::int64_t, 4> band_high_above{ 30000LL, 30000LL, 0LL, 30000LL };
        static constexpr std::array<std::int64_t, 4> band_middle_from{ 7500LL, 7500LL, 0LL, 7500LL };
        static constexpr std::array<std::int64_t, 4> band_low_amount{ 1500LL, 1500LL, 0LL, 1500LL };
        static constexpr std::array<std::int64_t, 4> band_rounding{ 100LL, 100LL, 0LL, 100LL };
        for (std::size_t at = 0; at < Traded.size(); ++at) {
            if (Traded[at] == instrument) { books_[at].band_listed(static_cast<std::int64_t>(m->luld_tier.get().value_or(static_cast<std::remove_cvref_t<decltype(m->luld_tier.get())>::value_type>(255))), static_cast<std::int64_t>(m->reference.get().value_or(0)), band_high_above[at], band_middle_from[at], band_low_amount[at], band_rounding[at]); }
        }
        // And the amounts its pause collar is measured by (Uncross.PauseCollar TriggeringBand).
        static constexpr std::array<std::int64_t, 4> collar_low_at_or_below{ 30000LL, 30000LL, 0LL, 30000LL };
        static constexpr std::array<std::int64_t, 4> collar_low_amount{ 1500LL, 1500LL, 0LL, 1500LL };
        static constexpr std::array<std::int64_t, 4> collar_move_amount{ 5000LL, 5000LL, 0LL, 5000LL };
        for (std::size_t at = 0; at < Traded.size(); ++at) {
            if (Traded[at] == instrument) { books_[at].collar_listed(collar_low_at_or_below[at], collar_low_amount[at], collar_move_amount[at]); }
        }
        emit_(message.data(), message.size());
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
                  sim::emit_trade(emit_, numbered, Traded[book], session(book));
                  remember(numbered, book);
    }

    // Each match the engine made today, by the number its fills were told under: its two orders and
    // its book. A match is broken once, and forgotten then; one never broken is kept the day.
    struct Made {
        std::uint64_t aggressor;
        std::uint64_t resting;
        std::size_t   book;
        matching::Trade trade;            // the trade itself, said again as it is broken
        std::int64_t    session;          // the market session it was made in
    };

    void remember(const matching::Trade& trade, std::size_t book) {
        made_[trade.match_id] = Made{ trade.aggressor_id, trade.resting_id, book, trade, session(book) };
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
        sim::emit_trade_broken(emit_, match, found->second.aggressor, found->second.resting, reason, found->second.trade, found->second.session, Traded[found->second.book]);
        made_.erase(found);
    }

    std::unordered_map<std::uint64_t, Made> made_;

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
                    if (time != 0) began = time;   // the time its sequencer put the message answered in order
            for (std::size_t at = 0; at < ends.size(); from = ends[at++]) {
                        if (time != 0) sim::stamp_time(held.data() + from, ends[at] - from, time);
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
                std::int64_t             time = 0;   // when the message being answered was put in order; 0 for none
    };

    // The market session the day of a book is in, as the Ipc codes it: its board's day's.
    std::int64_t session(std::size_t book) const { return days_.session(book); }

    // A trade at or below its security's trigger - its declared percent under its reference - puts the security
    // under the short sale price test for the rest of the day, said once (Rule 201 of Regulation SHO): the
    // trade's price times 10000 against its reference times what is left of 10000 hundredths of a percent.
    void tested(std::int64_t price, std::size_t book) {
        static constexpr std::array<std::int64_t, 4> triggers{ 900000000LL, 90000000LL, 0LL, 9000000000LL };
        auto& traded = books_[book];
        if (traded.restricted() || !traded.price_testing() || price * 10000 > triggers[book]) return;
        traded.restricted(true);
                restricted_today_[book] = true;   // kept through the next trading day
        sim::emit_price_test(emit_, 'T', Traded[book]);
    }

    Evented                     emit_;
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
        std::fprintf(dump_, "%llu,%zu,%c,%c,%lld,%llu,%llu,%d,%llu\n", static_cast<unsigned long long>(sequence), book, where,
                     order.side == matching::Side::Buy ? 'B' : 'S', static_cast<long long>(order.price),
                     static_cast<unsigned long long>(order.qty), static_cast<unsigned long long>(order.id), shown, showing);
    }

    std::FILE* dump_ = nullptr;   // the file its book is also written to, where its settings name one
    std::vector<bool> restricted_today_ = std::vector<bool>(4, false);   // the books put under the short sale price test today
    std::vector<bool> restricted_kept_ = std::vector<bool>(4, false);    // the books the day before kept under it, until their messages start
    std::uint32_t exchange_state_date_ = 0;             // the business date the exchange state said as the day started; 0 where it said none
    std::vector<bool> exchange_state_started_ = std::vector<bool>(4, false);   // which books' messages have started today
    std::size_t exchange_state_starts_ = 0;             // and how many
    std::vector<bool> exchange_state_ended_;            // which books' system hours have ended today
    std::size_t exchange_state_ends_ = 0;               // and how many
    std::uint32_t said_count_ = 0;                      // what it has said to the exchange state today, and its checksum
    std::uint64_t said_sum_ = sim::exchange_state::basis;
    std::uint32_t taken_count_ = 0;                     // what the exchange state being taken back has said so far, and its checksum
    std::uint64_t taken_sum_ = sim::exchange_state::basis;
};

}