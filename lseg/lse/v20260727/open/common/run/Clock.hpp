#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

// The venue's clock. How it keeps time is a setting:
//   Elapsed       the day's changes the seconds after it starts that its settings give, on the clock that
//                 never steps; every stamp the wall clock. A host that is paused falls behind its stamps.
//   Wall          the same, counted on the wall clock, so the stamps and the declared times agree.
//   SimulatedDay  the day starts at `start`, a time of day in `zone`, whenever the venue starts, and runs at
//                 real speed: its stamps and its changes both read that clock, so it reads as a trading day
//                 at any hour.
//   TimeOfDay     the day starts at `start` in `zone` today, by the wall clock, as a venue's does; started
//                 later, the changes already due are made at once, in order.
//   Virtual       the venue's time moves only when it is stepped, never with the wall clock: it starts where
//                 the day began, and its driver steps it on by `step` each time the venue has stamped nothing
//                 for `settle` of real time - every stamp, every change of the day, every timer and every pace
//                 reads it, so a run is as fast as the venue's work and a paused host loses none of its day.
//                 A driver of the venue's inputs may step it straight to an input's time (step_to).
// Its speed runs an Elapsed or a SimulatedDay day that many times as fast as the wall clock, from when the day
// began: its stamps, its changes, the times its engine is sent and paced() all keep it. A Wall or TimeOfDay day
// is the wall clock's, so its speed is 1.
// One venue's processes agree on when its day began where SIM_CLOCK_ANCHOR gives it, in nanoseconds since
// the epoch, as its launcher sets it; without it, a process takes the moment it reads its settings.
namespace sim::clock {

enum class Mode { Elapsed, Wall, SimulatedDay, TimeOfDay, Virtual };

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
    std::int64_t dated_ns = 0;       // how far the venue's time is from the wall clock: the days to the [clock] date its settings state, 0 where they state none
};

inline void adopt(State& held);

inline State& state() {
    static State held = [] { State fresh; adopt(fresh); return fresh; }();   // the venue's Virtual time, where another of its processes began it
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
    if (mode == "Virtual") return Mode::Virtual;
    throw std::runtime_error("clock: mode '" + std::string(mode) + "' is none of Elapsed, Wall, SimulatedDay, TimeOfDay, Virtual");
}

// The Virtual clock's time, which only stepping moves: one for the whole venue. Where its launcher names a shared
// object for it (SIM_CLOCK_SHARED), every process of the venue on this host maps that one; otherwise the process
// keeps its own. What it holds starts at zero, as a shared object is made.
struct Stepped {
    std::atomic<std::int64_t>  now;       // the venue's time, nanoseconds since the epoch
    std::atomic<std::uint64_t> stirred;   // what the venue has stamped: work, which a step waits out
    std::atomic<std::int64_t>  driver;    // the process stepping it; 0 while none does
    std::atomic<std::int64_t>  beat;      // when its driver last looked, on the clock that never steps
    std::atomic<std::int32_t>  begun;     // 1 while a process sets its start, 2 once one has
};
static_assert(std::atomic<std::int64_t>::is_always_lock_free && std::atomic<std::uint64_t>::is_always_lock_free
              && std::atomic<std::int32_t>::is_always_lock_free, "clock: the Virtual clock is shared between processes, so its atomics must be free of locks");

