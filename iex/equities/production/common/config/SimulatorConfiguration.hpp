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
    // Each gateway the venue names listens on a port of its own, on the order entry's host.
    unsigned short gatewaymakerbasic_port;
    unsigned short gatewaytakerbasic_port;
    Endpoint tops_feed_a;
    Endpoint tops_feed_b;
    Endpoint deep_feed_a;
    Endpoint deep_feed_b;
    Endpoint deepplus_feed_a;
    Endpoint deepplus_feed_b;
    std::string deepsnap_replay_host;   // the interface its clients dial
    unsigned short deepsnap_replay_port;
    std::string topssnap_replay_host;   // the interface its clients dial
    unsigned short topssnap_replay_port;
    std::string deepplussnap_replay_host;   // the interface its clients dial
    unsigned short deepplussnap_replay_port;
    std::string deepgapfill_replay_host;   // the interface its clients dial
    unsigned short deepgapfill_replay_port;
    std::string topsgapfill_replay_host;   // the interface its clients dial
    unsigned short topsgapfill_replay_port;
    std::string deepplusgapfill_replay_host;   // the interface its clients dial
    unsigned short deepplusgapfill_replay_port;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_sequencer_gatewaymakerbasic_link;
    Endpoint to_sequencer_gatewaytakerbasic_link;
    Endpoint from_operations_link;
    Endpoint from_listing_link;
    Endpoint from_store_link;
    Endpoint sequenced_link;
    Endpoint to_clients_gatewaymakerbasic_link;
    Endpoint to_clients_gatewaytakerbasic_link;
    Endpoint to_deep_link;
    Endpoint to_tops_link;
    Endpoint to_deepplus_link;
    Endpoint to_deepsnap_link;
    Endpoint to_topssnap_link;
    Endpoint to_deepplussnap_link;
    Endpoint to_deepgapfill_link;
    Endpoint to_topsgapfill_link;
    Endpoint to_deepplusgapfill_link;
    Endpoint to_exchangestate_sequencer_link;
    Endpoint to_exchangestate_engine_link;
    Endpoint from_exchangestate_link;
    Endpoint to_makerbasic_link;
    Endpoint from_makerbasic_link;
    Endpoint to_takerbasic_link;
    Endpoint from_takerbasic_link;
    // What the settings give each change of the trading day, as written: the seconds after a served venue
    // starts that it is asked for, off, or another change's key and seconds after or before it.
    std::array<std::string, 13> day_given;
    // Those resolved, once, as the venue starts: the seconds each change is asked for, and whether it is off.
    std::array<int, 13> day_at{};
    std::array<bool, 13> day_off{};
    int rules_iexlisted_extension_seconds;   // how long the Extension timer waits: 300 at the venue, shortened with this day
    int rules_iexlisted_extension_within;   // and within how many seconds past that it fires at random
    int rules_iexlisted_indication_seconds;   // how long the Indication timer waits
    int rules_iexlisted_indication_within;   // and within how many seconds past that it fires at random
    int rules_iexlisted_attempt_seconds;   // how long the Attempt timer waits
    int rules_iexlisted_attempt_within;   // and within how many seconds past that it fires at random
    int price_band_window_seconds;   // the seconds the reference is the mean of the book's trades over: 300 at the venue, shortened with this day
    int price_band_hold_seconds;   // the least seconds a reference stands before it moves: 30 at the venue, shortened with this day
    int price_band_limit_state_seconds;   // the seconds a Limit State lasts before trading is paused: 15 at the venue, shortened with this day
    // The exchange state: the directory it keeps each trading day's exchange state in, none where empty, and the day it takes back, YYYYMMDD; empty for the previous trading day.
    std::string exchange_state_directory;
    std::string exchange_state_from;
    // The instruments the venue's store lists: the file it loads, and on each board the symbols it selects, in order.
    std::string instruments_file;
    std::array<std::string, 2> instruments_select;
    std::string recording_directory;
    // The engine's own book: the file it is also written to, none where empty, and when the day asks for it.
    std::string book_dump;
    std::string book_every;
    // The port the venue's market operations reads a supervisor on, which asks it to break a match; none where 0.
    int supervisor_port;
    // The gateways' backlog limit, over each one's declared limit; 0 keeps the declared ones.
    int backlog_limit;
    // The port the listing market reads an operator's trading actions on (halt.sh); none where 0.
    int listing_port;
    // How the venue keeps time: its mode, the time of day its day starts at, the zone that is in, and its speed.
    std::string clock_mode;
    std::string clock_start;
    std::string clock_zone;
    int clock_speed;   // how many times as fast as the wall clock the venue's time runs
    int clock_tick_milliseconds;   // how often the venue's time is sent its engine
};

