#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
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
        std::size_t first;    // the first of its groups in grouped
        std::size_t groups;   // how many groups it is asked of
        int         segment;   // the market segment whose board it is of
        bool        ends;      // does it end its segment's event, as declared: no change after it is the same change of the segment at its turn and time
    };

    static constexpr std::array<Scheduled, 81> schedule{ {
        Scheduled{ PhaseChange::PreOpen, 0, 0, 1, 64, true },
        Scheduled{ PhaseChange::PreOpen, 0, 1, 2, 54, true },
        Scheduled{ PhaseChange::PreOpen, 0, 3, 1, 50, true },
        Scheduled{ PhaseChange::PreOpen, 0, 4, 2, 82, true },
        Scheduled{ PhaseChange::PreOpen, 0, 6, 1, 52, true },
        Scheduled{ PhaseChange::PreOpen, 0, 7, 1, 56, true },
        Scheduled{ PhaseChange::PreOpen, 0, 8, 1, 58, true },
        Scheduled{ PhaseChange::PreOpen, 0, 9, 1, 60, true },
        Scheduled{ PhaseChange::PreOpen, 0, 10, 1, 62, true },
        Scheduled{ PhaseChange::PreOpen, 0, 11, 2, 68, true },
        Scheduled{ PhaseChange::Pause, 0, 13, 1, 68, true },
        Scheduled{ PhaseChange::PreOpen, 0, 14, 2, 70, false },
        Scheduled{ PhaseChange::PreOpen, 0, 16, 1, 70, true },
        Scheduled{ PhaseChange::PreOpen, 0, 17, 1, 72, true },
        Scheduled{ PhaseChange::PreOpen, 0, 18, 1, 74, true },
        Scheduled{ PhaseChange::PreOpen, 0, 19, 2, 76, true },
        Scheduled{ PhaseChange::PreOpen, 0, 21, 2, 78, true },
        Scheduled{ PhaseChange::PreOpen, 0, 23, 2, 80, true },
        Scheduled{ PhaseChange::PreOpen, 0, 25, 2, 84, true },
        Scheduled{ PhaseChange::PreOpen, 0, 27, 2, 88, true },
        Scheduled{ PhaseChange::Pause, 0, 29, 1, 88, true },
        Scheduled{ PhaseChange::PreOpen, 0, 30, 2, 90, true },
        Scheduled{ PhaseChange::NoCancel, 3, 32, 1, 64, true },
        Scheduled{ PhaseChange::NoCancel, 3, 33, 2, 54, true },
        Scheduled{ PhaseChange::NoCancel, 3, 35, 1, 50, true },
        Scheduled{ PhaseChange::NoCancel, 3, 36, 2, 82, true },
        Scheduled{ PhaseChange::NoCancel, 3, 38, 1, 52, true },
        Scheduled{ PhaseChange::NoCancel, 3, 39, 1, 56, true },
        Scheduled{ PhaseChange::NoCancel, 3, 40, 1, 58, true },
        Scheduled{ PhaseChange::NoCancel, 3, 41, 1, 62, true },
        Scheduled{ PhaseChange::NoCancel, 3, 42, 2, 68, true },
        Scheduled{ PhaseChange::NoCancel, 3, 44, 2, 70, true },
        Scheduled{ PhaseChange::NoCancel, 3, 46, 1, 72, true },
        Scheduled{ PhaseChange::NoCancel, 3, 47, 1, 74, true },
        Scheduled{ PhaseChange::NoCancel, 3, 48, 2, 76, true },
        Scheduled{ PhaseChange::NoCancel, 3, 50, 2, 78, true },
        Scheduled{ PhaseChange::NoCancel, 3, 52, 2, 80, true },
        Scheduled{ PhaseChange::NoCancel, 3, 54, 2, 84, true },
        Scheduled{ PhaseChange::NoCancel, 3, 56, 2, 88, true },
        Scheduled{ PhaseChange::NoCancel, 3, 58, 2, 90, true },
        Scheduled{ PhaseChange::Open, 4, 60, 1, 64, true },
        Scheduled{ PhaseChange::Open, 4, 61, 2, 54, true },
        Scheduled{ PhaseChange::Open, 4, 63, 1, 50, true },
        Scheduled{ PhaseChange::Open, 4, 64, 2, 82, true },
        Scheduled{ PhaseChange::Open, 4, 66, 1, 52, true },
        Scheduled{ PhaseChange::Open, 4, 67, 1, 56, true },
        Scheduled{ PhaseChange::Open, 4, 68, 1, 58, true },
        Scheduled{ PhaseChange::Open, 4, 69, 1, 62, true },
        Scheduled{ PhaseChange::Open, 4, 70, 2, 68, true },
        Scheduled{ PhaseChange::Open, 4, 72, 2, 70, true },
        Scheduled{ PhaseChange::Open, 4, 74, 1, 72, true },
        Scheduled{ PhaseChange::Open, 4, 75, 1, 74, true },
        Scheduled{ PhaseChange::Open, 4, 76, 2, 76, true },
        Scheduled{ PhaseChange::Open, 4, 78, 2, 78, true },
        Scheduled{ PhaseChange::Open, 4, 80, 2, 80, true },
        Scheduled{ PhaseChange::Open, 4, 82, 2, 84, true },
        Scheduled{ PhaseChange::Open, 4, 84, 2, 88, true },
        Scheduled{ PhaseChange::Open, 4, 86, 2, 90, true },
        Scheduled{ PhaseChange::NoCancel, 5, 88, 1, 60, true },
        Scheduled{ PhaseChange::Open, 6, 89, 1, 60, true },
        Scheduled{ PhaseChange::Close, 18, 90, 1, 64, true },
        Scheduled{ PhaseChange::Close, 18, 91, 2, 54, true },
        Scheduled{ PhaseChange::Close, 18, 93, 1, 50, true },
        Scheduled{ PhaseChange::Close, 18, 94, 2, 82, true },
        Scheduled{ PhaseChange::Close, 18, 96, 1, 52, true },
        Scheduled{ PhaseChange::Close, 18, 97, 1, 56, true },
        Scheduled{ PhaseChange::Close, 18, 98, 1, 58, true },
        Scheduled{ PhaseChange::Close, 18, 99, 1, 60, true },
        Scheduled{ PhaseChange::Close, 18, 100, 1, 62, true },
        Scheduled{ PhaseChange::Close, 18, 101, 2, 68, false },
        Scheduled{ PhaseChange::Close, 18, 103, 1, 68, true },
        Scheduled{ PhaseChange::Close, 18, 104, 2, 70, true },
        Scheduled{ PhaseChange::Close, 18, 106, 1, 72, true },
        Scheduled{ PhaseChange::Close, 18, 107, 1, 74, true },
        Scheduled{ PhaseChange::Close, 18, 108, 2, 76, true },
        Scheduled{ PhaseChange::Close, 18, 110, 2, 78, true },
        Scheduled{ PhaseChange::Close, 18, 112, 2, 80, true },
        Scheduled{ PhaseChange::Close, 18, 114, 2, 84, true },
        Scheduled{ PhaseChange::Close, 18, 116, 2, 88, false },
        Scheduled{ PhaseChange::Close, 18, 118, 1, 88, true },
        Scheduled{ PhaseChange::Close, 18, 119, 2, 90, true }
    } };

    // The security groups each scheduled change is asked of, one Phase Request a group: the groups of its board, from
    // the change's first, as many as it says.
    static constexpr std::array<std::string_view, 121> grouped{ {
        "ES",
        "EW", "EO",
        "JE",
        "SS", "ZQ",
        "YB",
        "LO",
        "T1",
        "0O",
        "SCVX0",
        "NQ", "YM",
        "0B",
        "CB", "HW",
        "AW",
        "S5",
        "G1",
        "SO", "OG",
        "NG", "PW",
        "CL", "PT",
        "ZT", "MR",
        "6S", "6L",
        "01",
        "0E", "VK",
        "ES",
        "EW", "EO",
        "JE",
        "SS", "ZQ",
        "YB",
        "LO",
        "T1",
        "SCVX0",
        "NQ", "YM",
        "CB", "HW",
        "S5",
        "G1",
        "SO", "OG",
        "NG", "PW",
        "CL", "PT",
        "ZT", "MR",
        "6S", "6L",
        "0E", "VK",
        "ES",
        "EW", "EO",
        "JE",
        "SS", "ZQ",
        "YB",
        "LO",
        "T1",
        "SCVX0",
        "NQ", "YM",
        "CB", "HW",
        "S5",
        "G1",
        "SO", "OG",
        "NG", "PW",
        "CL", "PT",
        "ZT", "MR",
        "6S", "6L",
        "0E", "VK",
        "0O",
        "0O",
        "ES",
        "EW", "EO",
        "JE",
        "SS", "ZQ",
        "YB",
        "LO",
        "T1",
        "0O",
        "SCVX0",
        "NQ", "YM",
        "0B",
        "CB", "HW",
        "S5",
        "G1",
        "SO", "OG",
        "NG", "PW",
        "CL", "PT",
        "ZT", "MR",
        "6S", "6L",
        "01",
        "0E", "VK"
    } };

    // The seconds after a served venue starts that each scheduled change is asked for.
    using Times = std::array<int, schedule.size()>;

    // Whether the venue's settings turn each scheduled change off, so a served day does not ask for it.
    using Offs = std::array<bool, schedule.size()>;

    // Each scheduled change's key in the venue's [day] settings, as the schedule a served day prints names it.
    static constexpr std::array<std::string_view, schedule.size()> keys{ { "64.evening.preopen", "54.evening.preopen", "50.evening.preopen", "82.evening.preopen", "52.evening.preopen", "56.evening.preopen", "58.evening.preopen", "60.midnight.preopen", "62.evening.preopen", "68.evening.preopen", "68.halted.pause", "70.evening.preopen", "70.preopen.preopen", "72.evening.preopen", "74.evening.preopen", "76.evening.preopen", "78.evening.preopen", "80.evening.preopen", "84.evening.preopen", "88.evening.preopen", "88.halted.pause", "90.evening.preopen", "64.evening.nocancel", "54.evening.nocancel", "50.evening.nocancel", "82.evening.nocancel", "52.evening.nocancel", "56.evening.nocancel", "58.evening.nocancel", "62.evening.nocancel", "68.evening.nocancel", "70.evening.nocancel", "72.evening.nocancel", "74.evening.nocancel", "76.evening.nocancel", "78.evening.nocancel", "80.evening.nocancel", "84.evening.nocancel", "88.evening.nocancel", "90.evening.nocancel", "64.evening.open", "54.evening.open", "50.evening.open", "82.evening.open", "52.evening.open", "56.evening.open", "58.evening.open", "62.evening.open", "68.evening.open", "70.evening.open", "72.evening.open", "74.evening.open", "76.evening.open", "78.evening.open", "80.evening.open", "84.evening.open", "88.evening.open", "90.evening.open", "60.midnight.nocancel", "60.midnight.open", "64.evening.close", "54.evening.close", "50.evening.close", "82.evening.close", "52.evening.close", "56.evening.close", "58.evening.close", "60.midnight.close", "62.evening.close", "68.evening.close", "68.halted.close", "70.evening.close", "72.evening.close", "74.evening.close", "76.evening.close", "78.evening.close", "80.evening.close", "84.evening.close", "88.evening.close", "88.halted.close", "90.evening.close" } };

    // For each scheduled change, the change that ends the day: the one declared last of those made in every
    // security's day. A served day does not ask for a change due at or after it.
    static constexpr std::array<std::size_t, schedule.size()> ended_by{ { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 12, 72, 73, 74, 75, 76, 77, 78, 79, 80, 60, 61, 62, 63, 64, 65, 66, 68, 69, 71, 72, 73, 74, 75, 76, 77, 78, 80, 60, 61, 62, 63, 64, 65, 66, 68, 69, 71, 72, 73, 74, 75, 76, 77, 78, 80, 67, 67, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80 } };

    explicit Day(Emit emit) : emit_(std::move(emit)) {}

    // Ask the engine for a scheduled change now: the startup run, between its turns, asks for them
    // in the order they are scheduled.
    void request(const Scheduled& scheduled) { request(scheduled, scheduled.ends); }

    // The same, the last of its groups' Phase Requests saying whether the change ends its market segment's event of
    // changes made together (Segment Event End): as declared, for the startup run, or as a served day asks it.
    void request(const Scheduled& scheduled, bool ends) {
        for (std::size_t at = scheduled.first; at < scheduled.first + scheduled.groups; ++at) {
            sim::emit_phase_request(emit_, scheduled.change, grouped[at], ends && at + 1 == scheduled.first + scheduled.groups);
        }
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

    // How many of the scheduled changes it has asked for on the clock.
    std::size_t asked() const { return next_; }

    // One pass: the next scheduled change by time, when its time has come. False when none was due,
    // which is what tells a component thread to back off.
    bool step() {
        if (!serving_.load(std::memory_order_acquire) || next_ == ordered_) return false;
        if (sim::clock::day_ms() < at_[order_[next_]] * 1000LL) return false;   // the day's time, as the venue's clock keeps it
        const std::size_t made = next_++;
        request(schedule[order_[made]], ends_event(made));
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
    // Does the change a served day asks as its made'th end its market segment's event: none it asks after it at its
    // time is the same change of the same segment.
    bool ends_event(std::size_t made) const {
        const Scheduled& asked = schedule[order_[made]];
        for (std::size_t later = made + 1; later < ordered_ && at_[order_[later]] == at_[order_[made]]; ++later) {
            const Scheduled& next = schedule[order_[later]];
            if (next.segment == asked.segment && next.change == asked.change) {
                return false;
            }
        }
        return true;
    }
    Emit                                  emit_;
    Times                                 at_{};
    Offs                                  off_{};      // the changes the settings turn off for the run
    std::array<std::size_t, schedule.size()> order_{};   // the changes a served day asks for, in the order it asks for them
    std::size_t                           ordered_ = 0;   // how many of them there are
    std::atomic<bool>                     serving_{false};
    std::size_t                           next_ = 0;      // how many of them it has asked for
};

}