inline Stepped& stepped() {
    // Never freed or unmapped: the driver's thread reads it until the process ends.
    static Stepped* held = [] {
        const char* name = std::getenv("SIM_CLOCK_SHARED");
        if (name == nullptr || *name == '\0') return new Stepped{};
        const int descriptor = ::shm_open(name, O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
        if (descriptor < 0) throw std::runtime_error(std::string("clock: the Virtual clock ") + name + " shared by the venue's processes cannot be opened");
        if (::ftruncate(descriptor, static_cast<off_t>(sizeof(Stepped))) != 0) {
            ::close(descriptor);
            throw std::runtime_error(std::string("clock: the Virtual clock ") + name + " shared by the venue's processes cannot be sized");
        }
        void* mapped = ::mmap(nullptr, sizeof(Stepped), PROT_READ | PROT_WRITE, MAP_SHARED, descriptor, 0);
        ::close(descriptor);
        if (mapped == MAP_FAILED) throw std::runtime_error(std::string("clock: the Virtual clock ") + name + " shared by the venue's processes cannot be mapped");
        return static_cast<Stepped*>(mapped);
    }();
    return *held;
}

inline std::int64_t steady_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// The venue's time starts at `from` where none of its processes has started it yet; else it is the one already started.
inline void stepped_begin(std::int64_t from) {
    auto& clock = stepped();
    std::int32_t none = 0;
    if (clock.begun.compare_exchange_strong(none, 1, std::memory_order_acq_rel)) {
        clock.now.store(from, std::memory_order_release);
        clock.begun.store(2, std::memory_order_release);
        return;
    }
    while (clock.begun.load(std::memory_order_acquire) != 2) std::this_thread::yield();
}

inline std::int64_t stepped_now() { return stepped().now.load(std::memory_order_acquire); }

// The venue's time when this process set its clock, which paced() runs from; and when its day started.
inline std::int64_t& stepped_set() { static std::int64_t at = 0; return at; }
inline std::int64_t& stepped_started() { static std::int64_t at = 0; return at; }

// The venue's time where another of its processes began it, for a process the launcher started that reads no settings of
// its own - a trader of the venue's: it keeps the venue's Virtual time from its first look at the clock. It never makes
// the shared clock; with none made, or none begun, it keeps the clock it would have.
inline void adopt(State& held) {
    const char* name = std::getenv("SIM_CLOCK_SHARED");
    if (name == nullptr || *name == '\0') return;
    const int descriptor = ::shm_open(name, O_RDWR, 0);
    if (descriptor < 0) return;
    ::close(descriptor);
    if (stepped().begun.load(std::memory_order_acquire) != 2) return;
    held.mode = Mode::Virtual;
    stepped_set() = stepped_now();
    stepped_started() = stepped_set();
}

// The driver: steps the venue's time on by `step` nanoseconds each time the venue has stamped nothing for `settle`
// of real time, once the venue is up. One process of the venue drives it; were that one to go, another takes over within
// a tenth of a second.
inline void drive(std::int64_t step, std::chrono::microseconds settle) {
    std::thread([step, settle] {
        auto& clock = stepped();
        const std::int64_t self = static_cast<std::int64_t>(::getpid());
        // A venue's processes started by its launcher wait for every one of them to be up before the time moves: the
        // launcher says so by making the shared clock's name with "_up" after it. A process on its own moves at once.
        if (const char* name = std::getenv("SIM_CLOCK_SHARED"); name != nullptr && *name != '\0') {
            const std::string up = std::string(name) + "_up";
            for (;;) {
                const int descriptor = ::shm_open(up.c_str(), O_RDONLY, 0);
                if (descriptor >= 0) {
                    ::close(descriptor);
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        }
        for (;;) {
            std::int64_t driving = clock.driver.load(std::memory_order_acquire);
            if (driving != self) {
                if ((driving == 0 || steady_ns() - clock.beat.load(std::memory_order_acquire) > 100'000'000)
                    && clock.driver.compare_exchange_strong(driving, self, std::memory_order_acq_rel)) {
                    clock.beat.store(steady_ns(), std::memory_order_release);
                    continue;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
                continue;
            }
            const auto stirred = clock.stirred.load(std::memory_order_acquire);
            std::this_thread::sleep_for(settle);
            clock.beat.store(steady_ns(), std::memory_order_release);
            if (clock.stirred.load(std::memory_order_acquire) == stirred) clock.now.fetch_add(step, std::memory_order_acq_rel);
        }
    }).detach();
}

}  // namespace detail

// The speed the settings in `settings` give, refused by name where the venue cannot keep it: a whole number, 1 or
// more, and more than 1 only for a day the venue times itself - an Elapsed or a SimulatedDay one.
inline void check_speed(std::string_view settings, std::string_view mode, std::int64_t speed) {
    const auto given = std::string(settings) + ": [clock] speed " + std::to_string(speed);
    if (speed != 1 && mode == "Virtual") {
        throw std::runtime_error(given + " is refused for mode Virtual, whose time moves only as it is stepped: its [clock] step-microseconds says how far a step goes");
    }
    if (speed < 1) {
        throw std::runtime_error(given + " is no speed: it is a whole number, 1 or more - how many times as fast as the wall clock the venue's time runs");
    }
    if (speed != 1 && (mode == "Wall" || mode == "TimeOfDay")) {
        throw std::runtime_error(given + " is refused for mode " + std::string(mode) + ", whose day is the wall clock's: only an Elapsed or a SimulatedDay day runs faster");
    }
}

namespace detail {
inline const std::chrono::time_zone*& zoned() {
    static const std::chrono::time_zone* held = std::chrono::locate_zone("Europe/London");   // as the venue declares it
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
    if (held.mode == Mode::Virtual) {
        detail::stepped_begin(held.anchor_ns);   // the venue's time starts where its day began, unless another of its processes already started it
        detail::stepped_set() = detail::stepped_now();
        detail::stepped_started() = detail::stepped_set();
    }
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
    if (held.mode == Mode::Virtual) return detail::stepped_now();
    const auto wall = detail::wall_ns();
    if (held.mode == Mode::SimulatedDay) {
        return held.simulated_ns + (wall - held.anchor_ns) * held.speed;
    }
    if (held.mode == Mode::Elapsed) {
        return held.anchor_ns + (wall - held.anchor_ns) * held.speed + held.dated_ns;   // the wall clock at speed 1, on the stated date
    }
    return wall + held.dated_ns;
}

// The clock that never steps, at the venue's speed from when it was set: what the venue's own traders pace their
// orders by, and what a session waiting on a steady clock times its heartbeats by, so a day run faster is traded
// and kept alive as one at speed 1 is, a minute of the venue's time for a minute.
inline std::chrono::steady_clock::time_point paced() {
    const auto& held = detail::state();
    if (held.mode == Mode::Virtual) return held.set + std::chrono::nanoseconds(detail::stepped_now() - detail::stepped_set());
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
    if (held.mode == Mode::Virtual) detail::stepped_started() = detail::stepped_now();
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
    if (held.mode == Mode::Virtual) return (detail::stepped_now() - (held.kept ? held.day_start_ns : detail::stepped_started())) / 1'000'000;
    if (held.mode == Mode::Elapsed && !held.kept) {
        return std::chrono::duration_cast<std::chrono::milliseconds>((std::chrono::steady_clock::now() - held.started) * held.speed).count();
    }
    return (detail::wall_ns() - held.day_start_ns) * held.speed / 1'000'000;
}

// The Virtual clock stepped as the settings say: `step` microseconds of the venue's time each time the venue has
// stamped nothing for `settle` microseconds of real time, each refused by name below 1. Set once, after use(); its
// driver runs only where the mode is Virtual.
inline void stepping(std::int64_t step, std::int64_t settle) {
    if (step < 1) throw std::runtime_error("clock: [clock] step-microseconds " + std::to_string(step) + " is no step: a whole number of microseconds, 1 or more");
    if (settle < 1) throw std::runtime_error("clock: [clock] settle-microseconds " + std::to_string(settle) + " is no wait: a whole number of microseconds, 1 or more");
    if (detail::state().mode != Mode::Virtual) return;
    static std::atomic<bool> driven{false};
    if (!driven.exchange(true)) detail::drive(step * 1000, std::chrono::microseconds(settle));
}

// The Virtual clock moved on to `at`, nanoseconds since the epoch, where it is behind it, and never back: what a
// driver of the venue's inputs steps it by, to the next input's time or the next timer due.
inline void step_to(std::int64_t at) {
    auto& clock = detail::stepped();
    auto now = clock.now.load(std::memory_order_acquire);
    while (now < at && !clock.now.compare_exchange_weak(now, at, std::memory_order_acq_rel)) {}
}

// The venue at work, as each message it stamps says: the Virtual clock is not stepped while it is.
inline void stir() {
    if (detail::state().mode == Mode::Virtual) detail::stepped().stirred.fetch_add(1, std::memory_order_release);
}

// The Virtual clock set to `at`, nanoseconds since the epoch, earlier or later: what a test stating its steps' times sets it
// by (Stated). A running venue's clock is moved on by step_to alone, never back.
inline void set_to(std::int64_t at) {
    detail::stepped().now.store(at, std::memory_order_release);
}

// A test's hold on the venue's clock, for as long as the test runs: the clock keeps the Virtual mode, with no driver, and
// reads only the times the test states (at), each a time of day in `zone` on the day the hold began - SIM_CLOCK_ANCHOR's,
// where the run gives one, else today's - or on the date the test states. Its stamps, its timers and its paces then read
// the same on every run. As the test ends, the clock is as it was before: its mode, and the day a served day started.
class Stated {
public:
    explicit Stated(std::string_view zone) : Stated(midnight(zone)) {}

    // Held on the date `on`, in `zone`: a test whose day draws from its date reads the same on every run.
    Stated(std::string_view zone, std::chrono::sys_days on) : Stated(midnight(zone, on)) {}

    ~Stated() {
        detail::state() = was_;
        detail::stepped_set() = set_;
        detail::stepped_started() = started_;
    }
    Stated(const Stated&) = delete;
    Stated& operator=(const Stated&) = delete;

    // The clock at `nanoseconds_of_day` after midnight on the hold's day.
    void at(std::int64_t nanoseconds_of_day) { set_to(midnight_ + nanoseconds_of_day); }

    // The clock at a time of day, HH:MM or HH:MM:SS, on the hold's day.
    void at(std::string_view time_of_day) { at(detail::seconds_of_day(time_of_day) * 1'000'000'000LL); }

    // The moment `nanoseconds_of_day` after midnight on the hold's day, in nanoseconds since the epoch: what the venue
    // stamps a message with when the clock is held there.
    std::int64_t on(std::int64_t nanoseconds_of_day) const { return midnight_ + nanoseconds_of_day; }

private:
    explicit Stated(std::int64_t midnight)
        : midnight_(midnight), was_(detail::state()), set_(detail::stepped_set()), started_(detail::stepped_started()) {
        set_to(midnight_);
        detail::stepped_set() = midnight_;
        detail::stepped_started() = midnight_;
        detail::state().mode = Mode::Virtual;
    }

    // Midnight in `zone` on the hold's day: by a day's arithmetic in UTC, which needs no time zone database; else by the database.
    static std::int64_t midnight(std::string_view zone) {
        const char* anchor = std::getenv("SIM_CLOCK_ANCHOR");
        const std::int64_t from = anchor != nullptr && *anchor != '\0' ? std::stoll(anchor) : detail::wall_ns();
        constexpr std::int64_t day = 86'400'000'000'000LL;
        if (zone == "UTC") return from / day * day;
        return detail::local_start(from, 0, zone);
    }

    // Midnight in `zone` on the date `on`: by a day's arithmetic in UTC, which needs no time zone database; else by the database.
    static std::int64_t midnight(std::string_view zone, std::chrono::sys_days on) {
        if (zone == "UTC") return std::chrono::duration_cast<std::chrono::nanoseconds>(on.time_since_epoch()).count();
        const auto begins = std::chrono::locate_zone(zone)->to_sys(std::chrono::local_days(on.time_since_epoch()), std::chrono::choose::earliest);
        return std::chrono::duration_cast<std::chrono::nanoseconds>(begins.time_since_epoch()).count();
    }

    std::int64_t midnight_;
    detail::State was_;          // the clock as it was: its mode, and the day a served day started
    std::int64_t set_;           // the Virtual time it was set at, and its day started at
    std::int64_t started_;
};


// The venue's business date: the one date it counts its instruments' days by - each process of it, and each trader
// given the same settings. The [clock] date where the settings state one, YYYY-MM-DD; else the date, in the clock's
// zone, the day began on (SIM_CLOCK_ANCHOR's, where the launcher gave one), which a run straddling midnight keeps.
namespace detail {

struct Business {
    std::chrono::sys_days day{};
    bool set = false;
};

inline Business& business() {
    static Business held;
    return held;
}

// The date, in `zone`, of the moment `at`, nanoseconds since the epoch.
inline std::chrono::sys_days day_in(std::int64_t at, std::string_view zone) {
    const std::chrono::sys_time<std::chrono::nanoseconds> moment{ std::chrono::nanoseconds(at) };
    const auto local = std::chrono::locate_zone(zone)->to_local(moment);
    return std::chrono::sys_days(std::chrono::floor<std::chrono::days>(local).time_since_epoch());
}

// The moment the date `day` begins in `zone`, nanoseconds since the epoch.
inline std::int64_t midnight(std::chrono::sys_days day, std::string_view zone) {
    const auto begins = std::chrono::locate_zone(zone)->to_sys(std::chrono::local_days(day.time_since_epoch()), std::chrono::choose::earliest);
    return std::chrono::duration_cast<std::chrono::nanoseconds>(begins.time_since_epoch()).count();
}

// When the day being served began, on the wall clock: what the venue kept of it where it is started again (`kept`, its
// [restart] day file), so every process of it counts from the same date; else now, as the launcher gave it them all.
inline std::int64_t day_began(const std::string& kept) {
    std::int64_t began = 0;
    if (std::ifstream in(kept); !kept.empty() && in >> began) return began;
    return state().anchor_ns;
}

}  // namespace detail

// The business date as the settings give it, set once, after use(): the stated date, or the day's start in `zone`.
// Stated, the venue's time is moved to it: the wall clock's time of day, on that date where the day began on it.
inline void date(std::string_view stated, std::string_view zone, const std::string& kept = {}) {
    auto& held = detail::business();
    if (!stated.empty()) {
        const auto refused = [&] { return std::runtime_error("clock: date '" + std::string(stated) + "' is no date; it is YYYY-MM-DD"); };
        if (stated.size() != 10 || stated[4] != '-' || stated[7] != '-') throw refused();
        int parts[3] = { 0, 0, 0 };
        for (std::size_t at = 0, part = 0; at < stated.size(); ++at) {
            if (at == 4 || at == 7) { ++part; continue; }
            if (stated[at] < '0' || stated[at] > '9') throw refused();
            parts[part] = parts[part] * 10 + (stated[at] - '0');
        }
        const std::chrono::year_month_day ymd{ std::chrono::year(parts[0]), std::chrono::month(static_cast<unsigned>(parts[1])), std::chrono::day(static_cast<unsigned>(parts[2])) };
        if (!ymd.ok()) throw refused();
        held.day = std::chrono::sys_days(ymd);
        held.set = true;
        // a SimulatedDay day starts on the stated date: its `start` there, in `zone`, rather than today's
        auto& clock = detail::state();
        if (clock.mode == Mode::SimulatedDay) {
            const auto midnight = std::chrono::duration_cast<std::chrono::nanoseconds>(held.day.time_since_epoch()).count();
            clock.simulated_ns = detail::local_start(midnight + std::int64_t{ 12 } * 3600 * 1000000000, clock.start_s, zone);
        }
        else if (clock.mode == Mode::Virtual) {
            if (held.day != detail::day_in(detail::stepped_now(), zone)) {
                throw std::runtime_error("clock: date '" + std::string(stated) + "' is not the date its Virtual time starts on; SIM_CLOCK_ANCHOR gives that start, in nanoseconds since the epoch");
            }
        }
        else {
            clock.dated_ns = detail::midnight(held.day, zone) - detail::midnight(detail::day_in(detail::day_began(kept), zone), zone);
        }
        return;
    }
    held.day = detail::day_in(detail::state().anchor_ns, zone);
    held.set = true;
}

// The date it is now in `zone`: the business date settings stating no [clock] date give a day begun now. What a test
// that reads no settings lists the venue's instruments on, as its default settings would, the venue's clock left unset.
inline std::chrono::sys_days today(std::string_view zone) {
    return detail::day_in(detail::wall_ns(), zone);
}

// The business date: refused where the settings never set it.
inline std::chrono::sys_days business_day() {
    const auto& held = detail::business();
    if (!held.set) throw std::runtime_error("clock: no business date was set as the settings were read");
    return held.day;
}

// The date what a day begun at `began` makes at random is drawn by: the business date, so a day run again on its date
// draws as it first did; that moment's, in UTC, where no settings gave one.
inline std::chrono::sys_days drawn_by(std::chrono::system_clock::time_point began) {
    const auto& held = detail::business();
    return held.set ? held.day : std::chrono::floor<std::chrono::days>(began);
}

// The business date as a moment, its midnight UTC: what dates the venue's numbers and its carried orders.
inline std::chrono::system_clock::time_point business_time() {
    return std::chrono::system_clock::time_point(std::chrono::duration_cast<std::chrono::system_clock::duration>(business_day().time_since_epoch()));
}

// The business date as written, YYYY-MM-DD.
inline std::string business_text() {
    const std::chrono::year_month_day ymd{ business_day() };
    char text[16];   // room for any year the type holds, so the compiler sees no truncation
    std::snprintf(text, sizeof text, "%04d-%02u-%02u", static_cast<int>(ymd.year()), static_cast<unsigned>(ymd.month()), static_cast<unsigned>(ymd.day()));
    return text;
}
}  // namespace sim::clock