// Each change of the trading day's key in the [schedule] settings, in the order the day declares them.
inline constexpr std::array<std::string_view, 13> day_keys{ { "preopen", "iexlisted.openinglockin", "iexlisted.openinglockout", "iexlisted.open", "noniexlisted.open", "iexlisted.halt", "iexlisted.accept", "iexlisted.resume", "iexlisted.preclose", "iexlisted.closinglockout", "iexlisted.close", "noniexlisted.close", "end" } };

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
    const std::string forms = "a time is the seconds after the day starts, a time of day HH:MM or HH:MM:SS, off, or another [schedule] key and the seconds after or before it, apart from the key: <key> + <seconds>, <key> - <seconds>";
    const auto refuse = [&](std::size_t change, const std::string& why) {
        throw std::runtime_error("[schedule] " + std::string(keys[change]) + " = " + given[change] + ": " + why);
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
        if (from[change] == none) refuse(change, (name.empty() ? std::string("it is given nothing") : "no [schedule] key is named " + std::string(name)) + "; " + forms);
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
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(9201))
        ("gateway-makerbasic.port", po::value<unsigned short>(&c.gatewaymakerbasic_port)->default_value(9211))
        ("gateway-takerbasic.port", po::value<unsigned short>(&c.gatewaytakerbasic_port)->default_value(9212))
        ("feed-tops-a.group", po::value<std::string>(&c.tops_feed_a.host)->default_value("233.54.12.21"))
        ("feed-tops-a.port", po::value<unsigned short>(&c.tops_feed_a.port)->default_value(10201))
        ("feed-tops-b.group", po::value<std::string>(&c.tops_feed_b.host)->default_value("233.54.12.31"))
        ("feed-tops-b.port", po::value<unsigned short>(&c.tops_feed_b.port)->default_value(10211))
        ("feed-deep-a.group", po::value<std::string>(&c.deep_feed_a.host)->default_value("233.54.12.22"))
        ("feed-deep-a.port", po::value<unsigned short>(&c.deep_feed_a.port)->default_value(10202))
        ("feed-deep-b.group", po::value<std::string>(&c.deep_feed_b.host)->default_value("233.54.12.32"))
        ("feed-deep-b.port", po::value<unsigned short>(&c.deep_feed_b.port)->default_value(10212))
        ("feed-deepplus-a.group", po::value<std::string>(&c.deepplus_feed_a.host)->default_value("233.54.12.23"))
        ("feed-deepplus-a.port", po::value<unsigned short>(&c.deepplus_feed_a.port)->default_value(10203))
        ("feed-deepplus-b.group", po::value<std::string>(&c.deepplus_feed_b.host)->default_value("233.54.12.33"))
        ("feed-deepplus-b.port", po::value<unsigned short>(&c.deepplus_feed_b.port)->default_value(10213))
        ("replay-deepsnap.host", po::value<std::string>(&c.deepsnap_replay_host)->default_value("127.0.0.1"))
        ("replay-deepsnap.port", po::value<unsigned short>(&c.deepsnap_replay_port)->default_value(11579))
        ("replay-topssnap.host", po::value<std::string>(&c.topssnap_replay_host)->default_value("127.0.0.1"))
        ("replay-topssnap.port", po::value<unsigned short>(&c.topssnap_replay_port)->default_value(11580))
        ("replay-deepplussnap.host", po::value<std::string>(&c.deepplussnap_replay_host)->default_value("127.0.0.1"))
        ("replay-deepplussnap.port", po::value<unsigned short>(&c.deepplussnap_replay_port)->default_value(11581))
        ("replay-deepgapfill.host", po::value<std::string>(&c.deepgapfill_replay_host)->default_value("127.0.0.1"))
        ("replay-deepgapfill.port", po::value<unsigned short>(&c.deepgapfill_replay_port)->default_value(11582))
        ("replay-topsgapfill.host", po::value<std::string>(&c.topsgapfill_replay_host)->default_value("127.0.0.1"))
        ("replay-topsgapfill.port", po::value<unsigned short>(&c.topsgapfill_replay_port)->default_value(11583))
        ("replay-deepplusgapfill.host", po::value<std::string>(&c.deepplusgapfill_replay_host)->default_value("127.0.0.1"))
        ("replay-deepplusgapfill.port", po::value<unsigned short>(&c.deepplusgapfill_replay_port)->default_value(11584))
        ("link-to_sequencer_gatewaymakerbasic.host", po::value<std::string>(&c.to_sequencer_gatewaymakerbasic_link.host)->default_value("sequencer"))
        ("link-to_sequencer_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_sequencer_gatewaymakerbasic_link.port)->default_value(19000))
        ("link-to_sequencer_gatewaytakerbasic.host", po::value<std::string>(&c.to_sequencer_gatewaytakerbasic_link.host)->default_value("sequencer"))
        ("link-to_sequencer_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_sequencer_gatewaytakerbasic_link.port)->default_value(19001))
        ("link-from_operations.host", po::value<std::string>(&c.from_operations_link.host)->default_value("sequencer"))
        ("link-from_operations.port", po::value<unsigned short>(&c.from_operations_link.port)->default_value(19002))
        ("link-from_listing.host", po::value<std::string>(&c.from_listing_link.host)->default_value("sequencer"))
        ("link-from_listing.port", po::value<unsigned short>(&c.from_listing_link.port)->default_value(19003))
        ("link-from_store.host", po::value<std::string>(&c.from_store_link.host)->default_value("sequencer"))
        ("link-from_store.port", po::value<unsigned short>(&c.from_store_link.port)->default_value(19004))
        ("link-sequenced.host", po::value<std::string>(&c.sequenced_link.host)->default_value("engine"))
        ("link-sequenced.port", po::value<unsigned short>(&c.sequenced_link.port)->default_value(19005))
        ("link-to_clients_gatewaymakerbasic.host", po::value<std::string>(&c.to_clients_gatewaymakerbasic_link.host)->default_value("gatewaymakerbasic"))
        ("link-to_clients_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_clients_gatewaymakerbasic_link.port)->default_value(19006))
        ("link-to_clients_gatewaytakerbasic.host", po::value<std::string>(&c.to_clients_gatewaytakerbasic_link.host)->default_value("gatewaytakerbasic"))
        ("link-to_clients_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_clients_gatewaytakerbasic_link.port)->default_value(19007))
        ("link-to_deep.host", po::value<std::string>(&c.to_deep_link.host)->default_value("deep"))
        ("link-to_deep.port", po::value<unsigned short>(&c.to_deep_link.port)->default_value(19008))
        ("link-to_tops.host", po::value<std::string>(&c.to_tops_link.host)->default_value("tops"))
        ("link-to_tops.port", po::value<unsigned short>(&c.to_tops_link.port)->default_value(19009))
        ("link-to_deepplus.host", po::value<std::string>(&c.to_deepplus_link.host)->default_value("deepplus"))
        ("link-to_deepplus.port", po::value<unsigned short>(&c.to_deepplus_link.port)->default_value(19010))
        ("link-to_deepsnap.host", po::value<std::string>(&c.to_deepsnap_link.host)->default_value("deepsnap"))
        ("link-to_deepsnap.port", po::value<unsigned short>(&c.to_deepsnap_link.port)->default_value(19011))
        ("link-to_topssnap.host", po::value<std::string>(&c.to_topssnap_link.host)->default_value("topssnap"))
        ("link-to_topssnap.port", po::value<unsigned short>(&c.to_topssnap_link.port)->default_value(19012))
        ("link-to_deepplussnap.host", po::value<std::string>(&c.to_deepplussnap_link.host)->default_value("deepplussnap"))
        ("link-to_deepplussnap.port", po::value<unsigned short>(&c.to_deepplussnap_link.port)->default_value(19013))
        ("link-to_deepgapfill.host", po::value<std::string>(&c.to_deepgapfill_link.host)->default_value("deepgapfill"))
        ("link-to_deepgapfill.port", po::value<unsigned short>(&c.to_deepgapfill_link.port)->default_value(19014))
        ("link-to_topsgapfill.host", po::value<std::string>(&c.to_topsgapfill_link.host)->default_value("topsgapfill"))
        ("link-to_topsgapfill.port", po::value<unsigned short>(&c.to_topsgapfill_link.port)->default_value(19015))
        ("link-to_deepplusgapfill.host", po::value<std::string>(&c.to_deepplusgapfill_link.host)->default_value("deepplusgapfill"))
        ("link-to_deepplusgapfill.port", po::value<unsigned short>(&c.to_deepplusgapfill_link.port)->default_value(19016))
        ("link-to_exchangestate_sequencer.host", po::value<std::string>(&c.to_exchangestate_sequencer_link.host)->default_value("exchangestate"))
        ("link-to_exchangestate_sequencer.port", po::value<unsigned short>(&c.to_exchangestate_sequencer_link.port)->default_value(19017))
        ("link-to_exchangestate_engine.host", po::value<std::string>(&c.to_exchangestate_engine_link.host)->default_value("exchangestate"))
        ("link-to_exchangestate_engine.port", po::value<unsigned short>(&c.to_exchangestate_engine_link.port)->default_value(19018))
        ("link-from_exchangestate.host", po::value<std::string>(&c.from_exchangestate_link.host)->default_value("sequencer"))
        ("link-from_exchangestate.port", po::value<unsigned short>(&c.from_exchangestate_link.port)->default_value(19019))
        ("link-to_makerbasic.host", po::value<std::string>(&c.to_makerbasic_link.host)->default_value("makerbasic"))
        ("link-to_makerbasic.port", po::value<unsigned short>(&c.to_makerbasic_link.port)->default_value(19020))
        ("link-from_makerbasic.host", po::value<std::string>(&c.from_makerbasic_link.host)->default_value("gatewaymakerbasic"))
        ("link-from_makerbasic.port", po::value<unsigned short>(&c.from_makerbasic_link.port)->default_value(19021))
        ("link-to_takerbasic.host", po::value<std::string>(&c.to_takerbasic_link.host)->default_value("takerbasic"))
        ("link-to_takerbasic.port", po::value<unsigned short>(&c.to_takerbasic_link.port)->default_value(19022))
        ("link-from_takerbasic.host", po::value<std::string>(&c.from_takerbasic_link.host)->default_value("gatewaytakerbasic"))
        ("link-from_takerbasic.port", po::value<unsigned short>(&c.from_takerbasic_link.port)->default_value(19023))
        ("schedule.preopen", po::value<std::string>(&c.day_given[0])->default_value("0"))
        ("schedule.iexlisted.openinglockin", po::value<std::string>(&c.day_given[1])->default_value("27"))
        ("schedule.iexlisted.openinglockout", po::value<std::string>(&c.day_given[2])->default_value("29"))
        ("schedule.iexlisted.open", po::value<std::string>(&c.day_given[3])->default_value("30"))
        ("schedule.noniexlisted.open", po::value<std::string>(&c.day_given[4])->default_value("30"))
        ("schedule.iexlisted.halt", po::value<std::string>(&c.day_given[5])->default_value("120"))
        ("schedule.iexlisted.accept", po::value<std::string>(&c.day_given[6])->default_value("135"))
        ("schedule.iexlisted.resume", po::value<std::string>(&c.day_given[7])->default_value("150"))
        ("schedule.iexlisted.preclose", po::value<std::string>(&c.day_given[8])->default_value("240"))
        ("schedule.iexlisted.closinglockout", po::value<std::string>(&c.day_given[9])->default_value("269"))
        ("schedule.iexlisted.close", po::value<std::string>(&c.day_given[10])->default_value("270"))
        ("schedule.noniexlisted.close", po::value<std::string>(&c.day_given[11])->default_value("270"))
        ("schedule.end", po::value<std::string>(&c.day_given[12])->default_value("300"))
        ("rules.iexlisted.extension-seconds", po::value<int>(&c.rules_iexlisted_extension_seconds)->default_value(3))
        ("rules.iexlisted.extension-within", po::value<int>(&c.rules_iexlisted_extension_within)->default_value(0))
        ("rules.iexlisted.indication-seconds", po::value<int>(&c.rules_iexlisted_indication_seconds)->default_value(1))
        ("rules.iexlisted.indication-within", po::value<int>(&c.rules_iexlisted_indication_within)->default_value(0))
        ("rules.iexlisted.attempt-seconds", po::value<int>(&c.rules_iexlisted_attempt_seconds)->default_value(1))
        ("rules.iexlisted.attempt-within", po::value<int>(&c.rules_iexlisted_attempt_within)->default_value(0))
        ("price-bands.window-seconds", po::value<int>(&c.price_band_window_seconds)->default_value(3))
        ("price-bands.hold-seconds", po::value<int>(&c.price_band_hold_seconds)->default_value(1))
        ("price-bands.limit-state-seconds", po::value<int>(&c.price_band_limit_state_seconds)->default_value(1))
        ("clock.tick-milliseconds", po::value<int>(&c.clock_tick_milliseconds)->default_value(1000))
        ("exchange-state.directory", po::value<std::string>(&c.exchange_state_directory)->default_value("exchange-state"))
        ("exchange-state.from", po::value<std::string>(&c.exchange_state_from)->default_value(""))
        ("instruments.file", po::value<std::string>(&c.instruments_file)->default_value("../../instruments/Iex.IexEquities.ini"))
        ("instruments.iexlisted", po::value<std::string>(&c.instruments_select[0])->default_value("ZEXIT ZIEXT ZXIET"))
        ("instruments.noniexlisted", po::value<std::string>(&c.instruments_select[1])->default_value("ZJZZT"))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("book.dump", po::value<std::string>(&c.book_dump)->default_value(""))
        ("book.every", po::value<std::string>(&c.book_every)->default_value("none"))
        ("supervisor.port", po::value<int>(&c.supervisor_port)->default_value(0))
        ("backlog.limit", po::value<int>(&c.backlog_limit)->default_value(0))
        ("listing.port", po::value<int>(&c.listing_port)->default_value(0))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("00:00:00"))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("America/New_York"));

    std::string path = "simulator.ini";
    for (int i = 1; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--config") path = argv[i + 1];

    po::variables_map vm;
    std::ifstream file(path);

    // A key the file leaves out takes the default declared above, and so does every key when
    // there is no file at all: store is what writes those defaults in, so it is always called.
    std::istringstream nothing;
    const auto parsed = file ? po::parse_config_file(file, options, /*allow_unregistered*/true)
                             : po::parse_config_file(nothing, options, /*allow_unregistered*/true);
    po::store(parsed, vm);
    po::notify(vm);
    // The trading day's times, resolved to seconds or refused by name before anything starts.
    // The venue's clock, as the settings say, set before anything is stamped.
    try {
        for (const auto& given : parsed.options) { if (given.unregistered && given.string_key.rfind("day.", 0) == 0) { throw std::runtime_error("[day] " + given.string_key.substr(4) + ": the trading day is the venue's [schedule], which each engine's sequencer puts in order; a [day] is no longer read"); } }
        for (const auto& given : parsed.options) { if (given.unregistered && given.string_key.rfind("backlog.", 0) == 0) { throw std::runtime_error("[backlog] " + given.string_key.substr(8) + " is not a setting; [backlog] states limit alone"); } }   // checked by name
        if (c.backlog_limit < 0 || c.backlog_limit == 1) { throw std::runtime_error("[backlog] limit is " + std::to_string(c.backlog_limit) + ": the most messages a gateway holds before it is busy is 0, for each gateway's declared limit, or a whole number from 2"); }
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
