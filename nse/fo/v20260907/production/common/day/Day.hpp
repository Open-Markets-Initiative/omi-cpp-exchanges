#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace sim::components {

// The trading day as a component: the venue's changes of phase, each asked of the engine over the
// Ipc as a Phase Request through `emit`.
template <typename Emit, typename Answer>
class Day {
public:
    // A change of the declared day, and the turn of the startup run it is asked for before (a turn
    // past the last is after the run).
    struct Scheduled {
        PhaseChange change;
        int         tick;
        int         within;       // made at random within so many seconds after its time, or on time where none
    };

    static constexpr std::array<Scheduled, 10> schedule{ {
        Scheduled{ PhaseChange::PreOpen, 0, 0 },
        Scheduled{ PhaseChange::LimitOnly, 3, 0 },
        Scheduled{ PhaseChange::EntryClose, 5, 6 },
        Scheduled{ PhaseChange::OrderMatching, 6, 0 },
        Scheduled{ PhaseChange::Open, 7, 0 },
        Scheduled{ PhaseChange::ClosingRangeHalfHour, 15, 0 },
        Scheduled{ PhaseChange::ClosingRangeWindow, 16, 0 },
        Scheduled{ PhaseChange::LastHalfHour, 17, 0 },
        Scheduled{ PhaseChange::ClosingRange, 17, 0 },
        Scheduled{ PhaseChange::Close, 18, 0 }
    } };

    // The seconds after a served venue starts that each scheduled change is asked for.
    using Times = std::array<int, schedule.size()>;

    // Whether the venue's settings turn each scheduled change off, so a served day does not ask for it.
    using Offs = std::array<bool, schedule.size()>;

    // Each scheduled change's key in the venue's [day] settings, as the schedule a served day prints names it.
    static constexpr std::array<std::string_view, schedule.size()> keys{ { "preopen", "limitonly", "entryclose", "ordermatching", "open", "closingrangehalfhour", "closingrangewindow", "lasthalfhour", "closingrange", "close" } };

    // For each scheduled change, the change that ends the day: the one declared last of those made in every
    // security's day. A served day does not ask for a change due at or after it.
    static constexpr std::array<std::size_t, schedule.size()> ended_by{ { 9, 9, 9, 9, 9, 9, 9, 9, 9, 9 } };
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
        const std::int64_t date = std::chrono::floor<std::chrono::days>(started).time_since_epoch().count();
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

    Day(Emit emit, Answer answer) : emit_(std::move(emit)), answer_(std::move(answer)) {}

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

    // A request of the market state, as market operations asks it: decided now, numbered in the venue's one order of
    // decisions from 1. A halt of a security, or of an orderbook, the venue lists none of is refused (Unknown Security),
    // and a lift of a halt not open (Unknown Halt). A halt made is numbered as its decision, the Halt Id its lift names;
    // a lift ends it as it was made, of the security or the orderbook it covered. Each decision made is told every
    // engine's sequencer, every board applying what it lists of it; made or refused, each is answered market operations.
    void heard(std::string_view frame) {
        const auto asked = sim::market_state_asked(frame);
        if (!asked) return;
        Decision decision{ ++decided_, asked->request, made, asked->action, asked->scope, asked->symbol, asked->orderbook, asked->halt, asked->reason };
        if (asked->action == halt_action) {
            if (!listed(asked->scope, asked->symbol, asked->orderbook)) decision.refusal = unknown_security;
            else { decision.halt = decision.number; open_.push_back(decision); }
        } else {
            const auto open = std::find_if(open_.begin(), open_.end(), [&](const Decision& each) { return each.halt == asked->halt; });
            if (asked->action != lift_action || open == open_.end()) decision.refusal = unknown_halt;
            else { decision.scope = open->scope; decision.symbol = open->symbol; decision.orderbook = open->orderbook; open_.erase(open); }
        }
        decide(decision);
    }

    // A decision of its own read back from the sequenced stream, as a venue started again: counted, so its numbering carries
    // on past it, a halt it made open again and a lift it made ending that halt. Refused decisions are told no sequencer,
    // so they are not read back: a number a refusal had after the last decision made may be given again.
    void recovered(std::string_view frame) {
        const auto decision = sim::market_state_decided(frame);
        if (!decision || decision->refusal != made) return;
        decided_ = std::max(decided_, decision->decision);
        if (decision->action == halt_action) {
            open_.push_back(Decision{ decision->decision, decision->request, made, decision->action, decision->scope, decision->symbol, decision->orderbook, decision->halt, decision->reason });
        } else {
            open_.erase(std::remove_if(open_.begin(), open_.end(), [&](const Decision& each) { return each.halt == decision->halt; }), open_.end());
        }
    }

