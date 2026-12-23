#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <cstdio>
#include <string_view>
#include <utility>

namespace sim::components {

// The venue's trading day as its schedule states it, held by each engine's sequencer: the changes of
// phase, each a Phase Request put in order through `emit` among what the sequencer reads, when due.
template <typename Emit>
class Schedule {
public:
    // How often an auction is asked about while it collects for it, in seconds: first `after` the
    // collection starts, then every `every`, and every `final` over the last `final_percent` of the
    // collection. A final of zero never quickens.
    struct Indication {
        int after;
        int every;
        int final;
        int final_percent;
    };

    static constexpr std::array<Indication, 3> indications{ {
        Indication{ 20, 1, 0, 0 },   // Opening
        Indication{ 0, 1, 0, 0 },   // Intraday
        Indication{ 0, 1, 0, 0 }    // Closing
    } };

    // A change of a board's declared day, the board it is of, and the turn of the startup run it is
    // asked for before (a turn past the last is after the run).
    // Where it starts a collection the day asks about, which indication it asks by.
    struct Scheduled {
        Board       board;
        PhaseChange change;
        int         tick;
        std::string_view reason;   // why the change is made, as the day declares it; nothing where it declares none
        int         indication;   // into indications, or -1 where it starts no collection asked about
    };

    static constexpr std::array<Scheduled, 13> schedule{ {
        Scheduled{ Board::Every, PhaseChange::PreOpen, 0, "", 0 },
        Scheduled{ Board::IexListed, PhaseChange::OpeningLockIn, 3, "", 0 },
        Scheduled{ Board::IexListed, PhaseChange::OpeningLockOut, 4, "", 0 },
        Scheduled{ Board::IexListed, PhaseChange::Open, 4, "", 1 },
        Scheduled{ Board::NonIexListed, PhaseChange::Open, 4, "", -1 },
        Scheduled{ Board::IexListed, PhaseChange::Halt, 8, "T1", 1 },
        Scheduled{ Board::IexListed, PhaseChange::Accept, 9, "T2", 1 },
        Scheduled{ Board::IexListed, PhaseChange::Resume, 10, "", 0 },
        Scheduled{ Board::IexListed, PhaseChange::PreClose, 14, "", 2 },
        Scheduled{ Board::IexListed, PhaseChange::ClosingLockOut, 18, "", 2 },
        Scheduled{ Board::IexListed, PhaseChange::Close, 18, "", 1 },
        Scheduled{ Board::NonIexListed, PhaseChange::Close, 18, "", -1 },
        Scheduled{ Board::Every, PhaseChange::End, 20, "", -1 }
    } };

    // The seconds after a served venue starts that each scheduled change is asked for.
    using Times = std::array<int, schedule.size()>;

    // Whether the venue's settings turn each scheduled change off, so a served day does not ask for it.
    using Offs = std::array<bool, schedule.size()>;

    // Each scheduled change's key in the venue's [schedule] settings, as the schedule a served day prints names it.
    static constexpr std::array<std::string_view, schedule.size()> keys{ { "preopen", "iexlisted.openinglockin", "iexlisted.openinglockout", "iexlisted.open", "noniexlisted.open", "iexlisted.halt", "iexlisted.accept", "iexlisted.resume", "iexlisted.preclose", "iexlisted.closinglockout", "iexlisted.close", "noniexlisted.close", "end" } };

    // For each scheduled change, the change that ends its board's day: the one declared last of those made in every
    // security's day on that board. A served day does not ask for a change due at or after it.
    static constexpr std::array<std::size_t, schedule.size()> ended_by{ { 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12 } };

    explicit Schedule(Emit emit) : emit_(std::move(emit)) {}

    // Ask the engine for a scheduled change now: the startup run, between its turns, asks for them
    // in the order they are scheduled.
    void request(const Scheduled& scheduled) {
        sim::emit_phase_request(emit_, scheduled.board, scheduled.change, scheduled.reason);
        if (bears(scheduled)) asking_ = scheduled.indication;   // a change of another board leaves the asking alone
        if (books_) sim::emit_book_request(emit_);   // and for its book as the change leaves it
    }

    // Whether the engine is asked for its own book after each change of phase the day asks for: where
    // the venue's settings say [book] every = phase. Anything on the Ipc may ask at any other time.
    void books(bool every_phase) { books_ = every_phase; }

    // And every so many milliseconds of the day it serves, where its settings give a number: a book
    // asked for through continuous trading, not only as the phase changes. Nothing after the day's
    // last change.
    void books_each(long long milliseconds) { book_every_ = milliseconds > 0 ? milliseconds : 0; }

