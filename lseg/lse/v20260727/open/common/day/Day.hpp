#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <utility>

namespace sim::components {

// The trading day as a component: the venue's changes of phase, each asked of the engine over the
// Ipc as a Phase Request through `emit`.
template <typename Emit>
class Day {
public:
    // A change of the declared day, and the turn of the startup run it is asked for before (a turn
    // past the last is after the run).
    struct Scheduled {
        PhaseChange change;
        int         tick;
        int         within;       // made at random within so many seconds after its time, or on time where none
    };

    static constexpr std::array<Scheduled, 6> schedule{ {
        Scheduled{ PhaseChange::OpeningCall, 0, 0 },
        Scheduled{ PhaseChange::RegularTrading, 4, 30 },
        Scheduled{ PhaseChange::ClosingCall, 14, 0 },
        Scheduled{ PhaseChange::ClosingCrossing, 16, 30 },
        Scheduled{ PhaseChange::PostClose, 18, 0 },
        Scheduled{ PhaseChange::End, 20, 0 }
    } };

    // The seconds after a served venue starts that each scheduled change is asked for.
    using Times = std::array<int, schedule.size()>;

    // Whether the venue's settings turn each scheduled change off, so a served day does not ask for it.
    using Offs = std::array<bool, schedule.size()>;

    // Each scheduled change's key in the venue's [day] settings, as the schedule a served day prints names it.
    static constexpr std::array<std::string_view, schedule.size()> keys{ { "openingcall", "regulartrading", "closingcall", "closingcrossing", "postclose", "end" } };

    // For each scheduled change, the change that ends the day: the one declared last of those made in every
    // security's day. A served day does not ask for a change due at or after it.
    static constexpr std::array<std::size_t, schedule.size()> ended_by{ { 5, 5, 5, 5, 5, 5 } };
    // The seconds after its time a change made at random is made, from the day's date and the
    // change's own time: every change due at one time is made at one time, and a venue started again
    // on the same day draws the same.
    static int drawn(std::int64_t date, int at, int within) {
        std::uint64_t mixed = static_cast<std::uint64_t>(date) * 0x9E3779B97F4A7C15ULL + static_cast<std::uint64_t>(at);
        mixed ^= mixed >> 30;
        mixed *= 0xBF58476D1CE4E5B9ULL;
        mixed ^= mixed >> 27;
        mixed *= 0x94D049BB133111EBULL;
        mixed ^= mixed >> 31;
        return static_cast<int>(mixed % static_cast<std::uint64_t>(within + 1));
    }

    // The seconds each scheduled change may be made at random past its time: the declaration's, until
    // the venue's settings give their own, before the day is served.
    using Withins = std::array<int, schedule.size()>;

    static constexpr Withins declared_within() {
        Withins seconds{};
        for (std::size_t i = 0; i < schedule.size(); ++i) {
            seconds[i] = schedule[i].within;
        }
        return seconds;
    }

    void within(const Withins& seconds) { within_ = seconds; }

    // The day's times with what is made at random drawn, for a day begun at `started`. A change is
    // never drawn past the second before the next change due later, by time, of those the settings
    // leave on, so the phase it opens lasts.
    Times drawn(const Times& at, std::chrono::system_clock::time_point started) const {
        const std::int64_t date = sim::clock::drawn_by(started).time_since_epoch().count();
        Times made = at;
        for (std::size_t i = 0; i < schedule.size(); ++i) {
            if (within_[i] <= 0) {
                continue;
            }
            int drawn_at = at[i] + drawn(date, at[i], within_[i]);
            for (std::size_t j = 0; j < schedule.size(); ++j) {
                if (!off_[j] && at[j] > at[i]) {
                    drawn_at = std::min(drawn_at, at[j] - 1);
                }
            }
            made[i] = drawn_at;
        }
        return made;
    }

    explicit Day(Emit emit) : emit_(std::move(emit)) {}

    // Ask the engine for a scheduled change now: the startup run, between its turns, asks for them
    // in the order they are scheduled.
    void request(const Scheduled& scheduled) {
        sim::emit_phase_request(emit_, scheduled.change);
    }

    // Serve the day on the clock, in the order its times make, from when it started: now for a new
    // day, or earlier for one a venue started again carries on, whose changes already due are then
    // asked for at once, in that order. The schedule it will run is printed first. The component's
    // thread reads the times only once it sees it is serving, so they may be handed over while that
    // thread is already running.
    void serve(const Times& at, std::chrono::system_clock::time_point started) {
        at_ = drawn(at, started);   // what is made at random, drawn for the day it began
        order();
        sim::clock::start_day(started);
        serving_.store(true, std::memory_order_release);
    }

    // The changes the venue's settings turn off for the run, which a served day does not ask for: set
    // before it is served.
    void off(const Offs& turned) { off_ = turned; }

    // How many changes a served day asks for: those its settings leave on, due before the change that ends their day.
    std::size_t due() const { return ordered_; }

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

    // One pass: the venue's time when a second has passed, else the next scheduled change by time,
    // when its time has come. False when neither was due, which is what tells a component thread to
    // back off.
    bool step() {
        if (!serving_.load(std::memory_order_acquire)) return false;
        const auto now = sim::clock::day_ms();   // the day's time, as the venue's clock keeps it

        if (!ended() && now >= clocked_) {   // the venue's time, each second, which the timers its day sets come due by
            sim::emit_clock(emit_);
            clocked_ = now - now % every_ + every_;
            return true;
        }
        if (next_ == ordered_ || now < at_[order_[next_]] * 1000LL) return false;
        request(schedule[order_[next_++]]);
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
                std::printf("DAY off: ");
                print_key(at);
                std::printf("\n");
                continue;
            }
            if (after_end(at)) {
                std::printf("DAY dropped: ");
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
        std::printf("DAY schedule:");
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
    Emit                                  emit_;
    Times                                 at_{};
    Offs                                  off_{};      // the changes the settings turn off for the run
    std::array<std::size_t, schedule.size()> order_{};   // the changes a served day asks for, in the order it asks for them
    std::size_t                           ordered_ = 0;   // how many of them there are
    std::atomic<bool>                     serving_{false};
    std::size_t                           next_ = 0;      // how many of them it has asked for
    std::int64_t                          clocked_ = 0;      // when the venue's time is next sent, in milliseconds after the day began
    std::int64_t                          every_ = 1000;     // how often it is sent, in milliseconds, unless the venue's settings say otherwise
    Withins                               within_ = declared_within();   // the seconds each change may be made at random past its time
};

}