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
    unsigned short gatewayreplay_port;
    unsigned short gatewayrequests_port;
    unsigned short gatewaymakersecond_port;
    unsigned short gatewaytakersecond_port;
    unsigned short gatewayfixmaker_port;
    unsigned short gatewayfixtaker_port;
    unsigned short gatewayfixmakerorders_port;
    unsigned short gatewayfixtakerorders_port;
    std::string gatewayfixmaker_target;   // where gatewayfixmakerorders is, which gatewayfixmaker dials for each of its clients
    std::string gatewayfixtaker_target;   // where gatewayfixtakerorders is, which gatewayfixtaker dials for each of its clients
    Endpoint totalview_feed_a;
    Endpoint totalview_feed_b;
    std::string glimpse_replay_host;   // the interface its clients dial
    unsigned short glimpse_replay_port;
    std::string totalviewtcp_replay_host;   // the interface its clients dial
    unsigned short totalviewtcp_replay_port;
    std::string totalviewrerequest_replay_host;   // the interface its clients dial
    unsigned short totalviewrerequest_replay_port;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_sequencera_gatewaymakerbasic_link;
    Endpoint to_sequencerb_gatewaymakerbasic_link;
    Endpoint to_sequencera_gatewaytakerbasic_link;
    Endpoint to_sequencerb_gatewaytakerbasic_link;
    Endpoint to_sequencera_gatewayreplay_link;
    Endpoint to_sequencerb_gatewayreplay_link;
    Endpoint to_sequencera_gatewayrequests_link;
    Endpoint to_sequencerb_gatewayrequests_link;
    Endpoint to_sequencera_gatewaymakersecond_link;
    Endpoint to_sequencerb_gatewaymakersecond_link;
    Endpoint to_sequencera_gatewaytakersecond_link;
    Endpoint to_sequencerb_gatewaytakersecond_link;
    Endpoint to_sequencera_gatewayfixmakerorders_link;
    Endpoint to_sequencerb_gatewayfixmakerorders_link;
    Endpoint to_sequencera_gatewayfixtakerorders_link;
    Endpoint to_sequencerb_gatewayfixtakerorders_link;
    Endpoint from_operations_outbound_link;
    Endpoint from_storea_link;
    Endpoint from_storeb_link;
    Endpoint sequenceda_link;
    Endpoint sequenced_standbya_link;
    Endpoint sequencedb_link;
    Endpoint sequenced_standbyb_link;
    Endpoint to_outbounda_link;
    Endpoint to_outboundb_link;
    Endpoint to_outbound_standbya_link;
    Endpoint to_outbound_standbyb_link;
    Endpoint from_outbounda_link;
    Endpoint from_outboundb_link;
    Endpoint to_clients_gatewaymakerbasic_link;
    Endpoint to_clients_gatewaytakerbasic_link;
    Endpoint to_clients_gatewayreplay_link;
    Endpoint to_clients_gatewayrequests_link;
    Endpoint to_clients_gatewaymakersecond_link;
    Endpoint to_clients_gatewaytakersecond_link;
    Endpoint to_clients_gatewayfixmakerorders_link;
    Endpoint to_clients_gatewayfixtakerorders_link;
    Endpoint to_totalview_link;
    Endpoint to_glimpse_link;
    Endpoint to_totalviewtcp_link;
    Endpoint to_totalviewrerequest_link;
    Endpoint to_exchangestate_sequencera_link;
    Endpoint to_exchangestate_sequencerb_link;
    Endpoint to_exchangestate_outbound_link;
    Endpoint from_exchangestatea_link;
    Endpoint from_exchangestateb_link;
    Endpoint to_makerbasic_link;
    Endpoint from_makerbasic_link;
    Endpoint to_takerbasic_link;
    Endpoint from_takerbasic_link;
    Endpoint to_replay_link;
    Endpoint from_replay_link;
    Endpoint to_requests_link;
    Endpoint from_requests_link;
    Endpoint to_makersecond_link;
    Endpoint from_makersecond_link;
    Endpoint to_takersecond_link;
    Endpoint from_takersecond_link;
    Endpoint to_fixmaker_link;
    Endpoint from_fixmaker_link;
    Endpoint to_fixtaker_link;
    Endpoint from_fixtaker_link;
    // What the settings give each change of the trading day, as written: the seconds after a served venue
    // starts that it is asked for, off, or another change's key and seconds after or before it.
    std::array<std::string, 20> day_given;
    // Those resolved, once, as the venue starts: the seconds each change is asked for, and whether it is off.
    std::array<int, 20> day_at{};
    std::array<bool, 20> day_off{};
    int price_band_window_seconds;   // the seconds the reference is the mean of the book's trades over
    int price_band_hold_seconds;   // the least seconds a reference stands before it moves
    // Where a served venue keeps what carries its day on when it is started again.
    std::string restart_journal;   // every message its sequencer put in order
    std::string restart_day;   // when its day started
    std::string restart_inputs;   // what each gateway keeping a journal took in
    std::string restart_traders;   // the session numbers each FIX trader reached
    std::string restart_outbound;   // the order its outbound sequencer passed the engines' events on in
    std::string restart_told;   // everything its outbound sequencer told the gateways and the feeds
    // The exchange state: the directory it keeps each trading day's exchange state in, none where empty, and the day it takes back, YYYYMMDD; empty for the previous trading day.
    std::string exchange_state_directory;
    std::string exchange_state_from;
    // The instruments the venue's store lists: the file it loads, and on each board the symbols it selects, in order.
    std::string instruments_file;
    std::array<std::string, 1> instruments_select;
    std::string recording_directory;
    // The engine's own book: the file it is also written to, none where empty, and when the day asks for it.
    std::string book_dump;
    std::string book_every;
    // The port the venue's market operations reads a supervisor on, which asks it to break a match; none where 0.
    int supervisor_port;
    // The gateways' backlog limit, over each one's declared limit; 0 keeps the declared ones.
    int backlog_limit;
    // How the venue keeps time: its mode, the time of day its day starts at, the zone that is in, and its speed.
    std::string clock_mode;
    std::string clock_start;
    std::string clock_zone;
    int clock_speed;   // how many times as fast as the wall clock the venue's time runs
    int clock_tick_milliseconds;   // how often the venue's time is sent its engine
};

