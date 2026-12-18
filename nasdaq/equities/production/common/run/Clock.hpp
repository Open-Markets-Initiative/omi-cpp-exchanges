#pragma once

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <string_view>

// The venue's clock. How it keeps time is a setting:
//   Elapsed       the day's changes the seconds after it starts that its settings give, on the clock that
//                 never steps; every stamp the wall clock. A host that is paused falls behind its stamps.
//   Wall          the same, counted on the wall clock, so the stamps and the declared times agree.
//   SimulatedDay  the day starts at `start`, a time of day in `zone`, whenever the venue starts, and runs at
//                 real speed: its stamps and its changes both read that clock, so it reads as a trading day
//                 at any hour.
//   TimeOfDay     the day starts at `start` in `zone` today, by the wall clock, as a venue's does; started
//                 later, the changes already due are made at once, in order.
// Its speed runs an Elapsed or a SimulatedDay day that many times as fast as the wall clock, from when the day
// began: its stamps, its changes, the times its engine is sent and paced() all keep it. A Wall or TimeOfDay day
// is the wall clock's, so its speed is 1.
// One venue's processes agree on when its day began where SIM_CLOCK_ANCHOR gives it, in nanoseconds since
// the epoch, as its launcher sets it; without it, a process takes the moment it reads its settings.
namespace sim::clock {

enum class Mode { Elapsed, Wall, SimulatedDay, TimeOfDay };

namespace detail {

struct State {
    Mode mode = Mode::Elapsed;
    std::int64_t anchor_ns = 0;      // the wall time the day began: what SimulatedDay counts its time from
    std::int64_t simulated_ns = 0;   // the time SimulatedDay reads at anchor_ns: `start` on its first day
    std::int64_t day_start_ns = 0;   // the wall time the day starts, which Wall, SimulatedDay and TimeOfDay time it from
    std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now();   // when an Elapsed day began
    bool kept = false;               // an Elapsed day carried on from when it began, which only the wall clock knows
    std::int64_t speed = 1;          // how many times as fast as the wall clock the venue's time runs
    std::int64_t start_s = 0;        // the time of day its day starts at, seconds after midnight: `start`
    std::chrono::steady_clock::time_point set = std::chrono::steady_clock::now();   // when the clock was set: what paced() runs from
};

inline State& state() {
    static State held;
    return held;
}

inline std::int64_t wall_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

// `start` seconds after midnight in `zone`, on the date `at` falls on there.
inline std::int64_t local_start(std::int64_t at, std::int64_t start, std::string_view zone) {
    const auto* place = std::chrono::locate_zone(zone);
    const auto local = place->to_local(std::chrono::sys_time<std::chrono::nanoseconds>(std::chrono::nanoseconds(at)));
    const auto begins = place->to_sys(std::chrono::floor<std::chrono::days>(local) + std::chrono::seconds(start), std::chrono::choose::earliest);
    return std::chrono::duration_cast<std::chrono::nanoseconds>(begins.time_since_epoch()).count();
}

// A time of day, HH:MM or HH:MM:SS, in seconds after midnight.
inline std::int64_t seconds_of_day(std::string_view text) {
    const auto refused = [&] { return std::runtime_error("clock: start '" + std::string(text) + "' is no time of day; it is HH:MM or HH:MM:SS"); };
    std::int64_t parts[3] = { 0, 0, 0 };
    std::size_t part = 0, digits = 0;
    for (const char c : text) {
        if (c == ':') {
            if (digits == 0 || ++part > 2) throw refused();
            digits = 0;
        } else if (c >= '0' && c <= '9' && digits < 2) {
            parts[part] = parts[part] * 10 + (c - '0');
            ++digits;
        } else {
            throw refused();
        }
    }
    if (part == 0 || digits == 0 || parts[0] > 23 || parts[1] > 59 || parts[2] > 59) throw refused();
    return parts[0] * 3600 + parts[1] * 60 + parts[2];
}

inline Mode mode_of(std::string_view mode) {
    if (mode == "Elapsed") return Mode::Elapsed;
    if (mode == "Wall") return Mode::Wall;
    if (mode == "SimulatedDay") return Mode::SimulatedDay;
    if (mode == "TimeOfDay") return Mode::TimeOfDay;
    throw std::runtime_error("clock: mode '" + std::string(mode) + "' is none of Elapsed, Wall, SimulatedDay, TimeOfDay");
}

}  // namespace detail

// The speed the settings in `settings` give, refused by name where the venue cannot keep it: a whole number, 1 or
// more, and more than 1 only for a day the venue times itself - an Elapsed or a SimulatedDay one.
inline void check_speed(std::string_view settings, std::string_view mode, std::int64_t speed) {
    const auto given = std::string(settings) + ": [clock] speed " + std::to_string(speed);
    if (speed < 1) {
        throw std::runtime_error(given + " is no speed: it is a whole number, 1 or more - how many times as fast as the wall clock the venue's time runs");
    }
    if (speed != 1 && (mode == "Wall" || mode == "TimeOfDay")) {
        throw std::runtime_error(given + " is refused for mode " + std::string(mode) + ", whose day is the wall clock's: only an Elapsed or a SimulatedDay day runs faster");
    }
}

namespace detail {
inline const std::chrono::time_zone*& zoned() {
    static const std::chrono::time_zone* held = std::chrono::locate_zone("America/New_York");   // as the venue declares it
    return held;
}
}  // namespace detail

// The zone the venue's settings give ([clock] zone), the one it declares until they are taken: its trading day is the
// date its clock reads there.
inline const std::chrono::time_zone* venue_zone() { return detail::zoned(); }

// How the venue keeps time, as its settings say: set once, before anything is stamped.
inline void use(std::string_view mode, std::string_view start, std::string_view zone, std::int64_t speed = 1) {
    detail::zoned() = std::chrono::locate_zone(zone);   // refused by its name here, at the start, where it names none
    auto& held = detail::state();
    held.mode = detail::mode_of(mode);
    check_speed("the venue's settings", mode, speed);
    held.speed = speed;
    const auto begins = detail::seconds_of_day(start);
    held.start_s = begins;
    const char* anchor = std::getenv("SIM_CLOCK_ANCHOR");
    held.anchor_ns = anchor != nullptr && *anchor != '\0' ? std::stoll(anchor) : detail::wall_ns();
    held.day_start_ns = held.anchor_ns;
    held.started = std::chrono::steady_clock::now();
    held.set = held.started;
    if (held.mode == Mode::SimulatedDay) held.simulated_ns = detail::local_start(held.anchor_ns, begins, zone);
    if (held.mode == Mode::TimeOfDay) held.day_start_ns = detail::local_start(detail::wall_ns(), begins, zone);
}

// How many times as fast as the wall clock the venue's time runs.
inline std::int64_t speed() { return detail::state().speed; }

// The time a component taking its journal in again reads: when it first took the input it is taking again, 0 while
// it takes nothing again. Its own thread's: the venue's other components read the clock as it is.
inline thread_local std::int64_t again_at = 0;

// Now, as every message the venue sends is stamped: nanoseconds since the epoch.
inline std::int64_t now_nanos() {
    if (again_at != 0) return again_at;
    const auto& held = detail::state();
    const auto wall = detail::wall_ns();
    if (held.mode == Mode::SimulatedDay) {
        return held.simulated_ns + (wall - held.anchor_ns) * held.speed;
    }
    if (held.mode == Mode::Elapsed) {
        return held.anchor_ns + (wall - held.anchor_ns) * held.speed;   // the wall clock at speed 1
    }
    return wall;
}

// The clock that never steps, at the venue's speed from when it was set: what the venue's own traders pace their
// orders by, and what a session waiting on a steady clock times its heartbeats by, so a day run faster is traded
// and kept alive as one at speed 1 is, a minute of the venue's time for a minute.
inline std::chrono::steady_clock::time_point paced() {
    const auto& held = detail::state();
    return held.set + (std::chrono::steady_clock::now() - held.set) * held.speed;
}

// What the venue's FIX sessions are told the time is: the same clock.
struct Nanos {
    std::int64_t operator()() const { return now_nanos(); }
};

// The served day starts now: an Elapsed day from now; any other from when the clock says it does.
inline void start_day() {
    auto& held = detail::state();
    held.started = std::chrono::steady_clock::now();
    held.kept = false;
}

// The served day carries on from when it began, kept across a restart of the venue.
inline void start_day(std::chrono::system_clock::time_point began) {
    auto& held = detail::state();
    const auto at = std::chrono::duration_cast<std::chrono::nanoseconds>(began.time_since_epoch()).count();
    held.kept = true;
    if (held.mode != Mode::TimeOfDay) {
        held.day_start_ns = at;
        held.anchor_ns = at;
    }
}

// How far into its day the venue is, in milliseconds of its time - negative before a TimeOfDay day starts.
inline std::int64_t day_ms() {
    const auto& held = detail::state();
    if (held.mode == Mode::Elapsed && !held.kept) {
        return std::chrono::duration_cast<std::chrono::milliseconds>((std::chrono::steady_clock::now() - held.started) * held.speed).count();
    }
    return (detail::wall_ns() - held.day_start_ns) * held.speed / 1'000'000;
}

}  // namespace sim::clock