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
    // An `early` one asks for the early indicator, which states no indicative prices.
    // Each names its `cross`, the auction it asks about, which only a day collecting for it answers.
    struct Indication {
        int after;
        int every;
        int final;
        int final_percent;
        bool early;
        matching::Cross cross;
    };

    static constexpr std::array<Indication, 7> indications{ {
        Indication{ 0, 10, 0, 0, true, matching::Cross::Opening },   // Opening, early, from OpeningLockIn
        Indication{ 0, 1, 0, 0, false, matching::Cross::Opening },   // Opening, from OpeningLockOut
        Indication{ 1, 1, 0, 0, false, matching::Cross::Intraday },   // Intraday, from Halt (LUDP)
        Indication{ 1, 1, 0, 0, false, matching::Cross::Intraday },   // Intraday, from Quote
        Indication{ 0, 10, 0, 0, true, matching::Cross::Closing },   // Closing, early, from PreClose
        Indication{ 0, 1, 0, 0, false, matching::Cross::Closing },   // Closing, from ClosingLockOut
        Indication{ 5, 5, 0, 0, false, matching::Cross::Extended }    // Extended, from Close
    } };

    // A change of the declared day, and the turn of the startup run it is asked for before (a turn
    // past the last is after the run).
    // Where it starts a collection the day asks about, which indication it asks by.
    struct Scheduled {
        PhaseChange change;
        int         tick;
        int         released;   // the change that releases its security for quotation, or -1
        std::string_view instrument;   // the one instrument whose day the change is made in; none for every day
        std::string_view reason;   // why the change is made, as the day declares it; nothing where it declares none
        int         indication;   // into indications, or -1 where it starts no collection asked about
    };

    static constexpr std::array<Scheduled, 20> schedule{ {
        Scheduled{ PhaseChange::PreOpen, 0, -1, {}, "", -1 },
        Scheduled{ PhaseChange::Halt, 0, 6, "ZXZZT", "", -1 },
        Scheduled{ PhaseChange::OpeningLockIn, 2, -1, {}, "", 0 },
        Scheduled{ PhaseChange::OpeningLockOut, 3, -1, {}, "", 1 },
        Scheduled{ PhaseChange::OpeningLate, 4, -1, {}, "", 1 },
        Scheduled{ PhaseChange::Open, 4, -1, {}, "", -1 },
        Scheduled{ PhaseChange::Postpone, 5, 9, "ZXZZT", "", -1 },
        Scheduled{ PhaseChange::Halt, 5, -1, "ZWZZT", "LUDP", 2 },
        Scheduled{ PhaseChange::Resume, 7, -1, "ZWZZT", "", -1 },
        Scheduled{ PhaseChange::Quote, 7, -1, "ZXZZT", "IPOQ", 3 },
        Scheduled{ PhaseChange::Resume, 8, -1, "ZXZZT", "", -1 },
        Scheduled{ PhaseChange::Halt, 8, -1, {}, "T1", -1 },
        Scheduled{ PhaseChange::Quote, 9, -1, {}, "T3", 3 },
        Scheduled{ PhaseChange::Resume, 10, -1, {}, "", -1 },
        Scheduled{ PhaseChange::PreClose, 14, -1, {}, "", 4 },
        Scheduled{ PhaseChange::ClosingLockOut, 16, -1, {}, "", 5 },
        Scheduled{ PhaseChange::ClosingFreeze, 17, -1, {}, "", 5 },
        Scheduled{ PhaseChange::Close, 18, -1, {}, "", 6 },
        Scheduled{ PhaseChange::ExtendedTradingCloseEnd, 19, -1, {}, "", -1 },
        Scheduled{ PhaseChange::End, 20, -1, {}, "", -1 }
    } };

    // The securities the day asks about each on its own: a change of one security's day starts or ends
    // the asking of that security alone, and a change of every day each security's.
    static constexpr std::array<std::string_view, 3> securities{ { "ZVZZT", "ZWZZT", "ZXZZT" } };

    // Is a change made in a security's day: a change of that security's alone, or of every day.
    static constexpr bool made_in(const Scheduled& scheduled, std::size_t at) {
        return scheduled.instrument == decltype(scheduled.instrument){} || scheduled.instrument == securities[at];
    }

    // The seconds after a served venue starts that each scheduled change is asked for.
    using Times = std::array<int, schedule.size()>;

    // Whether the venue's settings turn each scheduled change off, so a served day does not ask for it.
    using Offs = std::array<bool, schedule.size()>;

    // Each scheduled change's key in the venue's [schedule] settings, as the schedule a served day prints names it.
    static constexpr std::array<std::string_view, schedule.size()> keys{ { "preopen", "halt-zxzzt", "openinglockin", "openinglockout", "openinglate", "open", "postpone-zxzzt", "halt-zwzzt", "resume-zwzzt", "quote-zxzzt", "resume-zxzzt", "halt", "quote", "resume", "preclose", "closinglockout", "closingfreeze", "close", "extendedtradingcloseend", "end" } };

    // For each scheduled change, the change that ends the day: the one declared last of those made in every
    // security's day. A served day does not ask for a change due at or after it.
    static constexpr std::array<std::size_t, schedule.size()> ended_by{ { 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19 } };

    explicit Schedule(Emit emit) : emit_(std::move(emit)) {}

    // Ask the engine for a scheduled change now: the startup run, between its turns, asks for them
    // in the order they are scheduled.
    void request(const Scheduled& scheduled) {
        sim::emit_phase_request(emit_, scheduled.change, scheduled.reason, scheduled.instrument, released(scheduled));
        for (std::size_t at = 0; at < securities.size(); ++at) {
            if (made_in(scheduled, at)) asking_[at].indication = scheduled.indication;
        }
        if (books_) sim::emit_book_request(emit_);   // and for its book as the change leaves it
    }
    // When the security of a change is released for quotation: the time its releasing change is due,
    // counted from now by the seconds between the two in the day's times; 0 for a change that releases
    // nothing, or whose releasing change the settings turn off. The startup run, whose times are none,
    // says now.
    std::uint64_t released(const Scheduled& scheduled) const {
        if (scheduled.released < 0 || off_[static_cast<std::size_t>(scheduled.released)]) return 0;
        const auto at = static_cast<std::size_t>(&scheduled - schedule.data());
        const long long ahead = static_cast<long long>(at_[static_cast<std::size_t>(scheduled.released)]) - static_cast<long long>(at_[at]);
        return static_cast<std::uint64_t>(sim::send_time_nanos()) + static_cast<std::uint64_t>(ahead > 0 ? ahead : 0) * 1000000000ULL;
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
    // Ask what the auction each security's day collects for would cross at, where the change made last
    // in that security's day started a collection the day asks about: the startup run, once a turn.
    void indicate() {
        for (std::size_t at = 0; at < securities.size(); ++at) {
            if (asking_[at].indication >= 0) ask(at);
        }
    }

    // Ask what the auction one security's day collects for would cross at, as the indication it is asked
    // about by says: of that security alone.
    void ask(std::size_t at) {
        const auto& indication = indications[static_cast<std::size_t>(asking_[at].indication)];
        sim::emit_imbalance_request(emit_, indication.cross, indication.early, securities[at]);
    }

    // Serve the day on the clock, in the order its times make, from when it started: now for a new
    // day, or earlier for one a venue started again carries on, whose changes already due are then
    // asked for at once, in that order. The schedule it will run is printed first. The component's
    // thread reads the times only once it sees it is serving, so they may be handed over while that
    // thread is already running.
    void serve(const Times& at, std::chrono::system_clock::time_point started) {
        at_ = at;
        order();
        sim::clock::start_day(started);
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
    // (JUDGEMENT: Rule 11.350(h) names no set of securities). An adjustment naming a security moves that security's change alone, and
    // one naming none the change made in every day. The changes still to make are put in order again by their
    // times, those due together as declared. Refused, and said, where the day makes no such change or has made every one,
    // and where it would put a change still to make at or after the change that ends its day; nothing is changed then.
    // A change moved to a time already past is made at once.
    void adjust(char code, std::uint32_t due, std::string_view instrument) {
        const auto change = sim::phase_change(code);
        std::array<bool, schedule.size()> moved{};
        std::size_t named = 0, pending = 0, at = schedule.size();
        for (std::size_t each = 0; each < schedule.size(); ++each) {
            if (!(change && schedule[each].change == *change)) continue;
            if (schedule[each].instrument != instrument) continue;   // another security's change, or every day's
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
        for (std::size_t each = 0; each < securities.size(); ++each) asking_[each].ends = ending(each);   // each collection ends at its day's change now next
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
        if (change == PhaseChange::Halt && reason == "LUDP") return 2;   // Intraday, from Halt (LUDP)
        if (change == PhaseChange::OpeningLockIn) return 0;   // Opening, early, from OpeningLockIn
        if (change == PhaseChange::OpeningLockOut) return 1;   // Opening, from OpeningLockOut
        if (change == PhaseChange::Quote) return 3;   // Intraday, from Quote
        if (change == PhaseChange::PreClose) return 4;   // Closing, early, from PreClose
        if (change == PhaseChange::ClosingLockOut) return 5;   // Closing, from ClosingLockOut
        if (change == PhaseChange::Close) return 6;   // Extended, from Close
        return -1;
    }

    // Does an operator's change go on with what is asked about now, `asked`: a change that collects for the auction a
    // stage asks about, no stage starting from it, as the schedule's own change of that kind goes on with that stage.
    static constexpr bool goes_on(PhaseChange change, [[maybe_unused]] std::string_view reason, [[maybe_unused]] int asked) {
        if (change == PhaseChange::PreOpen) return asked >= 0 && asked < 2;   // Opening
        if (change == PhaseChange::Halt) return asked >= 2 && asked < 4;   // Intraday
        if (change == PhaseChange::OpeningLate) return asked >= 0 && asked < 2;   // Opening
        if (change == PhaseChange::Open) return asked >= 2 && asked < 4;   // Intraday
        if (change == PhaseChange::Postpone) return asked >= 2 && asked < 4;   // Intraday
        if (change == PhaseChange::ClosingFreeze) return asked >= 4 && asked < 6;   // Closing
        return false;
    }

    // An operator's change of phase made now, as the venue's market operations states it (its Make Change): the
    // change the venue's Ipc codes `code`, for `reason`, in the day of the security `instrument` names, or in every day
    // where it names none - asked as the schedule asks its own changes, and said. What a phase that does not take it makes
    // of it is the day's, as for any change. Refused, and said, where the Ipc codes no such change. The collection it
    // starts is asked about by the indication the schedule would bind it to (operated).
    void make(char code, std::string_view reason, std::string_view instrument) {
        const auto change = sim::phase_change(code);
        if (!change) { std::printf("SCHEDULE change refused: '%c' is no change of the day\n", code); return; }
        sim::emit_phase_request(emit_, *change, reason, instrument);
        const int started = operated(*change, reason);
        const auto now = sim::clock::day_ms();
        for (std::size_t at = 0; at < securities.size(); ++at) {   // each security whose day the change is made in
            if (instrument != decltype(instrument){} && instrument != securities[at]) continue;
            auto& asking = asking_[at];
            if (started >= 0 && asking.indication == started) continue;   // the same collection goes on
            if (started < 0 && goes_on(*change, reason, asking.indication)) continue;   // and goes on through a change no stage starts from
            asking.indication = started;
            asking.begun = now;
            asking.ends = ending(at);
            if (started >= 0) asking.due = now + indications[static_cast<std::size_t>(started)].after * 1000LL;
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

    // One pass: the next scheduled change by time when its time has come, else the first security whose
    // collection asked about is due. False when nothing was due, which is what tells a component thread
    // to back off.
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
            const auto was = asking_;
            request(schedule[made]);
            for (std::size_t at = 0; at < securities.size(); ++at) {   // each security whose day the change is made in
                if (!made_in(schedule[made], at)) continue;
                auto& asking = asking_[at];
                asking.ends = ending(at);
                if (asking.indication == was[at].indication && (asking.indication == 1 || asking.indication == 5)) continue;   // the same collection goes on through the change
                asking.begun = at_[made] * 1000LL;
                if (asking.indication >= 0) asking.due = asking.begun + indications[static_cast<std::size_t>(asking.indication)].after * 1000LL;
            }
            return true;
        }

        for (std::size_t at = 0; at < securities.size(); ++at) {
            auto& asking = asking_[at];
            if (asking.indication < 0 || asking.due >= asking.ends || now < asking.due) continue;
            ask(at);
            asking.due = following(asking, asking.due);
            while (asking.due <= now && asking.due < asking.ends) {   // a turn missed while the venue was down is not asked late
                const auto missed = asking.due;
                asking.due = following(asking, asking.due);
                if (asking.due == missed) break;
            }
            return true;
        }
        return false;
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
    // How one security's collection is asked about: by which indication, or -1; when it began; when the
    // next change of its day ends it; and when it is next asked about - in milliseconds after the venue
    // started.
    struct Asking {
        int          indication = -1;
        std::int64_t begun = 0;
        std::int64_t ends = 0;
        std::int64_t due = 0;
    };

    // When to ask a security next after asking it at `asked`, in milliseconds after the venue started:
    // every `every`, and every `final` once into the last part of its collection, which the slower
    // asking stops at rather than passes.
    std::int64_t following(const Asking& asking, std::int64_t asked) const {
        const auto& indication = indications[static_cast<std::size_t>(asking.indication)];
        const auto quickens = indication.final > 0 ? asking.ends - (asking.ends - asking.begun) * indication.final_percent / 100 : asking.ends;
        if (asked >= quickens) return asked + indication.final * 1000LL;
        const auto next = asked + indication.every * 1000LL;
        return next > quickens ? quickens : next;
    }

    // When the next change of a security's day is due, by time, which ends what it collects for, in
    // milliseconds after the venue started; never where none is left.
    std::int64_t ending(std::size_t at) const {
        for (std::size_t later = next_; later < ordered_; ++later) {
            if (made_in(schedule[order_[later]], at)) return at_[order_[later]] * 1000LL;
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
    std::array<Asking, securities.size()> asking_{};   // each security's asking, in the order of securities
    std::int64_t                          clocked_ = 0;      // when the venue's time is next sent, in milliseconds after the day began
    std::int64_t                          every_ = 1000;     // how often it is sent, in milliseconds, unless the venue's settings say otherwise
};

}