    // Ask the engine for its book now.
    void book() { sim::emit_book_request(emit_); }
    // Ask what the auction being collected for would cross at, where the change made last started a
    // collection the day asks about: the startup run, once a turn.
    void indicate() {
        if (asking_ >= 0) sim::emit_imbalance_request(emit_);
    }

    // Serve the day on the clock, from now, in the order its times make: the schedule it will run is
    // printed first. The component's thread reads the times only once it sees it is serving, so they
    // may be handed over while that thread is already running.
    void serve(const Times& at) {
        at_ = at;
        order();
        sim::clock::start_day();
        serving_.store(true, std::memory_order_release);
    }

    // The changes the venue's settings turn off for the run, which a served day does not ask for: set
    // before it is served.
    void off(const Offs& turned) { off_ = turned; }

    // How many changes a served day asks for: those its settings leave on, due before the change that ends their day.
    std::size_t due() const { return ordered_; }

    // An operator's adjustment of the day, as market operations asks it (IEX Rule 11.350(h): the Exchange "may adjust
    // the timing of or suspend the auctions"): the change the venue's Ipc codes `code`, not yet made, made `due` seconds
    // after the day began, or held - not made until adjusted again - where `due` is sim::schedule_suspended. Where the
    // venue's boards each make a change of that code, the adjustment names none of them, and moves each still to make
    // (JUDGEMENT: Rule 11.350(h) names no set of securities). The changes still to make are put in order again by their
    // times, those due together as declared. Refused, and said, where the day makes no such change or has made every one,
    // and where it would put a change still to make at or after the change that ends its day; nothing is changed then.
    // A change moved to a time already past is made at once.
    void adjust(char code, std::uint32_t due) {
        const auto change = sim::phase_change(code);
        std::array<bool, schedule.size()> moved{};
        std::size_t named = 0, pending = 0, at = schedule.size();
        for (std::size_t each = 0; each < schedule.size(); ++each) {
            if (!(change && schedule[each].change == *change)) continue;
            if (named++ == 0) at = each;   // the first of them, named where the adjustment is refused
            for (std::size_t place = next_; place < ordered_; ++place) {
                if (order_[place] == each) { moved[each] = true; ++pending; }
            }
        }
        if (named == 0) { std::printf("SCHEDULE adjustment refused: '%c' is no change of the day\n", code); return; }
        if (pending == 0) {
            std::printf("SCHEDULE adjustment refused: ");
            print_key(at);
            std::printf(" is made, or not made today\n");
            return;
        }
        if (due != sim::schedule_suspended && due >= static_cast<std::uint32_t>(held)) {
            std::printf("SCHEDULE adjustment refused: ");
            print_key(at);
            std::printf(" at %u is past any day\n", due);
            return;
        }
        const Times was = at_;
        for (std::size_t each = 0; each < schedule.size(); ++each) {
            if (moved[each]) at_[each] = due == sim::schedule_suspended ? held : static_cast<int>(due);
        }
        for (std::size_t later = next_; later < ordered_; ++later) {
            if (at_[order_[later]] != held && after_end(order_[later])) {
                at_ = was;
                std::printf("SCHEDULE adjustment refused: it would make ");
                print_key(order_[later]);
                std::printf(" at or after ");
                print_key(ended_by[order_[later]]);
                std::printf(", which ends the day\n");
                return;
            }
        }
        std::sort(order_.begin() + static_cast<std::ptrdiff_t>(next_), order_.begin() + static_cast<std::ptrdiff_t>(ordered_),
                  [this](std::size_t one, std::size_t other) { return at_[one] < at_[other] || (at_[one] == at_[other] && one < other); });
        ends_ = ending();   // the collection ends at the change now next of its board
        std::printf("SCHEDULE adjusted:");
        for (std::size_t each = 0; each < schedule.size(); ++each) {
            if (!moved[each]) continue;
            std::printf(" ");
            print_key(each);
            if (at_[each] == held) std::printf(" held"); else std::printf(" at %d", at_[each]);
        }
        std::printf("; to come:");
        for (std::size_t later = next_; later < ordered_; ++later) {
            std::fputs(later == next_ ? " " : ", ", stdout);
            print_key(order_[later]);
            if (at_[order_[later]] == held) std::printf(" held"); else std::printf(" %d", at_[order_[later]]);
        }
        std::printf("\n");
    }

    // The time of a change held: never due.
    static constexpr int held = std::numeric_limits<int>::max();

