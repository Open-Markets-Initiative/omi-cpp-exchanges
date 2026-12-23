#pragma once

#include <boost/program_options.hpp>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <limits>
#include <string_view>

#include "../run/Clock.hpp"
#include "../run/Calendar.hpp"

namespace sim {

struct Endpoint { std::string host; unsigned short port; };

struct RuntimeConfig {
    Endpoint order_entry;
    // The pool's 2 gateways each listen on a port of its own, on the order entry's host.
    unsigned short gateway1_port;
    unsigned short gateway2_port;
    Endpoint gtp_feed;
    std::string ntgirecovery_recovery_host;   // the interface its clients dial
    unsigned short ntgirecovery_recovery_port;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_ordercache_gateway1_link;
    Endpoint to_ordercache_gateway2_link;
    Endpoint to_sequencer_ordercache_link;
    Endpoint from_day_link;
    Endpoint sequenced_link;
    Endpoint to_clients_ordercache_link;
    Endpoint from_ordercache_gateway1_link;
    Endpoint from_ordercache_gateway2_link;
    Endpoint to_gtp_link;
    Endpoint to_ntgirecovery_link;
    Endpoint to_makerbasic_link;
    Endpoint from_makerbasic_link;
    Endpoint to_takerbasic_link;
    Endpoint from_takerbasic_link;
    // What the settings give each change of the trading day, as written: the seconds after a served venue
    // starts that it is asked for, off, or another change's key and seconds after or before it.
    std::array<std::string, 6> day_given;
    // Those resolved, once, as the venue starts: the seconds each change is asked for, and whether it is off.
    std::array<int, 6> day_at{};
    std::array<bool, 6> day_off{};
    // And within how many seconds past that each may be asked for at random.
    std::array<int, 6> day_within;
    int rules_marketorderextension_seconds;   // how long the MarketOrderExtension timer waits
    int rules_marketorderextension_within;   // and within how many seconds past that it fires at random
    int rules_extension_seconds;   // how long the Extension timer waits
    int rules_extension_within;   // and within how many seconds past that it fires at random
    int rules_aesp_seconds;   // how long the Aesp timer waits
    int rules_aesp_within;   // and within how many seconds past that it fires at random
    int rules_crossing_seconds;   // how long the Crossing timer waits
    int rules_crossing_within;   // and within how many seconds past that it fires at random
    // Where a served venue keeps what carries its day on when it is started again.
    std::string restart_journal;   // every message its sequencer put in order
    std::string restart_day;   // when its day started
    std::string restart_inputs;   // what the order cache its gateways share took in
    std::string restart_traders;   // the references each trader gave its orders
    std::string recording_directory;
    // How the venue keeps time: its mode, the time of day its day starts at, the zone that is in, and its speed.
    std::string clock_mode;
    std::string clock_start;
    std::string clock_zone;
    std::string clock_date;   // the business date, and the date of every stamp where it is stated; empty for the day's own
    int clock_speed;   // how many times as fast as the wall clock the venue's time runs
    std::string clock_day;   // "venue": each change at the venue's own time; "compressed": at the declared seconds
    std::string clock_sessions;   // the sessions the venue holds on request asked for this run, by name, apart by commas; none where empty
    int clock_tick_milliseconds;   // how often the venue's time is sent its engine
};

// Each change of the trading day's key in the [day] settings, in the order the day declares them.
inline constexpr std::array<std::string_view, 6> day_keys{ { "openingcall", "regulartrading", "closingcall", "closingcrossing", "postclose", "end" } };
// What each change is given where the settings leave it out: on the venue's own day its time of day, or off
// where the schedule states none; on the compressed day the seconds the schedule declares.
inline constexpr std::array<std::string_view, 6> day_venue{ { "07:50", "08:00", "16:30", "16:35", "16:40", "17:15" } };
inline constexpr std::array<std::string_view, 6> day_compressed{ { "0", "30", "200", "230", "270", "300" } };
// Where a change is made otherwise on request: the session asking it, empty for none, and what it is given then on
// the venue's own day and on the compressed day - where the run asks for that session ([clock] sessions).
inline constexpr std::array<std::string_view, 6> day_requested{ { "", "", "EarlyClose", "EarlyClose", "EarlyClose", "EarlyClose" } };
inline constexpr std::array<std::string_view, 6> day_requested_venue{ { "", "", "12:30", "12:35", "12:40", "13:15" } };
inline constexpr std::array<std::string_view, 6> day_requested_compressed{ { "", "", "120", "150", "190", "220" } };

// The sessions a run asks the venue to hold on request ([clock] sessions): names apart by commas, each one some change of
// the day is made otherwise for - a name none is, refused by name. The next name off the front of `rest`, trimmed.
inline std::string_view next_session(std::string_view& rest) {
    const auto comma = rest.find(',');
    std::string_view one = rest.substr(0, comma);
    rest = comma == std::string_view::npos ? std::string_view{} : rest.substr(comma + 1);
    while (!one.empty() && (one.front() == ' ' || one.front() == '\t')) one.remove_prefix(1);
    while (!one.empty() && (one.back() == ' ' || one.back() == '\t')) one.remove_suffix(1);
    return one;
}

// Is the session named asked for?
inline bool session_asked(std::string_view sessions, std::string_view name) {
    while (!sessions.empty()) {
        if (next_session(sessions) == name) return true;
    }
    return false;
}

// Is each session asked for one some change is made otherwise for? Refused by name where not.
template <std::size_t Count>
inline void sessions_asked(std::string_view sessions, const std::array<std::string_view, Count>& requested) {
    while (!sessions.empty()) {
        const std::string_view one = next_session(sessions);
        bool known = one.empty();
        for (const auto& each : requested) known = known || each == one;
        if (!known) {
            std::string held;
            for (const auto& each : requested) {
                if (!each.empty() && held.find(each) == std::string::npos) held += (held.empty() ? "" : ", ") + std::string(each);
            }
            throw std::runtime_error("[clock] sessions names " + std::string(one) + ", which the venue holds on no request; it holds " + held);
        }
    }
}
// What each change of the day is given where the settings leave it out ([day] keys empty in `given`), by the [clock]
// day `day` and the sessions the run asks the venue to hold on request, `sessions`: on the venue's own day its time
// of day, on the compressed day the seconds it declares - a change a session asked for is given the session's instead.
// A session no change is made otherwise for, or a day neither of the two, is refused by name. The [clock] `start` left
// empty is the declared one, 05:05, or where a session asked starts the day otherwise, that session's start.
inline void choose_day(std::array<std::string, 6>& given, std::string& start, std::string_view day, std::string_view sessions) {
    sim::sessions_asked(sessions, day_requested);
    if (start.empty()) {
        start = "05:05";
    }
    if (day != "venue" && day != "compressed") {
        throw std::runtime_error("[clock] day '" + std::string(day) + "' is neither \"venue\", each change at the venue's own time, nor \"compressed\", at the declared seconds");
    }
    for (std::size_t at = 0; at < given.size(); ++at) {
        if (given[at].empty()) {
            const bool asked = !day_requested[at].empty() && sim::session_asked(sessions, day_requested[at]);
            given[at] = std::string(day == "venue" ? (asked ? day_requested_venue[at] : day_venue[at]) : (asked ? day_requested_compressed[at] : day_compressed[at]));
        }
    }
}


// The trading day's times as the settings give them, one a change: the seconds after a served venue starts that
// it is asked for; a time of day, HH:MM or HH:MM:SS, the seconds after the [clock] start `start` it falls - where the
// venue's day ends at the [clock] end `end`, on or before its start as a time of day, a time before the start is on the
// next calendar day, inside the day from start to end (a time that is both the start and the end of a whole day's
// window is its start: a change at its end is given in seconds); off, and
// it is not asked for this run; or another change's key and the seconds after or before it, apart from the key -
// "end - 10", "preopen + 5" - or the key alone, for the same time. Each is resolved here, once, to seconds. Anything
// else is refused, naming the key and what it was given: a name no change has, changes timed from each other round a
// circle, a change timed from one that is off, or a time before the day starts.
template <std::size_t Count>
inline void resolve_day(const std::array<std::string_view, Count>& keys, const std::array<std::string, Count>& given,
                        std::array<int, Count>& at, std::array<bool, Count>& off, std::string_view start, std::string_view end) {
    constexpr std::size_t none = Count;          // timed from no other change: seconds after the day starts
    std::array<std::size_t, Count> from{};       // the change each is timed from, or none
    std::array<long long, Count> seconds{};      // and the seconds after it, or before it where less than 0
    const std::string forms = "a time is the seconds after the day starts, a time of day HH:MM or HH:MM:SS, off, or another [day] key and the seconds after or before it, apart from the key: <key> + <seconds>, <key> - <seconds>";
    const auto refuse = [&](std::size_t change, const std::string& why) {
        throw std::runtime_error("[day] " + std::string(keys[change]) + " = " + given[change] + ": " + why);
    };
    const auto trimmed = [](std::string_view text) {
        while (!text.empty() && (text.front() == ' ' || text.front() == '\t')) text.remove_prefix(1);
        while (!text.empty() && (text.back() == ' ' || text.back() == '\t')) text.remove_suffix(1);
        return text;
    };
    const auto time_of_day = [](std::string_view text, long long& read) {   // HH:MM or HH:MM:SS, as seconds after midnight
        long long parts[3] = { 0, 0, 0 };
        std::size_t part = 0, figures = 0;
        for (const char figure : text) {
            if (figure == ':') {
                if (figures == 0 || ++part > 2) return false;
                figures = 0;
            } else if (figure >= '0' && figure <= '9' && figures < 2) {
                parts[part] = parts[part] * 10 + (figure - '0');
                ++figures;
            } else {
                return false;
            }
        }
        if (part == 0 || figures == 0 || parts[0] > 23 || parts[1] > 59 || parts[2] > 59) return false;
        read = parts[0] * 3600 + parts[1] * 60 + parts[2];
        return true;
    };
    const auto digits = [](std::string_view text, long long& read) {   // seconds, as at most nine digits
        if (text.empty() || text.size() > 9) return false;
        read = 0;
        for (const char digit : text) {
            if (digit < '0' || digit > '9') return false;
            read = read * 10 + (digit - '0');
        }
        return true;
    };

    // what each says: off, seconds, or the change it is timed from and the seconds after or before it
    for (std::size_t change = 0; change < Count; ++change) {
        const std::string_view text = trimmed(given[change]);
        from[change] = none;
        off[change] = text == "off";
        if (off[change] || digits(text, seconds[change])) continue;
        if (text.find(':') != std::string_view::npos) {   // a time of day: the seconds after the day's [clock] start
            long long begins = 0;
            if (!time_of_day(text, seconds[change])) refuse(change, "a time of day is HH:MM or HH:MM:SS");
            if (!time_of_day(start, begins)) refuse(change, "a time of day is read from the [clock] start, and that is '" + std::string(start) + "', no time of day");
            if (!end.empty()) {   // the day's window, from its start to its end, past midnight where the end is at or before the start
                long long ends = 0;
                if (!time_of_day(end, ends)) refuse(change, "a time of day is read against the [clock] end, and that is '" + std::string(end) + "', no time of day");
                const long long length = (ends - begins + 86400 - 1) % 86400 + 1;
                seconds[change] = (seconds[change] - begins + 86400) % 86400;
                if (seconds[change] > length) refuse(change, "that is outside the day, from [clock] start " + std::string(start) + " to [clock] end " + std::string(end));
                continue;
            }
            if (seconds[change] < begins) refuse(change, "that is before the day starts, at [clock] start " + std::string(start) + "; a day running past midnight is timed in seconds");
            seconds[change] -= begins;
            continue;
        }
        if (text.size() > 1 && text.front() == '-' && digits(text.substr(1), seconds[change])) refuse(change, "a time is 0 or more seconds after the day starts");
        const auto apart = text.find_first_of(" \t");
        const std::string_view name = text.substr(0, apart);
        for (std::size_t key = 0; key < Count; ++key) {
            if (keys[key] == name) from[change] = key;
        }
        if (from[change] == none) refuse(change, (name.empty() ? std::string("it is given nothing") : "no [day] key is named " + std::string(name)) + "; " + forms);
        if (from[change] == change) refuse(change, "it is timed from itself");
        seconds[change] = 0;   // the key alone: the same time
        if (apart == std::string_view::npos) continue;
        const std::string_view rest = trimmed(text.substr(apart));
        if (rest.empty() || (rest.front() != '+' && rest.front() != '-') || !digits(trimmed(rest.substr(1)), seconds[change])) refuse(change, forms);
        if (rest.front() == '-') seconds[change] = -seconds[change];
    }

    // each followed back through the changes it is timed from to one that is not, then resolved on the way out
    std::array<char, Count> state{};   // 0 not yet, 1 being followed, 2 resolved
    for (std::size_t change = 0; change < Count; ++change) {
        std::array<std::size_t, Count> chain{};
        std::size_t length = 0;
        std::size_t back = change;
        while (state[back] != 2 && !off[back] && from[back] != none) {
            if (state[back] == 1) {   // round a circle: named from where it closes
                std::string circle;
                bool in = false;
                for (std::size_t link = 0; link < length; ++link) {
                    in = in || chain[link] == back;
                    if (in) circle += std::string(keys[chain[link]]) + " -> ";
                }
                refuse(back, "it is timed round a circle, " + circle + std::string(keys[back]));
            }
            state[back] = 1;
            chain[length++] = back;
            back = from[back];
        }
        if (off[back]) {
            if (length > 0) refuse(chain[length - 1], std::string(keys[back]) + " is off");
            at[back] = 0;
            state[back] = 2;
            continue;
        }
        if (state[back] != 2) {
            at[back] = static_cast<int>(seconds[back]);
            state[back] = 2;
        }
        for (std::size_t link = length; link-- > 0;) {
            const long long resolved = at[from[chain[link]]] + seconds[chain[link]];
            if (resolved < 0) refuse(chain[link], "that is " + std::to_string(resolved) + " seconds, before the day starts");
            if (resolved > std::numeric_limits<int>::max()) refuse(chain[link], "that is " + std::to_string(resolved) + " seconds, more than a day can be");
            at[chain[link]] = static_cast<int>(resolved);
            state[chain[link]] = 2;
        }
    }
}

// The same, for a venue declaring no [clock] end: its day does not cross midnight, its times of day on the day it starts.
template <std::size_t Count>
inline void resolve_day(const std::array<std::string_view, Count>& keys, const std::array<std::string, Count>& given,
                        std::array<int, Count>& at, std::array<bool, Count>& off, std::string_view start) {
    resolve_day(keys, given, at, off, start, std::string_view{});
}

// Parse [--config <file>] (default simulator.ini); missing file / keys keep the generated defaults.
inline RuntimeConfig load_config(int argc, char** argv) {
    namespace po = boost::program_options;
    RuntimeConfig c;

    po::options_description options("simulator");
    options.add_options()
        ("order-entry.host", po::value<std::string>(&c.order_entry.host)->default_value("127.0.0.1"))
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(16101))
        ("gateway-1.port", po::value<unsigned short>(&c.gateway1_port)->default_value(16111))
        ("gateway-2.port", po::value<unsigned short>(&c.gateway2_port)->default_value(16112))
        ("feed-gtp.group", po::value<std::string>(&c.gtp_feed.host)->default_value("239.70.71.12"))
        ("feed-gtp.port", po::value<unsigned short>(&c.gtp_feed.port)->default_value(26012))
        ("recovery-ntgirecovery.host", po::value<std::string>(&c.ntgirecovery_recovery_host)->default_value("127.0.0.1"))
        ("recovery-ntgirecovery.port", po::value<unsigned short>(&c.ntgirecovery_recovery_port)->default_value(16131))
        ("link-to_ordercache_gateway1.host", po::value<std::string>(&c.to_ordercache_gateway1_link.host)->default_value("ordercache"))
        ("link-to_ordercache_gateway1.port", po::value<unsigned short>(&c.to_ordercache_gateway1_link.port)->default_value(19000))
        ("link-to_ordercache_gateway2.host", po::value<std::string>(&c.to_ordercache_gateway2_link.host)->default_value("ordercache"))
        ("link-to_ordercache_gateway2.port", po::value<unsigned short>(&c.to_ordercache_gateway2_link.port)->default_value(19001))
        ("link-to_sequencer_ordercache.host", po::value<std::string>(&c.to_sequencer_ordercache_link.host)->default_value("sequencer"))
        ("link-to_sequencer_ordercache.port", po::value<unsigned short>(&c.to_sequencer_ordercache_link.port)->default_value(19002))
        ("link-from_day.host", po::value<std::string>(&c.from_day_link.host)->default_value("sequencer"))
        ("link-from_day.port", po::value<unsigned short>(&c.from_day_link.port)->default_value(19003))
        ("link-sequenced.host", po::value<std::string>(&c.sequenced_link.host)->default_value("engine"))
        ("link-sequenced.port", po::value<unsigned short>(&c.sequenced_link.port)->default_value(19004))
        ("link-to_clients_ordercache.host", po::value<std::string>(&c.to_clients_ordercache_link.host)->default_value("ordercache"))
        ("link-to_clients_ordercache.port", po::value<unsigned short>(&c.to_clients_ordercache_link.port)->default_value(19005))
        ("link-from_ordercache_gateway1.host", po::value<std::string>(&c.from_ordercache_gateway1_link.host)->default_value("gateway1"))
        ("link-from_ordercache_gateway1.port", po::value<unsigned short>(&c.from_ordercache_gateway1_link.port)->default_value(19006))
        ("link-from_ordercache_gateway2.host", po::value<std::string>(&c.from_ordercache_gateway2_link.host)->default_value("gateway2"))
        ("link-from_ordercache_gateway2.port", po::value<unsigned short>(&c.from_ordercache_gateway2_link.port)->default_value(19007))
        ("link-to_gtp.host", po::value<std::string>(&c.to_gtp_link.host)->default_value("gtp"))
        ("link-to_gtp.port", po::value<unsigned short>(&c.to_gtp_link.port)->default_value(19008))
        ("link-to_ntgirecovery.host", po::value<std::string>(&c.to_ntgirecovery_link.host)->default_value("ntgirecovery"))
        ("link-to_ntgirecovery.port", po::value<unsigned short>(&c.to_ntgirecovery_link.port)->default_value(19009))
        ("link-to_makerbasic.host", po::value<std::string>(&c.to_makerbasic_link.host)->default_value("makerbasic"))
        ("link-to_makerbasic.port", po::value<unsigned short>(&c.to_makerbasic_link.port)->default_value(19010))
        ("link-from_makerbasic.host", po::value<std::string>(&c.from_makerbasic_link.host)->default_value("gateway1"))
        ("link-from_makerbasic.port", po::value<unsigned short>(&c.from_makerbasic_link.port)->default_value(19011))
        ("link-to_takerbasic.host", po::value<std::string>(&c.to_takerbasic_link.host)->default_value("takerbasic"))
        ("link-to_takerbasic.port", po::value<unsigned short>(&c.to_takerbasic_link.port)->default_value(19012))
        ("link-from_takerbasic.host", po::value<std::string>(&c.from_takerbasic_link.host)->default_value("gateway2"))
        ("link-from_takerbasic.port", po::value<unsigned short>(&c.from_takerbasic_link.port)->default_value(19013))
        ("day.openingcall", po::value<std::string>(&c.day_given[0])->default_value(""))
        ("day.openingcall-within", po::value<int>(&c.day_within[0])->default_value(0))
        ("day.regulartrading", po::value<std::string>(&c.day_given[1])->default_value(""))
        ("day.regulartrading-within", po::value<int>(&c.day_within[1])->default_value(30))
        ("day.closingcall", po::value<std::string>(&c.day_given[2])->default_value(""))
        ("day.closingcall-within", po::value<int>(&c.day_within[2])->default_value(0))
        ("day.closingcrossing", po::value<std::string>(&c.day_given[3])->default_value(""))
        ("day.closingcrossing-within", po::value<int>(&c.day_within[3])->default_value(30))
        ("day.postclose", po::value<std::string>(&c.day_given[4])->default_value(""))
        ("day.postclose-within", po::value<int>(&c.day_within[4])->default_value(0))
        ("day.end", po::value<std::string>(&c.day_given[5])->default_value(""))
        ("day.end-within", po::value<int>(&c.day_within[5])->default_value(0))
        ("rules.marketorderextension-seconds", po::value<int>(&c.rules_marketorderextension_seconds)->default_value(120))
        ("rules.marketorderextension-within", po::value<int>(&c.rules_marketorderextension_within)->default_value(30))
        ("rules.extension-seconds", po::value<int>(&c.rules_extension_seconds)->default_value(300))
        ("rules.extension-within", po::value<int>(&c.rules_extension_within)->default_value(30))
        ("rules.aesp-seconds", po::value<int>(&c.rules_aesp_seconds)->default_value(300))
        ("rules.aesp-within", po::value<int>(&c.rules_aesp_within)->default_value(30))
        ("rules.crossing-seconds", po::value<int>(&c.rules_crossing_seconds)->default_value(300))
        ("rules.crossing-within", po::value<int>(&c.rules_crossing_within)->default_value(0))
        ("clock.tick-milliseconds", po::value<int>(&c.clock_tick_milliseconds)->default_value(1000))
        ("restart.journal", po::value<std::string>(&c.restart_journal)->default_value("sequencer.journal"))
        ("restart.day", po::value<std::string>(&c.restart_day)->default_value("day.started"))
        ("restart.inputs", po::value<std::string>(&c.restart_inputs)->default_value("ordercache.inputs"))
        ("restart.traders", po::value<std::string>(&c.restart_traders)->default_value("trader.references"))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("05:05"))
        ("clock.day", po::value<std::string>(&c.clock_day)->default_value("venue"))
        ("clock.sessions", po::value<std::string>(&c.clock_sessions)->default_value(""))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("Europe/London"))
        ("clock.date", po::value<std::string>(&c.clock_date)->default_value(""));

    std::string path = "simulator.ini";
    for (int i = 1; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--config") path = argv[i + 1];

    po::variables_map vm;
    std::ifstream file(path);

    // A key the file leaves out takes the default declared above, and so does every key when
    // there is no file at all: store is what writes those defaults in, so it is always called.
    std::istringstream nothing;
    po::store(file ? po::parse_config_file(file, options, /*allow_unregistered*/true)
                  : po::parse_config_file(nothing, options, /*allow_unregistered*/true), vm);
    po::notify(vm);
    // The trading day's times, resolved to seconds or refused by name before anything starts.
    // The venue's clock, as the settings say, set before anything is stamped.
    try {
        sim::clock::check_speed(path, c.clock_mode, c.clock_speed); sim::clock::use(c.clock_mode, c.clock_start, c.clock_zone, c.clock_speed); sim::clock::date(c.clock_date, c.clock_zone, c.restart_day); c.clock_sessions = sim::calendar::held(c.clock_sessions, c.clock_day == "venue", sim::clock::business_day()); sim::choose_day(c.day_given, c.clock_start, c.clock_day, c.clock_sessions);   // the [day] keys left out: the [clock] day's
        sim::resolve_day(day_keys, c.day_given, c.day_at, c.day_off, c.clock_start);
        sim::clock::check_speed(path, c.clock_mode, c.clock_speed);   // refused by name: a whole number, 1 or more
        sim::clock::use(c.clock_mode, c.clock_start, c.clock_zone, c.clock_speed);
        sim::clock::date(c.clock_date, c.clock_zone, c.restart_day);   // the business date, and the date of the venue's time where it is stated
    }
    catch (const std::runtime_error& refused) {
        std::fprintf(stderr, "%s: %s\n", argc > 0 ? argv[0] : "simulator", refused.what());
        std::exit(1);
    }
    return c;
}

}