    // The halts still open as the day ends, each lifted by the day and said to end with it, once. SCAFFOLDING until halts
    // are carried to the next day: a real suspension can outlast the day ("The Exchange will lift the suspension on the
    // trading of the issuer's listed securities after one trading day from the issuer's announcement", Procedures of
    // Suspending the Trading of Listed Securities, Second 5).
    void close() {
        if (closed_) return;
        closed_ = true;
        while (!open_.empty()) {
            const Decision open = open_.front();
            open_.erase(open_.begin());
            std::printf("DAY halt %llu ends with the day: lifted at the close (SCAFFOLDING until halts are carried to the next day)\n", static_cast<unsigned long long>(open.halt));
            decide(Decision{ ++decided_, 0, made, lift_action, open.scope, open.symbol, open.orderbook, open.halt, open.reason });
        }
    }

    // How many decisions it has made, and how many halts are open.
    std::uint64_t decided() const { return decided_; }
    std::size_t open() const { return open_.size(); }

    // How many of the scheduled changes it has asked for on the clock.
    std::size_t asked() const { return next_; }

    // One pass: the next scheduled change by time, when its time has come. False when none was due,
    // which is what tells a component thread to back off.
    bool step() {
        if (!serving_.load(std::memory_order_acquire) || next_ == ordered_) return false;
        if (sim::clock::day_ms() < at_[order_[next_]] * 1000LL) return false;   // the day's time, as the venue's clock keeps it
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
    // A decision on the market state, as it is told: its number, the request it answers (0 for one of the day's own), made
    // or why not, and what it decides.
    struct Decision {
        std::uint64_t number;
        std::uint64_t request;
        char          refusal;
        char          action;
        char          scope;
        std::string   symbol;
        std::int32_t orderbook;
        std::uint64_t halt;
        char          reason;
    };

    // A decision told: every engine's sequencer hears one made, and market operations hears each it asked.
    void decide(const Decision& decision) {
        if (decision.refusal == made) sim::emit_market_state_decision(emit_, decision.number, decision.request, decision.refusal, decision.action, decision.scope, decision.symbol, decision.orderbook, decision.halt, decision.reason);
        if (decision.request != 0) sim::emit_market_state_decision(answer_, decision.number, decision.request, decision.refusal, decision.action, decision.scope, decision.symbol, decision.orderbook, decision.halt, decision.reason);
        std::printf("DAY decision %llu: %c %c %s %lld, halt %llu, %s\n", static_cast<unsigned long long>(decision.number), decision.action, decision.scope,
                    decision.symbol.c_str(), static_cast<long long>(decision.orderbook), static_cast<unsigned long long>(decision.halt), decision.refusal == made ? "made" : "refused");
    }

    // Does the venue list what a request names: a security by its symbol, or an orderbook by its number.
    static bool listed(char scope, std::string_view symbol, std::int32_t orderbook) {
        if (scope == security_scope) return std::find(symbols.begin(), symbols.end(), symbol) != symbols.end();
        if (scope == orderbook_scope) return std::find(numbers.begin(), numbers.end(), orderbook) != numbers.end();
        return false;   // a decision on the whole market is asked by no request yet
    }

    // Each listing's symbol and number, as the venue declares them.
    static constexpr std::array<std::string_view, 6> symbols{ { "BANKNIFTY26DEC", "NIFTY26DEC", "MARUTI26DEC", "SUZLON26DEC", "BANKNIFTY27JAN", "NIFTY27JAN" } };
    static constexpr std::array<std::int32_t, 6> numbers{ { 78753, 78754, 78755, 78756, 78757, 78758 } };

    // What a decision says, as the venue's Ipc codes it.
    static constexpr char halt_action      = 'H';
    static constexpr char lift_action      = 'L';
    static constexpr char security_scope   = 'S';
    static constexpr char orderbook_scope  = 'O';
    static constexpr char made             = '-';
    static constexpr char unknown_security = 'S';
    static constexpr char unknown_halt     = 'H';

    Answer              answer_;           // market operations, answered each decision on a request it asked
    std::uint64_t       decided_ = 0;      // the number of the last decision made
    std::vector<Decision> open_;           // the halts open, each as the decision that made it
    bool                closed_ = false;   // have the halts open at the day's end been lifted
    Times                                 at_{};
    Offs                                  off_{};      // the changes the settings turn off for the run
    std::array<std::size_t, schedule.size()> order_{};   // the changes a served day asks for, in the order it asks for them
    std::size_t                           ordered_ = 0;   // how many of them there are
    std::atomic<bool>                     serving_{false};
    std::size_t                           next_ = 0;      // how many of them it has asked for
    Withins                               within_ = declared_within();   // the seconds each change may be made at random past its time
};

}