// Each change of the trading day's key in the [schedule] settings, in the order the day declares them.
inline constexpr std::array<std::string_view, 20> day_keys{ { "preopen", "halt-zxzzt", "openinglockin", "openinglockout", "openinglate", "open", "postpone-zxzzt", "halt-zwzzt", "resume-zwzzt", "quote-zxzzt", "resume-zxzzt", "halt", "quote", "resume", "preclose", "closinglockout", "closingfreeze", "close", "extendedtradingcloseend", "end" } };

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
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(18101))
        ("gateway-makerbasic.port", po::value<unsigned short>(&c.gatewaymakerbasic_port)->default_value(18111))
        ("gateway-takerbasic.port", po::value<unsigned short>(&c.gatewaytakerbasic_port)->default_value(18112))
        ("gateway-replay.port", po::value<unsigned short>(&c.gatewayreplay_port)->default_value(18113))
        ("gateway-requests.port", po::value<unsigned short>(&c.gatewayrequests_port)->default_value(18114))
        ("gateway-makersecond.port", po::value<unsigned short>(&c.gatewaymakersecond_port)->default_value(18115))
        ("gateway-takersecond.port", po::value<unsigned short>(&c.gatewaytakersecond_port)->default_value(18116))
        ("gateway-fixmaker.port", po::value<unsigned short>(&c.gatewayfixmaker_port)->default_value(18117))
        ("gateway-fixtaker.port", po::value<unsigned short>(&c.gatewayfixtaker_port)->default_value(18118))
        ("gateway-fixmakerorders.port", po::value<unsigned short>(&c.gatewayfixmakerorders_port)->default_value(18119))
        ("gateway-fixtakerorders.port", po::value<unsigned short>(&c.gatewayfixtakerorders_port)->default_value(18120))
        ("feed-totalview-a.group", po::value<std::string>(&c.totalview_feed_a.host)->default_value("233.54.12.112"))
        ("feed-totalview-a.port", po::value<unsigned short>(&c.totalview_feed_a.port)->default_value(26479))
        ("feed-totalview-b.group", po::value<std::string>(&c.totalview_feed_b.host)->default_value("233.49.196.112"))
        ("feed-totalview-b.port", po::value<unsigned short>(&c.totalview_feed_b.port)->default_value(26480))
        ("replay-glimpse.host", po::value<std::string>(&c.glimpse_replay_host)->default_value("127.0.0.1"))
        ("replay-glimpse.port", po::value<unsigned short>(&c.glimpse_replay_port)->default_value(18102))
        ("replay-totalviewtcp.host", po::value<std::string>(&c.totalviewtcp_replay_host)->default_value("127.0.0.1"))
        ("replay-totalviewtcp.port", po::value<unsigned short>(&c.totalviewtcp_replay_port)->default_value(18103))
        ("replay-totalviewrerequest.host", po::value<std::string>(&c.totalviewrerequest_replay_host)->default_value("127.0.0.1"))
        ("replay-totalviewrerequest.port", po::value<unsigned short>(&c.totalviewrerequest_replay_port)->default_value(18105))
        ("target-gatewayfixmaker.host", po::value<std::string>(&c.gatewayfixmaker_target)->default_value("gatewayfixmakerorders"))
        ("target-gatewayfixtaker.host", po::value<std::string>(&c.gatewayfixtaker_target)->default_value("gatewayfixtakerorders"))
        ("link-to_sequencera_gatewaymakerbasic.host", po::value<std::string>(&c.to_sequencera_gatewaymakerbasic_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_sequencera_gatewaymakerbasic_link.port)->default_value(19000))
        ("link-to_sequencerb_gatewaymakerbasic.host", po::value<std::string>(&c.to_sequencerb_gatewaymakerbasic_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_sequencerb_gatewaymakerbasic_link.port)->default_value(19001))
        ("link-to_sequencera_gatewaytakerbasic.host", po::value<std::string>(&c.to_sequencera_gatewaytakerbasic_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_sequencera_gatewaytakerbasic_link.port)->default_value(19002))
        ("link-to_sequencerb_gatewaytakerbasic.host", po::value<std::string>(&c.to_sequencerb_gatewaytakerbasic_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_sequencerb_gatewaytakerbasic_link.port)->default_value(19003))
        ("link-to_sequencera_gatewayreplay.host", po::value<std::string>(&c.to_sequencera_gatewayreplay_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewayreplay.port", po::value<unsigned short>(&c.to_sequencera_gatewayreplay_link.port)->default_value(19004))
        ("link-to_sequencerb_gatewayreplay.host", po::value<std::string>(&c.to_sequencerb_gatewayreplay_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewayreplay.port", po::value<unsigned short>(&c.to_sequencerb_gatewayreplay_link.port)->default_value(19005))
        ("link-to_sequencera_gatewayrequests.host", po::value<std::string>(&c.to_sequencera_gatewayrequests_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewayrequests.port", po::value<unsigned short>(&c.to_sequencera_gatewayrequests_link.port)->default_value(19006))
        ("link-to_sequencerb_gatewayrequests.host", po::value<std::string>(&c.to_sequencerb_gatewayrequests_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewayrequests.port", po::value<unsigned short>(&c.to_sequencerb_gatewayrequests_link.port)->default_value(19007))
        ("link-to_sequencera_gatewaymakersecond.host", po::value<std::string>(&c.to_sequencera_gatewaymakersecond_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewaymakersecond.port", po::value<unsigned short>(&c.to_sequencera_gatewaymakersecond_link.port)->default_value(19008))
        ("link-to_sequencerb_gatewaymakersecond.host", po::value<std::string>(&c.to_sequencerb_gatewaymakersecond_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewaymakersecond.port", po::value<unsigned short>(&c.to_sequencerb_gatewaymakersecond_link.port)->default_value(19009))
        ("link-to_sequencera_gatewaytakersecond.host", po::value<std::string>(&c.to_sequencera_gatewaytakersecond_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewaytakersecond.port", po::value<unsigned short>(&c.to_sequencera_gatewaytakersecond_link.port)->default_value(19010))
        ("link-to_sequencerb_gatewaytakersecond.host", po::value<std::string>(&c.to_sequencerb_gatewaytakersecond_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewaytakersecond.port", po::value<unsigned short>(&c.to_sequencerb_gatewaytakersecond_link.port)->default_value(19011))
        ("link-to_sequencera_gatewayfixmakerorders.host", po::value<std::string>(&c.to_sequencera_gatewayfixmakerorders_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewayfixmakerorders.port", po::value<unsigned short>(&c.to_sequencera_gatewayfixmakerorders_link.port)->default_value(19012))
        ("link-to_sequencerb_gatewayfixmakerorders.host", po::value<std::string>(&c.to_sequencerb_gatewayfixmakerorders_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewayfixmakerorders.port", po::value<unsigned short>(&c.to_sequencerb_gatewayfixmakerorders_link.port)->default_value(19013))
        ("link-to_sequencera_gatewayfixtakerorders.host", po::value<std::string>(&c.to_sequencera_gatewayfixtakerorders_link.host)->default_value("sequencera"))
        ("link-to_sequencera_gatewayfixtakerorders.port", po::value<unsigned short>(&c.to_sequencera_gatewayfixtakerorders_link.port)->default_value(19014))
        ("link-to_sequencerb_gatewayfixtakerorders.host", po::value<std::string>(&c.to_sequencerb_gatewayfixtakerorders_link.host)->default_value("sequencerb"))
        ("link-to_sequencerb_gatewayfixtakerorders.port", po::value<unsigned short>(&c.to_sequencerb_gatewayfixtakerorders_link.port)->default_value(19015))
        ("link-from_operations_outbound.host", po::value<std::string>(&c.from_operations_outbound_link.host)->default_value("outbound"))
        ("link-from_operations_outbound.port", po::value<unsigned short>(&c.from_operations_outbound_link.port)->default_value(19016))
        ("link-from_storea.host", po::value<std::string>(&c.from_storea_link.host)->default_value("sequencera"))
        ("link-from_storea.port", po::value<unsigned short>(&c.from_storea_link.port)->default_value(19017))
        ("link-from_storeb.host", po::value<std::string>(&c.from_storeb_link.host)->default_value("sequencerb"))
        ("link-from_storeb.port", po::value<unsigned short>(&c.from_storeb_link.port)->default_value(19018))
        ("link-sequenceda.host", po::value<std::string>(&c.sequenceda_link.host)->default_value("boarda"))
        ("link-sequenceda.port", po::value<unsigned short>(&c.sequenceda_link.port)->default_value(19019))
        ("link-sequenced_standbya.host", po::value<std::string>(&c.sequenced_standbya_link.host)->default_value("standbya"))
        ("link-sequenced_standbya.port", po::value<unsigned short>(&c.sequenced_standbya_link.port)->default_value(19020))
        ("link-sequencedb.host", po::value<std::string>(&c.sequencedb_link.host)->default_value("boardb"))
        ("link-sequencedb.port", po::value<unsigned short>(&c.sequencedb_link.port)->default_value(19021))
        ("link-sequenced_standbyb.host", po::value<std::string>(&c.sequenced_standbyb_link.host)->default_value("standbyb"))
        ("link-sequenced_standbyb.port", po::value<unsigned short>(&c.sequenced_standbyb_link.port)->default_value(19022))
        ("link-to_outbounda.host", po::value<std::string>(&c.to_outbounda_link.host)->default_value("outbound"))
        ("link-to_outbounda.port", po::value<unsigned short>(&c.to_outbounda_link.port)->default_value(19023))
        ("link-to_outboundb.host", po::value<std::string>(&c.to_outboundb_link.host)->default_value("outbound"))
        ("link-to_outboundb.port", po::value<unsigned short>(&c.to_outboundb_link.port)->default_value(19024))
        ("link-to_outbound_standbya.host", po::value<std::string>(&c.to_outbound_standbya_link.host)->default_value("outbound"))
        ("link-to_outbound_standbya.port", po::value<unsigned short>(&c.to_outbound_standbya_link.port)->default_value(19025))
        ("link-to_outbound_standbyb.host", po::value<std::string>(&c.to_outbound_standbyb_link.host)->default_value("outbound"))
        ("link-to_outbound_standbyb.port", po::value<unsigned short>(&c.to_outbound_standbyb_link.port)->default_value(19026))
        ("link-from_outbounda.host", po::value<std::string>(&c.from_outbounda_link.host)->default_value("sequencera"))
        ("link-from_outbounda.port", po::value<unsigned short>(&c.from_outbounda_link.port)->default_value(19027))
        ("link-from_outboundb.host", po::value<std::string>(&c.from_outboundb_link.host)->default_value("sequencerb"))
        ("link-from_outboundb.port", po::value<unsigned short>(&c.from_outboundb_link.port)->default_value(19028))
        ("link-to_clients_gatewaymakerbasic.host", po::value<std::string>(&c.to_clients_gatewaymakerbasic_link.host)->default_value("gatewaymakerbasic"))
        ("link-to_clients_gatewaymakerbasic.port", po::value<unsigned short>(&c.to_clients_gatewaymakerbasic_link.port)->default_value(19029))
        ("link-to_clients_gatewaytakerbasic.host", po::value<std::string>(&c.to_clients_gatewaytakerbasic_link.host)->default_value("gatewaytakerbasic"))
        ("link-to_clients_gatewaytakerbasic.port", po::value<unsigned short>(&c.to_clients_gatewaytakerbasic_link.port)->default_value(19030))
        ("link-to_clients_gatewayreplay.host", po::value<std::string>(&c.to_clients_gatewayreplay_link.host)->default_value("gatewayreplay"))
        ("link-to_clients_gatewayreplay.port", po::value<unsigned short>(&c.to_clients_gatewayreplay_link.port)->default_value(19031))
        ("link-to_clients_gatewayrequests.host", po::value<std::string>(&c.to_clients_gatewayrequests_link.host)->default_value("gatewayrequests"))
        ("link-to_clients_gatewayrequests.port", po::value<unsigned short>(&c.to_clients_gatewayrequests_link.port)->default_value(19032))
        ("link-to_clients_gatewaymakersecond.host", po::value<std::string>(&c.to_clients_gatewaymakersecond_link.host)->default_value("gatewaymakersecond"))
        ("link-to_clients_gatewaymakersecond.port", po::value<unsigned short>(&c.to_clients_gatewaymakersecond_link.port)->default_value(19033))
        ("link-to_clients_gatewaytakersecond.host", po::value<std::string>(&c.to_clients_gatewaytakersecond_link.host)->default_value("gatewaytakersecond"))
        ("link-to_clients_gatewaytakersecond.port", po::value<unsigned short>(&c.to_clients_gatewaytakersecond_link.port)->default_value(19034))
        ("link-to_clients_gatewayfixmakerorders.host", po::value<std::string>(&c.to_clients_gatewayfixmakerorders_link.host)->default_value("gatewayfixmakerorders"))
        ("link-to_clients_gatewayfixmakerorders.port", po::value<unsigned short>(&c.to_clients_gatewayfixmakerorders_link.port)->default_value(19035))
        ("link-to_clients_gatewayfixtakerorders.host", po::value<std::string>(&c.to_clients_gatewayfixtakerorders_link.host)->default_value("gatewayfixtakerorders"))
        ("link-to_clients_gatewayfixtakerorders.port", po::value<unsigned short>(&c.to_clients_gatewayfixtakerorders_link.port)->default_value(19036))
        ("link-to_totalview.host", po::value<std::string>(&c.to_totalview_link.host)->default_value("totalview"))
        ("link-to_totalview.port", po::value<unsigned short>(&c.to_totalview_link.port)->default_value(19037))
        ("link-to_glimpse.host", po::value<std::string>(&c.to_glimpse_link.host)->default_value("glimpse"))
        ("link-to_glimpse.port", po::value<unsigned short>(&c.to_glimpse_link.port)->default_value(19038))
        ("link-to_totalviewtcp.host", po::value<std::string>(&c.to_totalviewtcp_link.host)->default_value("totalviewtcp"))
        ("link-to_totalviewtcp.port", po::value<unsigned short>(&c.to_totalviewtcp_link.port)->default_value(19039))
        ("link-to_totalviewrerequest.host", po::value<std::string>(&c.to_totalviewrerequest_link.host)->default_value("totalviewrerequest"))
        ("link-to_totalviewrerequest.port", po::value<unsigned short>(&c.to_totalviewrerequest_link.port)->default_value(19040))
        ("link-to_exchangestate_sequencera.host", po::value<std::string>(&c.to_exchangestate_sequencera_link.host)->default_value("exchangestate"))
        ("link-to_exchangestate_sequencera.port", po::value<unsigned short>(&c.to_exchangestate_sequencera_link.port)->default_value(19041))
        ("link-to_exchangestate_sequencerb.host", po::value<std::string>(&c.to_exchangestate_sequencerb_link.host)->default_value("exchangestate"))
        ("link-to_exchangestate_sequencerb.port", po::value<unsigned short>(&c.to_exchangestate_sequencerb_link.port)->default_value(19042))
        ("link-to_exchangestate_outbound.host", po::value<std::string>(&c.to_exchangestate_outbound_link.host)->default_value("exchangestate"))
        ("link-to_exchangestate_outbound.port", po::value<unsigned short>(&c.to_exchangestate_outbound_link.port)->default_value(19043))
        ("link-from_exchangestatea.host", po::value<std::string>(&c.from_exchangestatea_link.host)->default_value("sequencera"))
        ("link-from_exchangestatea.port", po::value<unsigned short>(&c.from_exchangestatea_link.port)->default_value(19044))
        ("link-from_exchangestateb.host", po::value<std::string>(&c.from_exchangestateb_link.host)->default_value("sequencerb"))
        ("link-from_exchangestateb.port", po::value<unsigned short>(&c.from_exchangestateb_link.port)->default_value(19045))
        ("link-to_makerbasic.host", po::value<std::string>(&c.to_makerbasic_link.host)->default_value("makerbasic"))
        ("link-to_makerbasic.port", po::value<unsigned short>(&c.to_makerbasic_link.port)->default_value(19046))
        ("link-from_makerbasic.host", po::value<std::string>(&c.from_makerbasic_link.host)->default_value("gatewaymakerbasic"))
        ("link-from_makerbasic.port", po::value<unsigned short>(&c.from_makerbasic_link.port)->default_value(19047))
        ("link-to_takerbasic.host", po::value<std::string>(&c.to_takerbasic_link.host)->default_value("takerbasic"))
        ("link-to_takerbasic.port", po::value<unsigned short>(&c.to_takerbasic_link.port)->default_value(19048))
        ("link-from_takerbasic.host", po::value<std::string>(&c.from_takerbasic_link.host)->default_value("gatewaytakerbasic"))
        ("link-from_takerbasic.port", po::value<unsigned short>(&c.from_takerbasic_link.port)->default_value(19049))
        ("link-to_replay.host", po::value<std::string>(&c.to_replay_link.host)->default_value("replay"))
        ("link-to_replay.port", po::value<unsigned short>(&c.to_replay_link.port)->default_value(19050))
        ("link-from_replay.host", po::value<std::string>(&c.from_replay_link.host)->default_value("gatewayreplay"))
        ("link-from_replay.port", po::value<unsigned short>(&c.from_replay_link.port)->default_value(19051))
        ("link-to_requests.host", po::value<std::string>(&c.to_requests_link.host)->default_value("requests"))
        ("link-to_requests.port", po::value<unsigned short>(&c.to_requests_link.port)->default_value(19052))
        ("link-from_requests.host", po::value<std::string>(&c.from_requests_link.host)->default_value("gatewayrequests"))
        ("link-from_requests.port", po::value<unsigned short>(&c.from_requests_link.port)->default_value(19053))
        ("link-to_makersecond.host", po::value<std::string>(&c.to_makersecond_link.host)->default_value("makersecond"))
        ("link-to_makersecond.port", po::value<unsigned short>(&c.to_makersecond_link.port)->default_value(19054))
        ("link-from_makersecond.host", po::value<std::string>(&c.from_makersecond_link.host)->default_value("gatewaymakersecond"))
        ("link-from_makersecond.port", po::value<unsigned short>(&c.from_makersecond_link.port)->default_value(19055))
        ("link-to_takersecond.host", po::value<std::string>(&c.to_takersecond_link.host)->default_value("takersecond"))
        ("link-to_takersecond.port", po::value<unsigned short>(&c.to_takersecond_link.port)->default_value(19056))
        ("link-from_takersecond.host", po::value<std::string>(&c.from_takersecond_link.host)->default_value("gatewaytakersecond"))
        ("link-from_takersecond.port", po::value<unsigned short>(&c.from_takersecond_link.port)->default_value(19057))
        ("link-to_fixmaker.host", po::value<std::string>(&c.to_fixmaker_link.host)->default_value("fixmaker"))
        ("link-to_fixmaker.port", po::value<unsigned short>(&c.to_fixmaker_link.port)->default_value(19058))
        ("link-from_fixmaker.host", po::value<std::string>(&c.from_fixmaker_link.host)->default_value("gatewayfixmaker"))
        ("link-from_fixmaker.port", po::value<unsigned short>(&c.from_fixmaker_link.port)->default_value(19059))
        ("link-to_fixtaker.host", po::value<std::string>(&c.to_fixtaker_link.host)->default_value("fixtaker"))
        ("link-to_fixtaker.port", po::value<unsigned short>(&c.to_fixtaker_link.port)->default_value(19060))
        ("link-from_fixtaker.host", po::value<std::string>(&c.from_fixtaker_link.host)->default_value("gatewayfixtaker"))
        ("link-from_fixtaker.port", po::value<unsigned short>(&c.from_fixtaker_link.port)->default_value(19061))
        ("schedule.preopen", po::value<std::string>(&c.day_given[0])->default_value("0"))
        ("schedule.halt-zxzzt", po::value<std::string>(&c.day_given[1])->default_value("0"))
        ("schedule.openinglockin", po::value<std::string>(&c.day_given[2])->default_value("25"))
        ("schedule.openinglockout", po::value<std::string>(&c.day_given[3])->default_value("28"))
        ("schedule.openinglate", po::value<std::string>(&c.day_given[4])->default_value("29"))
        ("schedule.open", po::value<std::string>(&c.day_given[5])->default_value("30"))
        ("schedule.postpone-zxzzt", po::value<std::string>(&c.day_given[6])->default_value("45"))
        ("schedule.halt-zwzzt", po::value<std::string>(&c.day_given[7])->default_value("60"))
        ("schedule.resume-zwzzt", po::value<std::string>(&c.day_given[8])->default_value("85"))
        ("schedule.quote-zxzzt", po::value<std::string>(&c.day_given[9])->default_value("90"))
        ("schedule.resume-zxzzt", po::value<std::string>(&c.day_given[10])->default_value("110"))
        ("schedule.halt", po::value<std::string>(&c.day_given[11])->default_value("120"))
        ("schedule.quote", po::value<std::string>(&c.day_given[12])->default_value("140"))
        ("schedule.resume", po::value<std::string>(&c.day_given[13])->default_value("150"))
        ("schedule.preclose", po::value<std::string>(&c.day_given[14])->default_value("240"))
        ("schedule.closinglockout", po::value<std::string>(&c.day_given[15])->default_value("265"))
        ("schedule.closingfreeze", po::value<std::string>(&c.day_given[16])->default_value("268"))
        ("schedule.close", po::value<std::string>(&c.day_given[17])->default_value("270"))
        ("schedule.extendedtradingcloseend", po::value<std::string>(&c.day_given[18])->default_value("275"))
        ("schedule.end", po::value<std::string>(&c.day_given[19])->default_value("300"))
        ("price-bands.window-seconds", po::value<int>(&c.price_band_window_seconds)->default_value(300))
        ("price-bands.hold-seconds", po::value<int>(&c.price_band_hold_seconds)->default_value(30))
        ("clock.tick-milliseconds", po::value<int>(&c.clock_tick_milliseconds)->default_value(1000))
        ("restart.journal", po::value<std::string>(&c.restart_journal)->default_value("sequencer.journal"))
        ("restart.day", po::value<std::string>(&c.restart_day)->default_value("day.started"))
        ("restart.inputs", po::value<std::string>(&c.restart_inputs)->default_value("gateway.inputs"))
        ("restart.traders", po::value<std::string>(&c.restart_traders)->default_value("trader.numbers"))
        ("restart.outbound", po::value<std::string>(&c.restart_outbound)->default_value("outbound.journal"))
        ("restart.told", po::value<std::string>(&c.restart_told)->default_value("outbound.told"))
        ("exchange-state.directory", po::value<std::string>(&c.exchange_state_directory)->default_value("exchange-state"))
        ("exchange-state.from", po::value<std::string>(&c.exchange_state_from)->default_value(""))
        ("instruments.file", po::value<std::string>(&c.instruments_file)->default_value("../../instruments/Nasdaq.NsmEquities.ini"))
        ("instruments.symbols", po::value<std::string>(&c.instruments_select[0])->default_value("ZVZZT ZWZZT ZXZZT"))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("book.dump", po::value<std::string>(&c.book_dump)->default_value(""))
        ("book.every", po::value<std::string>(&c.book_every)->default_value("none"))
        ("supervisor.port", po::value<int>(&c.supervisor_port)->default_value(0))
        ("backlog.limit", po::value<int>(&c.backlog_limit)->default_value(0))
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