    // The indication an operator's change starts, as the schedule binds its own changes: by the change, and by the
    // reason it is made for where a stage of an Indicate names that reason; -1 where it starts no collection asked about.
    static constexpr int operated(PhaseChange change, [[maybe_unused]] std::string_view reason) {
        if (change == PhaseChange::PreOpen) return 0;   // Opening
        if (change == PhaseChange::OpeningLockIn) return 0;   // Opening
        if (change == PhaseChange::OpeningLockOut) return 0;   // Opening
        if (change == PhaseChange::Open) return 1;   // Intraday
        if (change == PhaseChange::Halt) return 1;   // Intraday
        if (change == PhaseChange::Accept) return 1;   // Intraday
        if (change == PhaseChange::Resume) return 0;   // Opening
        if (change == PhaseChange::PreClose) return 2;   // Closing
        if (change == PhaseChange::ClosingLockOut) return 2;   // Closing
        if (change == PhaseChange::Close) return 1;   // Intraday
        return -1;
    }

    std::int64_t operated_ = -1;   // when an operator's change began the collection asked about, or -1

    // An operator's change of phase made now, as the venue's market operations states it (its Make Change): the
    // change the venue's Ipc codes `code`, for `reason`, in the day of the security `instrument` names, or in every day
    // where it names none - asked as the schedule asks its own changes, and said. What a phase that does not take it makes
    // of it is the day's, as for any change. Refused, and said, where the Ipc codes no such change. The collection it
    // starts is asked about by the indication the schedule would bind it to (operated).
    void make(char code, std::string_view reason, std::string_view instrument) {
        const auto change = sim::phase_change(code);
        if (!change) { std::printf("SCHEDULE change refused: '%c' is no change of the day\n", code); return; }
        sim::emit_phase_request(emit_, Board::IexListed, *change, reason, instrument);
        sim::emit_phase_request(emit_, Board::NonIexListed, *change, reason, instrument);
        const int started = operated(*change, reason);
        if (started >= 0 && asking_ < 0) {   // nothing asked about: the operator's collection is, from now
            asking_ = started;
            begun_ = sim::clock::day_ms();
            ends_ = ending();
            due_ = begun_ + indications[static_cast<std::size_t>(started)].after * 1000LL;
            operated_ = begun_;
        } else if (started < 0 && asking_ >= 0 && operated_ == begun_) {   // the operator's collection ended by the operator
            asking_ = -1;
        }
        std::printf("SCHEDULE changed by the operator: '%c' %.*s%s%.*s\n", code, static_cast<int>(instrument.size()), instrument.data(), reason.empty() ? "" : " for ", static_cast<int>(reason.size()), reason.data());
    }

    // The venue's time sent the engine now: the startup run, which keeps no time, sends it once a
    // turn where the venue's engine tells something by it.
    void clock() { sim::emit_clock(emit_); }

    // How often the venue's time is sent the engine, in milliseconds, as its settings give it: a
    // timer comes due by the first time sent at or after it, so a timer is late by up to this much.
    void every(std::int64_t milliseconds) {
        if (milliseconds > 0) {
            every_ = milliseconds;
        }
    }

    // Has the day ended: every change it asks for asked, the last of them the change that ends its day? Its time is then
    // sent no more, so the stream it is put in order on ends with the day rather than ticking on after it. A day whose
    // ending change is off never ends, and is sent its time as long as it runs.
    bool ended() const {
        return ordered_ > 0 && next_ == ordered_ && ended_by[order_[ordered_ - 1]] == order_[ordered_ - 1];
    }

    // How many of the scheduled changes it has asked for on the clock.
    std::size_t asked() const { return next_; }

    // One pass: the next scheduled change by time when its time has come, else the auction collecting
    // asked about when that is due, until the change asked for after it. False when nothing was due,
    // which is what tells a component thread to back off.
    bool step() {
        if (book_every_ > 0 && serving_.load(std::memory_order_acquire) && next_ < ordered_) {
            const long long booking = sim::clock::day_ms();   // the engine's book, each so many milliseconds of the day
            if (booking >= booked_) { booked_ = booking - booking % book_every_ + book_every_; book(); return true; }
        }
        if (!serving_.load(std::memory_order_acquire)) return false;
        const auto now = sim::clock::day_ms();   // the day's time, as the venue's clock keeps it
        if (!ended() && now >= clocked_) {   // the venue's time, each second, which the timers its day sets come due by
            sim::emit_clock(emit_);
            clocked_ = now - now % every_ + every_;
            return true;
        }

        if (next_ < ordered_ && now >= at_[order_[next_]] * 1000LL) {
            const auto made = order_[next_++];
            const int was = asking_;
            request(schedule[made]);
            if (!bears(schedule[made])) return true;   // a change of another board neither ends nor replaces the asking
            if (asking_ == was && (asking_ == 0)) {   // the same collection goes on through the change
                ends_ = ending();
                return true;
            }
            begun_ = at_[made] * 1000LL;
            ends_ = ending();
            if (asking_ >= 0) due_ = begun_ + indications[static_cast<std::size_t>(asking_)].after * 1000LL;
            return true;
        }

        if (asking_ < 0 || due_ >= ends_ || now < due_) return false;
        sim::emit_imbalance_request(emit_);
        due_ = following(due_);
        return true;
    }

private:
    // Is a change due at or after the change that ends its day, so that it is never asked for: one due at its
    // time comes after it where declared after it. Never where that change is off, and no day then ends.
    bool after_end(std::size_t at) const {
        const std::size_t ends = ended_by[at];
        return ends != at && !off_[ends] && (at_[at] > at_[ends] || (at_[at] == at_[ends] && at > ends));
    }

