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

namespace sim {

struct Endpoint { std::string host; unsigned short port; };

struct RuntimeConfig {
    Endpoint order_entry;
    Endpoint order_entry_nnfdirect;
    // The NnfDirect order entry's gateway router: where it listens over Tls, the address it names its gateway
    // by, and the certificate and key it presents - one it makes for itself where either is empty.
    Endpoint order_entry_nnfdirect_router;
    std::string order_entry_nnfdirect_router_address;
    std::string order_entry_nnfdirect_router_certificate;
    std::string order_entry_nnfdirect_router_key;
    Endpoint mtbt_feed_source1;
    Endpoint mtbt_feed_source2;
    std::string recovery_replay_host;   // the interface its clients dial
    unsigned short recovery_replay_port;
    std::string snapshot_replay_host;   // the interface its clients dial
    unsigned short snapshot_replay_port;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_sequencer_link;
    Endpoint to_sequencer_gatewaynnfdirect_link;
    Endpoint from_day_link;
    Endpoint from_operations_link;
    Endpoint from_operations_day_link;
    Endpoint from_day_operations_link;
    Endpoint sequenced_link;
    Endpoint to_clients_link;
    Endpoint to_clients_gatewaynnfdirect_link;
    Endpoint to_mtbt_link;
    Endpoint to_recovery_link;
    Endpoint to_snapshot_link;
    Endpoint to_makerbasic_link;
    Endpoint from_makerbasic_link;
    Endpoint to_takerbasic_link;
    Endpoint from_takerbasic_link;
    Endpoint to_directmaker_link;
    Endpoint from_directmaker_link;
    // What the settings give each change of the trading day, as written: the seconds after a served venue
    // starts that it is asked for, off, or another change's key and seconds after or before it.
    std::array<std::string, 10> day_given;
    // Those resolved, once, as the venue starts: the seconds each change is asked for, and whether it is off.
    std::array<int, 10> day_at{};
    std::array<bool, 10> day_off{};
    // And within how many seconds past that each may be asked for at random.
    std::array<int, 10> day_within;
    int price_band_period_seconds;   // the seconds each reference is the average of the book's trades of
    int price_band_stale_seconds;   // the seconds a reference stands with no trade
    int band_flexing_first_cooling_seconds;   // the seconds each of the first flexes cools off for
    int band_flexing_first_late_cooling_seconds;   // and where its conditions are met in the last half hour of trading
    int band_flexing_second_cooling_seconds;   // the seconds each of the next flexes cools off for
    int band_flexing_later_cooling_seconds;   // the seconds every later flex cools off for
    // Where a served venue keeps what carries its day on when it is started again.
    std::string restart_journal;   // every message its sequencer put in order
    std::string restart_day;   // when its day started
    std::string restart_orders;   // the numbers its gateway has given orders
    std::string recording_directory;
    // The port the venue's market operations reads a supervisor on, which asks it to break a match; none where 0.
    int supervisor_port;
    // How the venue keeps time: its mode, the time of day its day starts at, the zone that is in, and its speed.
    std::string clock_mode;
    std::string clock_start;
    std::string clock_zone;
    int clock_speed;   // how many times as fast as the wall clock the venue's time runs
};

// Each change of the trading day's key in the [day] settings, in the order the day declares them.
inline constexpr std::array<std::string_view, 10> day_keys{ { "preopen", "limitonly", "entryclose", "ordermatching", "open", "closingrangehalfhour", "closingrangewindow", "lasthalfhour", "closingrange", "close" } };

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
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(10940))
        ("order-entry-nnfdirect.host", po::value<std::string>(&c.order_entry_nnfdirect.host)->default_value("127.0.0.1"))
        ("order-entry-nnfdirect.port", po::value<unsigned short>(&c.order_entry_nnfdirect.port)->default_value(10950))
        ("order-entry-nnfdirect-router.host", po::value<std::string>(&c.order_entry_nnfdirect_router.host)->default_value("127.0.0.1"))
        ("order-entry-nnfdirect-router.port", po::value<unsigned short>(&c.order_entry_nnfdirect_router.port)->default_value(10951))
        ("order-entry-nnfdirect-router.address", po::value<std::string>(&c.order_entry_nnfdirect_router_address)->default_value("127.0.0.1"))
        ("order-entry-nnfdirect-router.certificate", po::value<std::string>(&c.order_entry_nnfdirect_router_certificate)->default_value(""))
        ("order-entry-nnfdirect-router.key", po::value<std::string>(&c.order_entry_nnfdirect_router_key)->default_value(""))
        ("feed-mtbt-source1.group", po::value<std::string>(&c.mtbt_feed_source1.host)->default_value("239.70.70.63"))
        ("feed-mtbt-source1.port", po::value<unsigned short>(&c.mtbt_feed_source1.port)->default_value(17763))
        ("feed-mtbt-source2.group", po::value<std::string>(&c.mtbt_feed_source2.host)->default_value("239.70.70.64"))
        ("feed-mtbt-source2.port", po::value<unsigned short>(&c.mtbt_feed_source2.port)->default_value(17764))
        ("replay-recovery.host", po::value<std::string>(&c.recovery_replay_host)->default_value("127.0.0.1"))
        ("replay-recovery.port", po::value<unsigned short>(&c.recovery_replay_port)->default_value(10972))
        ("replay-snapshot.host", po::value<std::string>(&c.snapshot_replay_host)->default_value("127.0.0.1"))
        ("replay-snapshot.port", po::value<unsigned short>(&c.snapshot_replay_port)->default_value(10973))
        ("link-to_sequencer.host", po::value<std::string>(&c.to_sequencer_link.host)->default_value("sequencer"))
        ("link-to_sequencer.port", po::value<unsigned short>(&c.to_sequencer_link.port)->default_value(19000))
        ("link-to_sequencer_gatewaynnfdirect.host", po::value<std::string>(&c.to_sequencer_gatewaynnfdirect_link.host)->default_value("sequencer"))
        ("link-to_sequencer_gatewaynnfdirect.port", po::value<unsigned short>(&c.to_sequencer_gatewaynnfdirect_link.port)->default_value(19001))
        ("link-from_day.host", po::value<std::string>(&c.from_day_link.host)->default_value("sequencer"))
        ("link-from_day.port", po::value<unsigned short>(&c.from_day_link.port)->default_value(19002))
        ("link-from_operations.host", po::value<std::string>(&c.from_operations_link.host)->default_value("sequencer"))
        ("link-from_operations.port", po::value<unsigned short>(&c.from_operations_link.port)->default_value(19003))
        ("link-from_operations_day.host", po::value<std::string>(&c.from_operations_day_link.host)->default_value("scheduler"))
        ("link-from_operations_day.port", po::value<unsigned short>(&c.from_operations_day_link.port)->default_value(19004))
        ("link-from_day_operations.host", po::value<std::string>(&c.from_day_operations_link.host)->default_value("operations"))
        ("link-from_day_operations.port", po::value<unsigned short>(&c.from_day_operations_link.port)->default_value(19005))
        ("link-sequenced.host", po::value<std::string>(&c.sequenced_link.host)->default_value("engine"))
        ("link-sequenced.port", po::value<unsigned short>(&c.sequenced_link.port)->default_value(19006))
        ("link-to_clients.host", po::value<std::string>(&c.to_clients_link.host)->default_value("gateway"))
        ("link-to_clients.port", po::value<unsigned short>(&c.to_clients_link.port)->default_value(19007))
        ("link-to_clients_gatewaynnfdirect.host", po::value<std::string>(&c.to_clients_gatewaynnfdirect_link.host)->default_value("gatewaynnfdirect"))
        ("link-to_clients_gatewaynnfdirect.port", po::value<unsigned short>(&c.to_clients_gatewaynnfdirect_link.port)->default_value(19008))
        ("link-to_mtbt.host", po::value<std::string>(&c.to_mtbt_link.host)->default_value("mtbt"))
        ("link-to_mtbt.port", po::value<unsigned short>(&c.to_mtbt_link.port)->default_value(19009))
        ("link-to_recovery.host", po::value<std::string>(&c.to_recovery_link.host)->default_value("recovery"))
        ("link-to_recovery.port", po::value<unsigned short>(&c.to_recovery_link.port)->default_value(19010))
        ("link-to_snapshot.host", po::value<std::string>(&c.to_snapshot_link.host)->default_value("snapshot"))
        ("link-to_snapshot.port", po::value<unsigned short>(&c.to_snapshot_link.port)->default_value(19011))
        ("link-to_makerbasic.host", po::value<std::string>(&c.to_makerbasic_link.host)->default_value("makerbasic"))
        ("link-to_makerbasic.port", po::value<unsigned short>(&c.to_makerbasic_link.port)->default_value(19012))
        ("link-from_makerbasic.host", po::value<std::string>(&c.from_makerbasic_link.host)->default_value("gateway"))
        ("link-from_makerbasic.port", po::value<unsigned short>(&c.from_makerbasic_link.port)->default_value(19013))
        ("link-to_takerbasic.host", po::value<std::string>(&c.to_takerbasic_link.host)->default_value("takerbasic"))
        ("link-to_takerbasic.port", po::value<unsigned short>(&c.to_takerbasic_link.port)->default_value(19014))
        ("link-from_takerbasic.host", po::value<std::string>(&c.from_takerbasic_link.host)->default_value("gateway"))
        ("link-from_takerbasic.port", po::value<unsigned short>(&c.from_takerbasic_link.port)->default_value(19015))
        ("link-to_directmaker.host", po::value<std::string>(&c.to_directmaker_link.host)->default_value("directmaker"))
        ("link-to_directmaker.port", po::value<unsigned short>(&c.to_directmaker_link.port)->default_value(19016))
        ("link-from_directmaker.host", po::value<std::string>(&c.from_directmaker_link.host)->default_value("gatewaynnfdirect"))
        ("link-from_directmaker.port", po::value<unsigned short>(&c.from_directmaker_link.port)->default_value(19017))
        ("day.preopen", po::value<std::string>(&c.day_given[0])->default_value("0"))
        ("day.preopen-within", po::value<int>(&c.day_within[0])->default_value(0))
        ("day.limitonly", po::value<std::string>(&c.day_given[1])->default_value("15"))
        ("day.limitonly-within", po::value<int>(&c.day_within[1])->default_value(0))
        ("day.entryclose", po::value<std::string>(&c.day_given[2])->default_value("24"))
        ("day.entryclose-within", po::value<int>(&c.day_within[2])->default_value(6))
        ("day.ordermatching", po::value<std::string>(&c.day_given[3])->default_value("30"))
        ("day.ordermatching-within", po::value<int>(&c.day_within[3])->default_value(0))
        ("day.open", po::value<std::string>(&c.day_given[4])->default_value("45"))
        ("day.open-within", po::value<int>(&c.day_within[4])->default_value(0))
        ("day.closingrangehalfhour", po::value<std::string>(&c.day_given[5])->default_value("243"))
        ("day.closingrangehalfhour-within", po::value<int>(&c.day_within[5])->default_value(0))
        ("day.closingrangewindow", po::value<std::string>(&c.day_given[6])->default_value("252"))
        ("day.closingrangewindow-within", po::value<int>(&c.day_within[6])->default_value(0))
        ("day.lasthalfhour", po::value<std::string>(&c.day_given[7])->default_value("258"))
        ("day.lasthalfhour-within", po::value<int>(&c.day_within[7])->default_value(0))
        ("day.closingrange", po::value<std::string>(&c.day_given[8])->default_value("261"))
        ("day.closingrange-within", po::value<int>(&c.day_within[8])->default_value(0))
        ("day.close", po::value<std::string>(&c.day_given[9])->default_value("276"))
        ("day.close-within", po::value<int>(&c.day_within[9])->default_value(0))
        ("price-bands.period-seconds", po::value<int>(&c.price_band_period_seconds)->default_value(30))
        ("price-bands.stale-seconds", po::value<int>(&c.price_band_stale_seconds)->default_value(900))
        ("band-flexing.first-cooling-seconds", po::value<int>(&c.band_flexing_first_cooling_seconds)->default_value(900))
        ("band-flexing.first-late-cooling-seconds", po::value<int>(&c.band_flexing_first_late_cooling_seconds)->default_value(300))
        ("band-flexing.second-cooling-seconds", po::value<int>(&c.band_flexing_second_cooling_seconds)->default_value(1800))
        ("band-flexing.later-cooling-seconds", po::value<int>(&c.band_flexing_later_cooling_seconds)->default_value(3600))
        ("restart.journal", po::value<std::string>(&c.restart_journal)->default_value("sequencer.journal"))
        ("restart.day", po::value<std::string>(&c.restart_day)->default_value("day.started"))
        ("restart.orders", po::value<std::string>(&c.restart_orders)->default_value("gateway.orders"))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("supervisor.port", po::value<int>(&c.supervisor_port)->default_value(0))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("00:00:00"))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("Asia/Kolkata"));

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
        sim::resolve_day(day_keys, c.day_given, c.day_at, c.day_off, c.clock_start);
        sim::clock::check_speed(path, c.clock_mode, c.clock_speed);   // refused by name: a whole number, 1 or more
        sim::clock::use(c.clock_mode, c.clock_start, c.clock_zone, c.clock_speed);
    }
    catch (const std::runtime_error& refused) {
        std::fprintf(stderr, "%s: %s\n", argc > 0 ? argv[0] : "simulator", refused.what());
        std::exit(1);
    }
    return c;
}

}