    static void print_key(std::size_t at) { std::printf("%.*s", static_cast<int>(keys[at].size()), keys[at].data()); }

    // Put the changes a served day asks for in the order it asks for them - by time, those due together as
    // declared - and print the schedule that runs: the seconds after the day starts each is asked for, and
    // where one is asked for before a change declared ahead of it, the first such. Each change left out, off or
    // due after its day ends, is printed on a line of its own.
    void order() {
        ordered_ = 0;
        for (std::size_t at = 0; at < schedule.size(); ++at) {
            if (off_[at]) {
                std::printf("SCHEDULE off: ");
                print_key(at);
                std::printf("\n");
                continue;
            }
            if (after_end(at)) {
                std::printf("SCHEDULE dropped: ");
                print_key(at);
                std::printf(" at %d is due at or after ", at_[at]);
                print_key(ended_by[at]);
                std::printf(" at %d, which ends the day\n", at_[ended_by[at]]);
                continue;
            }
            order_[ordered_++] = at;
        }
        std::stable_sort(order_.begin(), order_.begin() + static_cast<std::ptrdiff_t>(ordered_),
                         [this](std::size_t one, std::size_t other) { return at_[one] < at_[other]; });
        std::printf("SCHEDULE:");
        for (std::size_t made = 0; made < ordered_; ++made) {
            std::fputs(made == 0 ? " " : ", ", stdout);
            print_key(order_[made]);
            std::printf(" %d", at_[order_[made]]);
            std::size_t ahead = schedule.size();   // the change declared first of those asked for after it, where declared ahead of it
            for (std::size_t later = made + 1; later < ordered_; ++later) {
                ahead = std::min(ahead, order_[later]);
            }
            if (ahead < order_[made]) {
                std::printf(" (before ");
                print_key(ahead);
                std::printf(")");
            }
        }
        std::printf("\n");
    }
    // When to ask next after asking at `asked`, in milliseconds after the venue started: every
    // `every`, and every `final` once into the last part of the collection, which the slower asking
    // stops at rather than passes.
    std::int64_t following(std::int64_t asked) const {
        const auto& indication = indications[static_cast<std::size_t>(asking_)];
        const auto quickens = indication.final > 0 ? ends_ - (ends_ - begun_) * indication.final_percent / 100 : ends_;
        if (asked >= quickens) return asked + indication.final * 1000LL;
        const auto next = asked + indication.every * 1000LL;
        return next > quickens ? quickens : next;
    }

    // Does a change bear on board IexListed, whose auctions the day asks about: one of its own, or every board's. A
    // change of another board neither ends nor replaces the collection asked about.
    static constexpr bool bears(const Scheduled& scheduled) {
        return scheduled.board == Board::IexListed || scheduled.board == Board::Every;
    }

    // When the next change to ask for that bears on board IexListed is due, which ends the collection asked
    // about, in milliseconds after the venue started; never where none is left.
    std::int64_t ending() const {
        for (std::size_t later = next_; later < ordered_; ++later) {
            if (bears(schedule[order_[later]])) return at_[order_[later]] * 1000LL;
        }
        return std::numeric_limits<std::int64_t>::max();
    }

    Emit                                  emit_;
    Times                                 at_{};
    Offs                                  off_{};      // the changes the settings turn off for the run
    std::array<std::size_t, schedule.size()> order_{};   // the changes a served day asks for, in the order it asks for them
    std::size_t                           ordered_ = 0;   // how many of them there are
    std::atomic<bool>                     serving_{false};
    std::size_t                           next_ = 0;      // how many of them it has asked for
    bool                                  books_ = false;   // does it ask for the engine's book after each change
    long long                             book_every_ = 0;   // and every so many milliseconds of the day; 0 for not
    long long                             booked_ = 0;   // the day's time the next of those is due
    int                                   asking_ = -1;   // the indication the collection now is asked about by, or -1
    std::int64_t                          begun_ = 0;     // when it began, in milliseconds after the venue started
    std::int64_t                          ends_ = 0;      // when the next change ends it
    std::int64_t                          due_ = 0;       // when it is next asked about
    std::int64_t                          clocked_ = 0;      // when the venue's time is next sent, in milliseconds after the day began
    std::int64_t                          every_ = 1000;     // how often it is sent, in milliseconds, unless the venue's settings say otherwise
};

}