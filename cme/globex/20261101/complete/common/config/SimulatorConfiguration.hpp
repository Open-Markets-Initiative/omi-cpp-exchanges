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
    // Each engine's gateway listens on a port of its own, on the order entry's host.
    unsigned short gateway64_port;
    unsigned short gateway54_port;
    unsigned short gateway50_port;
    unsigned short gateway82_port;
    unsigned short gateway52_port;
    unsigned short gateway56_port;
    unsigned short gateway58_port;
    unsigned short gateway60_port;
    unsigned short gateway61_port;
    unsigned short gateway62_port;
    unsigned short gateway68_port;
    unsigned short gateway70_port;
    unsigned short gateway71_port;
    unsigned short gateway72_port;
    unsigned short gateway74_port;
    unsigned short gateway76_port;
    unsigned short gateway78_port;
    unsigned short gateway80_port;
    unsigned short gateway84_port;
    unsigned short gateway88_port;
    unsigned short gateway90_port;
    unsigned short gatewayconvenience_port;
    Endpoint equity_feed;
    Endpoint equityoptions_feed;
    Endpoint rates_feed;
    Endpoint rateoptions_feed;
    Endpoint fxfutures_feed;
    Endpoint commodityfutures_feed;
    Endpoint equityfutures318_feed;
    Endpoint equityoptions319_feed;
    Endpoint fxoptions_feed;
    Endpoint channel324_feed;
    Endpoint eventbasedcontracts_feed;
    Endpoint eventcontractsii_feed;
    Endpoint cbotcommodityfutures_feed;
    Endpoint cbotcommodityoptions_feed;
    Endpoint cbotinterestratefutures_feed;
    Endpoint cbotinterestrateoptions_feed;
    Endpoint cbotinterestratefuturesii_feed;
    Endpoint channel352_feed;
    Endpoint channel353_feed;
    Endpoint comexoptions_feed;
    Endpoint nymexcrudeandcruderefinedfutures_feed;
    Endpoint nymexcrudeandcruderefinedoptions_feed;
    Endpoint nymexnatgasandothernoncrudeenergyfutures_feed;
    Endpoint bmdfutures_feed;
    Endpoint equityoptions323_feed;
    Endpoint cbotequityindexfutures_feed;
    Endpoint equity_definitions;
    Endpoint equityoptions_definitions;
    Endpoint rates_definitions;
    Endpoint rateoptions_definitions;
    Endpoint fxfutures_definitions;
    Endpoint commodityfutures_definitions;
    Endpoint equityfutures318_definitions;
    Endpoint equityoptions319_definitions;
    Endpoint fxoptions_definitions;
    Endpoint channel324_definitions;
    Endpoint eventbasedcontracts_definitions;
    Endpoint eventcontractsii_definitions;
    Endpoint cbotcommodityfutures_definitions;
    Endpoint cbotcommodityoptions_definitions;
    Endpoint cbotinterestratefutures_definitions;
    Endpoint cbotinterestrateoptions_definitions;
    Endpoint cbotinterestratefuturesii_definitions;
    Endpoint channel352_definitions;
    Endpoint channel353_definitions;
    Endpoint comexoptions_definitions;
    Endpoint nymexcrudeandcruderefinedfutures_definitions;
    Endpoint nymexcrudeandcruderefinedoptions_definitions;
    Endpoint nymexnatgasandothernoncrudeenergyfutures_definitions;
    Endpoint bmdfutures_definitions;
    Endpoint equityoptions323_definitions;
    Endpoint cbotequityindexfutures_definitions;
    Endpoint equity_recovery;
    Endpoint equityoptions_recovery;
    Endpoint rates_recovery;
    Endpoint rateoptions_recovery;
    Endpoint fxfutures_recovery;
    Endpoint commodityfutures_recovery;
    Endpoint equityfutures318_recovery;
    Endpoint equityoptions319_recovery;
    Endpoint fxoptions_recovery;
    Endpoint channel324_recovery;
    Endpoint eventbasedcontracts_recovery;
    Endpoint eventcontractsii_recovery;
    Endpoint cbotcommodityfutures_recovery;
    Endpoint cbotcommodityoptions_recovery;
    Endpoint cbotinterestratefutures_recovery;
    Endpoint cbotinterestrateoptions_recovery;
    Endpoint cbotinterestratefuturesii_recovery;
    Endpoint channel352_recovery;
    Endpoint channel353_recovery;
    Endpoint comexoptions_recovery;
    Endpoint nymexcrudeandcruderefinedfutures_recovery;
    Endpoint nymexcrudeandcruderefinedoptions_recovery;
    Endpoint nymexnatgasandothernoncrudeenergyfutures_recovery;
    Endpoint bmdfutures_recovery;
    Endpoint equityoptions323_recovery;
    Endpoint cbotequityindexfutures_recovery;
    // One endpoint per link: the reader listens there and the writer dials it.
    Endpoint to_sequencer64_gateway64_link;
    Endpoint to_sequencer54_gateway54_link;
    Endpoint to_sequencer50_gateway50_link;
    Endpoint to_sequencer82_gateway82_link;
    Endpoint to_sequencer52_gateway52_link;
    Endpoint to_sequencer56_gateway56_link;
    Endpoint to_sequencer58_gateway58_link;
    Endpoint to_sequencer60_gateway60_link;
    Endpoint to_sequencer61_gateway61_link;
    Endpoint to_sequencer62_gateway62_link;
    Endpoint to_sequencer68_gateway68_link;
    Endpoint to_sequencer70_gateway70_link;
    Endpoint to_sequencer71_gateway71_link;
    Endpoint to_sequencer72_gateway72_link;
    Endpoint to_sequencer74_gateway74_link;
    Endpoint to_sequencer76_gateway76_link;
    Endpoint to_sequencer78_gateway78_link;
    Endpoint to_sequencer80_gateway80_link;
    Endpoint to_sequencer84_gateway84_link;
    Endpoint to_sequencer88_gateway88_link;
    Endpoint to_sequencer90_gateway90_link;
    Endpoint to_sequencer64_gatewayconvenience_link;
    Endpoint to_sequencer54_gatewayconvenience_link;
    Endpoint to_sequencer50_gatewayconvenience_link;
    Endpoint to_sequencer82_gatewayconvenience_link;
    Endpoint to_sequencer52_gatewayconvenience_link;
    Endpoint to_sequencer56_gatewayconvenience_link;
    Endpoint to_sequencer58_gatewayconvenience_link;
    Endpoint to_sequencer60_gatewayconvenience_link;
    Endpoint to_sequencer61_gatewayconvenience_link;
    Endpoint to_sequencer62_gatewayconvenience_link;
    Endpoint to_sequencer68_gatewayconvenience_link;
    Endpoint to_sequencer70_gatewayconvenience_link;
    Endpoint to_sequencer71_gatewayconvenience_link;
    Endpoint to_sequencer72_gatewayconvenience_link;
    Endpoint to_sequencer74_gatewayconvenience_link;
    Endpoint to_sequencer76_gatewayconvenience_link;
    Endpoint to_sequencer78_gatewayconvenience_link;
    Endpoint to_sequencer80_gatewayconvenience_link;
    Endpoint to_sequencer84_gatewayconvenience_link;
    Endpoint to_sequencer88_gatewayconvenience_link;
    Endpoint to_sequencer90_gatewayconvenience_link;
    Endpoint from_day64_link;
    Endpoint from_day54_link;
    Endpoint from_day50_link;
    Endpoint from_day82_link;
    Endpoint from_day52_link;
    Endpoint from_day56_link;
    Endpoint from_day58_link;
    Endpoint from_day60_link;
    Endpoint from_day61_link;
    Endpoint from_day62_link;
    Endpoint from_day68_link;
    Endpoint from_day70_link;
    Endpoint from_day71_link;
    Endpoint from_day72_link;
    Endpoint from_day74_link;
    Endpoint from_day76_link;
    Endpoint from_day78_link;
    Endpoint from_day80_link;
    Endpoint from_day84_link;
    Endpoint from_day88_link;
    Endpoint from_day90_link;
    Endpoint sequenced64_link;
    Endpoint sequenced54_link;
    Endpoint sequenced50_link;
    Endpoint sequenced82_link;
    Endpoint sequenced52_link;
    Endpoint sequenced56_link;
    Endpoint sequenced58_link;
    Endpoint sequenced60_link;
    Endpoint sequenced61_link;
    Endpoint sequenced62_link;
    Endpoint sequenced68_link;
    Endpoint sequenced70_link;
    Endpoint sequenced71_link;
    Endpoint sequenced72_link;
    Endpoint sequenced74_link;
    Endpoint sequenced76_link;
    Endpoint sequenced78_link;
    Endpoint sequenced80_link;
    Endpoint sequenced84_link;
    Endpoint sequenced88_link;
    Endpoint sequenced90_link;
    Endpoint to_clients64_gateway64_link;
    Endpoint to_clients64_gatewayconvenience_link;
    Endpoint to_clients54_gateway54_link;
    Endpoint to_clients54_gatewayconvenience_link;
    Endpoint to_clients50_gateway50_link;
    Endpoint to_clients50_gatewayconvenience_link;
    Endpoint to_clients82_gateway82_link;
    Endpoint to_clients82_gatewayconvenience_link;
    Endpoint to_clients52_gateway52_link;
    Endpoint to_clients52_gatewayconvenience_link;
    Endpoint to_clients56_gateway56_link;
    Endpoint to_clients56_gatewayconvenience_link;
    Endpoint to_clients58_gateway58_link;
    Endpoint to_clients58_gatewayconvenience_link;
    Endpoint to_clients60_gateway60_link;
    Endpoint to_clients60_gatewayconvenience_link;
    Endpoint to_clients61_gateway61_link;
    Endpoint to_clients61_gatewayconvenience_link;
    Endpoint to_clients62_gateway62_link;
    Endpoint to_clients62_gatewayconvenience_link;
    Endpoint to_clients68_gateway68_link;
    Endpoint to_clients68_gatewayconvenience_link;
    Endpoint to_clients70_gateway70_link;
    Endpoint to_clients70_gatewayconvenience_link;
    Endpoint to_clients71_gateway71_link;
    Endpoint to_clients71_gatewayconvenience_link;
    Endpoint to_clients72_gateway72_link;
    Endpoint to_clients72_gatewayconvenience_link;
    Endpoint to_clients74_gateway74_link;
    Endpoint to_clients74_gatewayconvenience_link;
    Endpoint to_clients76_gateway76_link;
    Endpoint to_clients76_gatewayconvenience_link;
    Endpoint to_clients78_gateway78_link;
    Endpoint to_clients78_gatewayconvenience_link;
    Endpoint to_clients80_gateway80_link;
    Endpoint to_clients80_gatewayconvenience_link;
    Endpoint to_clients84_gateway84_link;
    Endpoint to_clients84_gatewayconvenience_link;
    Endpoint to_clients88_gateway88_link;
    Endpoint to_clients88_gatewayconvenience_link;
    Endpoint to_clients90_gateway90_link;
    Endpoint to_clients90_gatewayconvenience_link;
    Endpoint to_equity_link;
    Endpoint to_equityoptions_link;
    Endpoint to_rates_link;
    Endpoint to_rateoptions_link;
    Endpoint to_fxfutures_link;
    Endpoint to_commodityfutures_link;
    Endpoint to_equityfutures318_link;
    Endpoint to_equityoptions319_link;
    Endpoint to_fxoptions_link;
    Endpoint to_channel324_link;
    Endpoint to_eventbasedcontracts_link;
    Endpoint to_eventcontractsii_link;
    Endpoint to_cbotcommodityfutures_link;
    Endpoint to_cbotcommodityoptions_link;
    Endpoint to_cbotinterestratefutures_link;
    Endpoint to_cbotinterestrateoptions_link;
    Endpoint to_cbotinterestratefuturesii_link;
    Endpoint to_channel352_link;
    Endpoint to_channel353_link;
    Endpoint to_comexoptions_link;
    Endpoint to_nymexcrudeandcruderefinedfutures_link;
    Endpoint to_nymexcrudeandcruderefinedoptions_link;
    Endpoint to_nymexnatgasandothernoncrudeenergyfutures_link;
    Endpoint to_bmdfutures_link;
    Endpoint to_equityoptions323_link;
    Endpoint to_cbotequityindexfutures_link;
    Endpoint to_makerbasic64_link;
    Endpoint from_makerbasic64_link;
    Endpoint to_takerbasic64_link;
    Endpoint from_takerbasic64_link;
    Endpoint to_makerbasic54_link;
    Endpoint from_makerbasic54_link;
    Endpoint to_takerbasic54_link;
    Endpoint from_takerbasic54_link;
    Endpoint to_makerbasic50_link;
    Endpoint from_makerbasic50_link;
    Endpoint to_takerbasic50_link;
    Endpoint from_takerbasic50_link;
    Endpoint to_makerbasic82_link;
    Endpoint from_makerbasic82_link;
    Endpoint to_takerbasic82_link;
    Endpoint from_takerbasic82_link;
    Endpoint to_makerbasic52_link;
    Endpoint from_makerbasic52_link;
    Endpoint to_takerbasic52_link;
    Endpoint from_takerbasic52_link;
    Endpoint to_makerbasic56_link;
    Endpoint from_makerbasic56_link;
    Endpoint to_takerbasic56_link;
    Endpoint from_takerbasic56_link;
    Endpoint to_makerbasic58_link;
    Endpoint from_makerbasic58_link;
    Endpoint to_takerbasic58_link;
    Endpoint from_takerbasic58_link;
    Endpoint to_makerbasic60_link;
    Endpoint from_makerbasic60_link;
    Endpoint to_takerbasic60_link;
    Endpoint from_takerbasic60_link;
    Endpoint to_makerbasic62_link;
    Endpoint from_makerbasic62_link;
    Endpoint to_takerbasic62_link;
    Endpoint from_takerbasic62_link;
    Endpoint to_makerbasic68_link;
    Endpoint from_makerbasic68_link;
    Endpoint to_takerbasic68_link;
    Endpoint from_takerbasic68_link;
    Endpoint to_makerbasic70_link;
    Endpoint from_makerbasic70_link;
    Endpoint to_takerbasic70_link;
    Endpoint from_takerbasic70_link;
    Endpoint to_makerbasic72_link;
    Endpoint from_makerbasic72_link;
    Endpoint to_takerbasic72_link;
    Endpoint from_takerbasic72_link;
    Endpoint to_makerbasic74_link;
    Endpoint from_makerbasic74_link;
    Endpoint to_takerbasic74_link;
    Endpoint from_takerbasic74_link;
    Endpoint to_makerbasic76_link;
    Endpoint from_makerbasic76_link;
    Endpoint to_takerbasic76_link;
    Endpoint from_takerbasic76_link;
    Endpoint to_makerbasic78_link;
    Endpoint from_makerbasic78_link;
    Endpoint to_takerbasic78_link;
    Endpoint from_takerbasic78_link;
    Endpoint to_makerbasic80_link;
    Endpoint from_makerbasic80_link;
    Endpoint to_takerbasic80_link;
    Endpoint from_takerbasic80_link;
    Endpoint to_makerbasic84_link;
    Endpoint from_makerbasic84_link;
    Endpoint to_takerbasic84_link;
    Endpoint from_takerbasic84_link;
    Endpoint to_makerbasic88_link;
    Endpoint from_makerbasic88_link;
    Endpoint to_takerbasic88_link;
    Endpoint from_takerbasic88_link;
    Endpoint to_makerbasic90_link;
    Endpoint from_makerbasic90_link;
    Endpoint to_takerbasic90_link;
    Endpoint from_takerbasic90_link;
    // What the settings give each change of the trading day, as written: the seconds after a served venue
    // starts that it is asked for, off, or another change's key and seconds after or before it.
    std::array<std::string, 81> day_given;
    // Those resolved, once, as the venue starts: the seconds each change is asked for, and whether it is off.
    std::array<int, 81> day_at{};
    std::array<bool, 81> day_off{};
    std::string recording_directory;
    // How the venue keeps time: its mode, the time of day its day starts at, the zone that is in, and its speed.
    std::string clock_mode;
    std::string clock_start;
    std::string clock_end;   // the time of day its day ends at: on the next calendar day where at or before its start
    std::string clock_zone;
    int clock_speed;   // how many times as fast as the wall clock the venue's time runs
    std::string clock_day;   // "venue": each change at the venue's own time; "compressed": at the declared seconds
};

// Each change of the trading day's key in the [day] settings, in the order the day declares them.
inline constexpr std::array<std::string_view, 81> day_keys{ { "64.evening.preopen", "54.evening.preopen", "50.evening.preopen", "82.evening.preopen", "52.evening.preopen", "56.evening.preopen", "58.evening.preopen", "60.midnight.preopen", "62.evening.preopen", "68.evening.preopen", "68.halted.pause", "70.evening.preopen", "70.preopen.preopen", "72.evening.preopen", "74.evening.preopen", "76.evening.preopen", "78.evening.preopen", "80.evening.preopen", "84.evening.preopen", "88.evening.preopen", "88.halted.pause", "90.evening.preopen", "64.evening.nocancel", "54.evening.nocancel", "50.evening.nocancel", "82.evening.nocancel", "52.evening.nocancel", "56.evening.nocancel", "58.evening.nocancel", "62.evening.nocancel", "68.evening.nocancel", "70.evening.nocancel", "72.evening.nocancel", "74.evening.nocancel", "76.evening.nocancel", "78.evening.nocancel", "80.evening.nocancel", "84.evening.nocancel", "88.evening.nocancel", "90.evening.nocancel", "64.evening.open", "54.evening.open", "50.evening.open", "82.evening.open", "52.evening.open", "56.evening.open", "58.evening.open", "62.evening.open", "68.evening.open", "70.evening.open", "72.evening.open", "74.evening.open", "76.evening.open", "78.evening.open", "80.evening.open", "84.evening.open", "88.evening.open", "90.evening.open", "60.midnight.nocancel", "60.midnight.open", "64.evening.close", "54.evening.close", "50.evening.close", "82.evening.close", "52.evening.close", "56.evening.close", "58.evening.close", "60.midnight.close", "62.evening.close", "68.evening.close", "68.halted.close", "70.evening.close", "72.evening.close", "74.evening.close", "76.evening.close", "78.evening.close", "80.evening.close", "84.evening.close", "88.evening.close", "88.halted.close", "90.evening.close" } };
// What each change is given where the settings leave it out: on the venue's own day its time of day, or off
// where the schedule states none; on the compressed day the seconds the schedule declares.
inline constexpr std::array<std::string_view, 81> day_venue{ { "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:00", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "16:59:30", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "17:00", "18:59:30", "19:00", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400" } };
inline constexpr std::array<std::string_view, 81> day_compressed{ { "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "0", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3570", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "3600", "10770", "10800", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400", "86400" } };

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
        ("order-entry.port", po::value<unsigned short>(&c.order_entry.port)->default_value(12000))
        ("gateway-64.port", po::value<unsigned short>(&c.gateway64_port)->default_value(12010))
        ("gateway-54.port", po::value<unsigned short>(&c.gateway54_port)->default_value(12011))
        ("gateway-50.port", po::value<unsigned short>(&c.gateway50_port)->default_value(12012))
        ("gateway-82.port", po::value<unsigned short>(&c.gateway82_port)->default_value(12013))
        ("gateway-52.port", po::value<unsigned short>(&c.gateway52_port)->default_value(12014))
        ("gateway-56.port", po::value<unsigned short>(&c.gateway56_port)->default_value(12015))
        ("gateway-58.port", po::value<unsigned short>(&c.gateway58_port)->default_value(12016))
        ("gateway-60.port", po::value<unsigned short>(&c.gateway60_port)->default_value(12017))
        ("gateway-61.port", po::value<unsigned short>(&c.gateway61_port)->default_value(12018))
        ("gateway-62.port", po::value<unsigned short>(&c.gateway62_port)->default_value(12019))
        ("gateway-68.port", po::value<unsigned short>(&c.gateway68_port)->default_value(12020))
        ("gateway-70.port", po::value<unsigned short>(&c.gateway70_port)->default_value(12021))
        ("gateway-71.port", po::value<unsigned short>(&c.gateway71_port)->default_value(12022))
        ("gateway-72.port", po::value<unsigned short>(&c.gateway72_port)->default_value(12023))
        ("gateway-74.port", po::value<unsigned short>(&c.gateway74_port)->default_value(12024))
        ("gateway-76.port", po::value<unsigned short>(&c.gateway76_port)->default_value(12025))
        ("gateway-78.port", po::value<unsigned short>(&c.gateway78_port)->default_value(12026))
        ("gateway-80.port", po::value<unsigned short>(&c.gateway80_port)->default_value(12027))
        ("gateway-84.port", po::value<unsigned short>(&c.gateway84_port)->default_value(12028))
        ("gateway-88.port", po::value<unsigned short>(&c.gateway88_port)->default_value(12029))
        ("gateway-90.port", po::value<unsigned short>(&c.gateway90_port)->default_value(12030))
        ("gateway-convenience.port", po::value<unsigned short>(&c.gatewayconvenience_port)->default_value(12031))
        ("feed-equity.group", po::value<std::string>(&c.equity_feed.host)->default_value("239.255.32.10"))
        ("feed-equity.port", po::value<unsigned short>(&c.equity_feed.port)->default_value(24310))
        ("feed-equityoptions.group", po::value<std::string>(&c.equityoptions_feed.host)->default_value("239.255.32.11"))
        ("feed-equityoptions.port", po::value<unsigned short>(&c.equityoptions_feed.port)->default_value(24311))
        ("feed-rates.group", po::value<std::string>(&c.rates_feed.host)->default_value("239.255.32.12"))
        ("feed-rates.port", po::value<unsigned short>(&c.rates_feed.port)->default_value(24312))
        ("feed-rateoptions.group", po::value<std::string>(&c.rateoptions_feed.host)->default_value("239.255.32.13"))
        ("feed-rateoptions.port", po::value<unsigned short>(&c.rateoptions_feed.port)->default_value(24313))
        ("feed-fxfutures.group", po::value<std::string>(&c.fxfutures_feed.host)->default_value("239.255.32.14"))
        ("feed-fxfutures.port", po::value<unsigned short>(&c.fxfutures_feed.port)->default_value(24314))
        ("feed-commodityfutures.group", po::value<std::string>(&c.commodityfutures_feed.host)->default_value("239.255.32.16"))
        ("feed-commodityfutures.port", po::value<unsigned short>(&c.commodityfutures_feed.port)->default_value(24316))
        ("feed-equityfutures318.group", po::value<std::string>(&c.equityfutures318_feed.host)->default_value("239.255.32.18"))
        ("feed-equityfutures318.port", po::value<unsigned short>(&c.equityfutures318_feed.port)->default_value(24318))
        ("feed-equityoptions319.group", po::value<std::string>(&c.equityoptions319_feed.host)->default_value("239.255.32.19"))
        ("feed-equityoptions319.port", po::value<unsigned short>(&c.equityoptions319_feed.port)->default_value(24319))
        ("feed-fxoptions.group", po::value<std::string>(&c.fxoptions_feed.host)->default_value("239.255.32.21"))
        ("feed-fxoptions.port", po::value<unsigned short>(&c.fxoptions_feed.port)->default_value(24321))
        ("feed-channel324.group", po::value<std::string>(&c.channel324_feed.host)->default_value("239.255.32.24"))
        ("feed-channel324.port", po::value<unsigned short>(&c.channel324_feed.port)->default_value(24324))
        ("feed-eventbasedcontracts.group", po::value<std::string>(&c.eventbasedcontracts_feed.host)->default_value("239.255.32.29"))
        ("feed-eventbasedcontracts.port", po::value<unsigned short>(&c.eventbasedcontracts_feed.port)->default_value(24329))
        ("feed-eventcontractsii.group", po::value<std::string>(&c.eventcontractsii_feed.host)->default_value("239.255.32.33"))
        ("feed-eventcontractsii.port", po::value<unsigned short>(&c.eventcontractsii_feed.port)->default_value(24333))
        ("feed-cbotcommodityfutures.group", po::value<std::string>(&c.cbotcommodityfutures_feed.host)->default_value("239.255.32.40"))
        ("feed-cbotcommodityfutures.port", po::value<unsigned short>(&c.cbotcommodityfutures_feed.port)->default_value(24340))
        ("feed-cbotcommodityoptions.group", po::value<std::string>(&c.cbotcommodityoptions_feed.host)->default_value("239.255.32.41"))
        ("feed-cbotcommodityoptions.port", po::value<unsigned short>(&c.cbotcommodityoptions_feed.port)->default_value(24341))
        ("feed-cbotinterestratefutures.group", po::value<std::string>(&c.cbotinterestratefutures_feed.host)->default_value("239.255.32.44"))
        ("feed-cbotinterestratefutures.port", po::value<unsigned short>(&c.cbotinterestratefutures_feed.port)->default_value(24344))
        ("feed-cbotinterestrateoptions.group", po::value<std::string>(&c.cbotinterestrateoptions_feed.host)->default_value("239.255.32.45"))
        ("feed-cbotinterestrateoptions.port", po::value<unsigned short>(&c.cbotinterestrateoptions_feed.port)->default_value(24345))
        ("feed-cbotinterestratefuturesii.group", po::value<std::string>(&c.cbotinterestratefuturesii_feed.host)->default_value("239.255.32.48"))
        ("feed-cbotinterestratefuturesii.port", po::value<unsigned short>(&c.cbotinterestratefuturesii_feed.port)->default_value(24348))
        ("feed-channel352.group", po::value<std::string>(&c.channel352_feed.host)->default_value("239.255.32.52"))
        ("feed-channel352.port", po::value<unsigned short>(&c.channel352_feed.port)->default_value(24352))
        ("feed-channel353.group", po::value<std::string>(&c.channel353_feed.host)->default_value("239.255.32.53"))
        ("feed-channel353.port", po::value<unsigned short>(&c.channel353_feed.port)->default_value(24353))
        ("feed-comexoptions.group", po::value<std::string>(&c.comexoptions_feed.host)->default_value("239.255.32.61"))
        ("feed-comexoptions.port", po::value<unsigned short>(&c.comexoptions_feed.port)->default_value(24361))
        ("feed-nymexcrudeandcruderefinedfutures.group", po::value<std::string>(&c.nymexcrudeandcruderefinedfutures_feed.host)->default_value("239.255.32.82"))
        ("feed-nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedfutures_feed.port)->default_value(24382))
        ("feed-nymexcrudeandcruderefinedoptions.group", po::value<std::string>(&c.nymexcrudeandcruderefinedoptions_feed.host)->default_value("239.255.32.83"))
        ("feed-nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedoptions_feed.port)->default_value(24383))
        ("feed-nymexnatgasandothernoncrudeenergyfutures.group", po::value<std::string>(&c.nymexnatgasandothernoncrudeenergyfutures_feed.host)->default_value("239.255.32.86"))
        ("feed-nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.nymexnatgasandothernoncrudeenergyfutures_feed.port)->default_value(24386))
        ("feed-bmdfutures.group", po::value<std::string>(&c.bmdfutures_feed.host)->default_value("239.255.32.130"))
        ("feed-bmdfutures.port", po::value<unsigned short>(&c.bmdfutures_feed.port)->default_value(24430))
        ("feed-equityoptions323.group", po::value<std::string>(&c.equityoptions323_feed.host)->default_value("239.255.32.23"))
        ("feed-equityoptions323.port", po::value<unsigned short>(&c.equityoptions323_feed.port)->default_value(24323))
        ("feed-cbotequityindexfutures.group", po::value<std::string>(&c.cbotequityindexfutures_feed.host)->default_value("239.255.32.42"))
        ("feed-cbotequityindexfutures.port", po::value<unsigned short>(&c.cbotequityindexfutures_feed.port)->default_value(24342))
        ("definitions-equity.group", po::value<std::string>(&c.equity_definitions.host)->default_value("239.255.42.10"))
        ("definitions-equity.port", po::value<unsigned short>(&c.equity_definitions.port)->default_value(25310))
        ("definitions-equityoptions.group", po::value<std::string>(&c.equityoptions_definitions.host)->default_value("239.255.42.11"))
        ("definitions-equityoptions.port", po::value<unsigned short>(&c.equityoptions_definitions.port)->default_value(25311))
        ("definitions-rates.group", po::value<std::string>(&c.rates_definitions.host)->default_value("239.255.42.12"))
        ("definitions-rates.port", po::value<unsigned short>(&c.rates_definitions.port)->default_value(25312))
        ("definitions-rateoptions.group", po::value<std::string>(&c.rateoptions_definitions.host)->default_value("239.255.42.13"))
        ("definitions-rateoptions.port", po::value<unsigned short>(&c.rateoptions_definitions.port)->default_value(25313))
        ("definitions-fxfutures.group", po::value<std::string>(&c.fxfutures_definitions.host)->default_value("239.255.42.14"))
        ("definitions-fxfutures.port", po::value<unsigned short>(&c.fxfutures_definitions.port)->default_value(25314))
        ("definitions-commodityfutures.group", po::value<std::string>(&c.commodityfutures_definitions.host)->default_value("239.255.42.16"))
        ("definitions-commodityfutures.port", po::value<unsigned short>(&c.commodityfutures_definitions.port)->default_value(25316))
        ("definitions-equityfutures318.group", po::value<std::string>(&c.equityfutures318_definitions.host)->default_value("239.255.42.18"))
        ("definitions-equityfutures318.port", po::value<unsigned short>(&c.equityfutures318_definitions.port)->default_value(25318))
        ("definitions-equityoptions319.group", po::value<std::string>(&c.equityoptions319_definitions.host)->default_value("239.255.42.19"))
        ("definitions-equityoptions319.port", po::value<unsigned short>(&c.equityoptions319_definitions.port)->default_value(25319))
        ("definitions-fxoptions.group", po::value<std::string>(&c.fxoptions_definitions.host)->default_value("239.255.42.21"))
        ("definitions-fxoptions.port", po::value<unsigned short>(&c.fxoptions_definitions.port)->default_value(25321))
        ("definitions-channel324.group", po::value<std::string>(&c.channel324_definitions.host)->default_value("239.255.42.24"))
        ("definitions-channel324.port", po::value<unsigned short>(&c.channel324_definitions.port)->default_value(25324))
        ("definitions-eventbasedcontracts.group", po::value<std::string>(&c.eventbasedcontracts_definitions.host)->default_value("239.255.42.29"))
        ("definitions-eventbasedcontracts.port", po::value<unsigned short>(&c.eventbasedcontracts_definitions.port)->default_value(25329))
        ("definitions-eventcontractsii.group", po::value<std::string>(&c.eventcontractsii_definitions.host)->default_value("239.255.42.33"))
        ("definitions-eventcontractsii.port", po::value<unsigned short>(&c.eventcontractsii_definitions.port)->default_value(25333))
        ("definitions-cbotcommodityfutures.group", po::value<std::string>(&c.cbotcommodityfutures_definitions.host)->default_value("239.255.42.40"))
        ("definitions-cbotcommodityfutures.port", po::value<unsigned short>(&c.cbotcommodityfutures_definitions.port)->default_value(25340))
        ("definitions-cbotcommodityoptions.group", po::value<std::string>(&c.cbotcommodityoptions_definitions.host)->default_value("239.255.42.41"))
        ("definitions-cbotcommodityoptions.port", po::value<unsigned short>(&c.cbotcommodityoptions_definitions.port)->default_value(25341))
        ("definitions-cbotinterestratefutures.group", po::value<std::string>(&c.cbotinterestratefutures_definitions.host)->default_value("239.255.42.44"))
        ("definitions-cbotinterestratefutures.port", po::value<unsigned short>(&c.cbotinterestratefutures_definitions.port)->default_value(25344))
        ("definitions-cbotinterestrateoptions.group", po::value<std::string>(&c.cbotinterestrateoptions_definitions.host)->default_value("239.255.42.45"))
        ("definitions-cbotinterestrateoptions.port", po::value<unsigned short>(&c.cbotinterestrateoptions_definitions.port)->default_value(25345))
        ("definitions-cbotinterestratefuturesii.group", po::value<std::string>(&c.cbotinterestratefuturesii_definitions.host)->default_value("239.255.42.48"))
        ("definitions-cbotinterestratefuturesii.port", po::value<unsigned short>(&c.cbotinterestratefuturesii_definitions.port)->default_value(25348))
        ("definitions-channel352.group", po::value<std::string>(&c.channel352_definitions.host)->default_value("239.255.42.52"))
        ("definitions-channel352.port", po::value<unsigned short>(&c.channel352_definitions.port)->default_value(25352))
        ("definitions-channel353.group", po::value<std::string>(&c.channel353_definitions.host)->default_value("239.255.42.53"))
        ("definitions-channel353.port", po::value<unsigned short>(&c.channel353_definitions.port)->default_value(25353))
        ("definitions-comexoptions.group", po::value<std::string>(&c.comexoptions_definitions.host)->default_value("239.255.42.61"))
        ("definitions-comexoptions.port", po::value<unsigned short>(&c.comexoptions_definitions.port)->default_value(25361))
        ("definitions-nymexcrudeandcruderefinedfutures.group", po::value<std::string>(&c.nymexcrudeandcruderefinedfutures_definitions.host)->default_value("239.255.42.82"))
        ("definitions-nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedfutures_definitions.port)->default_value(25382))
        ("definitions-nymexcrudeandcruderefinedoptions.group", po::value<std::string>(&c.nymexcrudeandcruderefinedoptions_definitions.host)->default_value("239.255.42.83"))
        ("definitions-nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedoptions_definitions.port)->default_value(25383))
        ("definitions-nymexnatgasandothernoncrudeenergyfutures.group", po::value<std::string>(&c.nymexnatgasandothernoncrudeenergyfutures_definitions.host)->default_value("239.255.42.86"))
        ("definitions-nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.nymexnatgasandothernoncrudeenergyfutures_definitions.port)->default_value(25386))
        ("definitions-bmdfutures.group", po::value<std::string>(&c.bmdfutures_definitions.host)->default_value("239.255.42.130"))
        ("definitions-bmdfutures.port", po::value<unsigned short>(&c.bmdfutures_definitions.port)->default_value(25430))
        ("definitions-equityoptions323.group", po::value<std::string>(&c.equityoptions323_definitions.host)->default_value("239.255.42.23"))
        ("definitions-equityoptions323.port", po::value<unsigned short>(&c.equityoptions323_definitions.port)->default_value(25323))
        ("definitions-cbotequityindexfutures.group", po::value<std::string>(&c.cbotequityindexfutures_definitions.host)->default_value("239.255.42.42"))
        ("definitions-cbotequityindexfutures.port", po::value<unsigned short>(&c.cbotequityindexfutures_definitions.port)->default_value(25342))
        ("recovery-equity.group", po::value<std::string>(&c.equity_recovery.host)->default_value("239.255.52.10"))
        ("recovery-equity.port", po::value<unsigned short>(&c.equity_recovery.port)->default_value(26310))
        ("recovery-equityoptions.group", po::value<std::string>(&c.equityoptions_recovery.host)->default_value("239.255.52.11"))
        ("recovery-equityoptions.port", po::value<unsigned short>(&c.equityoptions_recovery.port)->default_value(26311))
        ("recovery-rates.group", po::value<std::string>(&c.rates_recovery.host)->default_value("239.255.52.12"))
        ("recovery-rates.port", po::value<unsigned short>(&c.rates_recovery.port)->default_value(26312))
        ("recovery-rateoptions.group", po::value<std::string>(&c.rateoptions_recovery.host)->default_value("239.255.52.13"))
        ("recovery-rateoptions.port", po::value<unsigned short>(&c.rateoptions_recovery.port)->default_value(26313))
        ("recovery-fxfutures.group", po::value<std::string>(&c.fxfutures_recovery.host)->default_value("239.255.52.14"))
        ("recovery-fxfutures.port", po::value<unsigned short>(&c.fxfutures_recovery.port)->default_value(26314))
        ("recovery-commodityfutures.group", po::value<std::string>(&c.commodityfutures_recovery.host)->default_value("239.255.52.16"))
        ("recovery-commodityfutures.port", po::value<unsigned short>(&c.commodityfutures_recovery.port)->default_value(26316))
        ("recovery-equityfutures318.group", po::value<std::string>(&c.equityfutures318_recovery.host)->default_value("239.255.52.18"))
        ("recovery-equityfutures318.port", po::value<unsigned short>(&c.equityfutures318_recovery.port)->default_value(26318))
        ("recovery-equityoptions319.group", po::value<std::string>(&c.equityoptions319_recovery.host)->default_value("239.255.52.19"))
        ("recovery-equityoptions319.port", po::value<unsigned short>(&c.equityoptions319_recovery.port)->default_value(26319))
        ("recovery-fxoptions.group", po::value<std::string>(&c.fxoptions_recovery.host)->default_value("239.255.52.21"))
        ("recovery-fxoptions.port", po::value<unsigned short>(&c.fxoptions_recovery.port)->default_value(26321))
        ("recovery-channel324.group", po::value<std::string>(&c.channel324_recovery.host)->default_value("239.255.52.24"))
        ("recovery-channel324.port", po::value<unsigned short>(&c.channel324_recovery.port)->default_value(26324))
        ("recovery-eventbasedcontracts.group", po::value<std::string>(&c.eventbasedcontracts_recovery.host)->default_value("239.255.52.29"))
        ("recovery-eventbasedcontracts.port", po::value<unsigned short>(&c.eventbasedcontracts_recovery.port)->default_value(26329))
        ("recovery-eventcontractsii.group", po::value<std::string>(&c.eventcontractsii_recovery.host)->default_value("239.255.52.33"))
        ("recovery-eventcontractsii.port", po::value<unsigned short>(&c.eventcontractsii_recovery.port)->default_value(26333))
        ("recovery-cbotcommodityfutures.group", po::value<std::string>(&c.cbotcommodityfutures_recovery.host)->default_value("239.255.52.40"))
        ("recovery-cbotcommodityfutures.port", po::value<unsigned short>(&c.cbotcommodityfutures_recovery.port)->default_value(26340))
        ("recovery-cbotcommodityoptions.group", po::value<std::string>(&c.cbotcommodityoptions_recovery.host)->default_value("239.255.52.41"))
        ("recovery-cbotcommodityoptions.port", po::value<unsigned short>(&c.cbotcommodityoptions_recovery.port)->default_value(26341))
        ("recovery-cbotinterestratefutures.group", po::value<std::string>(&c.cbotinterestratefutures_recovery.host)->default_value("239.255.52.44"))
        ("recovery-cbotinterestratefutures.port", po::value<unsigned short>(&c.cbotinterestratefutures_recovery.port)->default_value(26344))
        ("recovery-cbotinterestrateoptions.group", po::value<std::string>(&c.cbotinterestrateoptions_recovery.host)->default_value("239.255.52.45"))
        ("recovery-cbotinterestrateoptions.port", po::value<unsigned short>(&c.cbotinterestrateoptions_recovery.port)->default_value(26345))
        ("recovery-cbotinterestratefuturesii.group", po::value<std::string>(&c.cbotinterestratefuturesii_recovery.host)->default_value("239.255.52.48"))
        ("recovery-cbotinterestratefuturesii.port", po::value<unsigned short>(&c.cbotinterestratefuturesii_recovery.port)->default_value(26348))
        ("recovery-channel352.group", po::value<std::string>(&c.channel352_recovery.host)->default_value("239.255.52.52"))
        ("recovery-channel352.port", po::value<unsigned short>(&c.channel352_recovery.port)->default_value(26352))
        ("recovery-channel353.group", po::value<std::string>(&c.channel353_recovery.host)->default_value("239.255.52.53"))
        ("recovery-channel353.port", po::value<unsigned short>(&c.channel353_recovery.port)->default_value(26353))
        ("recovery-comexoptions.group", po::value<std::string>(&c.comexoptions_recovery.host)->default_value("239.255.52.61"))
        ("recovery-comexoptions.port", po::value<unsigned short>(&c.comexoptions_recovery.port)->default_value(26361))
        ("recovery-nymexcrudeandcruderefinedfutures.group", po::value<std::string>(&c.nymexcrudeandcruderefinedfutures_recovery.host)->default_value("239.255.52.82"))
        ("recovery-nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedfutures_recovery.port)->default_value(26382))
        ("recovery-nymexcrudeandcruderefinedoptions.group", po::value<std::string>(&c.nymexcrudeandcruderefinedoptions_recovery.host)->default_value("239.255.52.83"))
        ("recovery-nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.nymexcrudeandcruderefinedoptions_recovery.port)->default_value(26383))
        ("recovery-nymexnatgasandothernoncrudeenergyfutures.group", po::value<std::string>(&c.nymexnatgasandothernoncrudeenergyfutures_recovery.host)->default_value("239.255.52.86"))
        ("recovery-nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.nymexnatgasandothernoncrudeenergyfutures_recovery.port)->default_value(26386))
        ("recovery-bmdfutures.group", po::value<std::string>(&c.bmdfutures_recovery.host)->default_value("239.255.52.130"))
        ("recovery-bmdfutures.port", po::value<unsigned short>(&c.bmdfutures_recovery.port)->default_value(26430))
        ("recovery-equityoptions323.group", po::value<std::string>(&c.equityoptions323_recovery.host)->default_value("239.255.52.23"))
        ("recovery-equityoptions323.port", po::value<unsigned short>(&c.equityoptions323_recovery.port)->default_value(26323))
        ("recovery-cbotequityindexfutures.group", po::value<std::string>(&c.cbotequityindexfutures_recovery.host)->default_value("239.255.52.42"))
        ("recovery-cbotequityindexfutures.port", po::value<unsigned short>(&c.cbotequityindexfutures_recovery.port)->default_value(26342))
        ("link-to_sequencer64_gateway64.host", po::value<std::string>(&c.to_sequencer64_gateway64_link.host)->default_value("sequencer64"))
        ("link-to_sequencer64_gateway64.port", po::value<unsigned short>(&c.to_sequencer64_gateway64_link.port)->default_value(19000))
        ("link-to_sequencer54_gateway54.host", po::value<std::string>(&c.to_sequencer54_gateway54_link.host)->default_value("sequencer54"))
        ("link-to_sequencer54_gateway54.port", po::value<unsigned short>(&c.to_sequencer54_gateway54_link.port)->default_value(19001))
        ("link-to_sequencer50_gateway50.host", po::value<std::string>(&c.to_sequencer50_gateway50_link.host)->default_value("sequencer50"))
        ("link-to_sequencer50_gateway50.port", po::value<unsigned short>(&c.to_sequencer50_gateway50_link.port)->default_value(19002))
        ("link-to_sequencer82_gateway82.host", po::value<std::string>(&c.to_sequencer82_gateway82_link.host)->default_value("sequencer82"))
        ("link-to_sequencer82_gateway82.port", po::value<unsigned short>(&c.to_sequencer82_gateway82_link.port)->default_value(19003))
        ("link-to_sequencer52_gateway52.host", po::value<std::string>(&c.to_sequencer52_gateway52_link.host)->default_value("sequencer52"))
        ("link-to_sequencer52_gateway52.port", po::value<unsigned short>(&c.to_sequencer52_gateway52_link.port)->default_value(19004))
        ("link-to_sequencer56_gateway56.host", po::value<std::string>(&c.to_sequencer56_gateway56_link.host)->default_value("sequencer56"))
        ("link-to_sequencer56_gateway56.port", po::value<unsigned short>(&c.to_sequencer56_gateway56_link.port)->default_value(19005))
        ("link-to_sequencer58_gateway58.host", po::value<std::string>(&c.to_sequencer58_gateway58_link.host)->default_value("sequencer58"))
        ("link-to_sequencer58_gateway58.port", po::value<unsigned short>(&c.to_sequencer58_gateway58_link.port)->default_value(19006))
        ("link-to_sequencer60_gateway60.host", po::value<std::string>(&c.to_sequencer60_gateway60_link.host)->default_value("sequencer60"))
        ("link-to_sequencer60_gateway60.port", po::value<unsigned short>(&c.to_sequencer60_gateway60_link.port)->default_value(19007))
        ("link-to_sequencer61_gateway61.host", po::value<std::string>(&c.to_sequencer61_gateway61_link.host)->default_value("sequencer61"))
        ("link-to_sequencer61_gateway61.port", po::value<unsigned short>(&c.to_sequencer61_gateway61_link.port)->default_value(19008))
        ("link-to_sequencer62_gateway62.host", po::value<std::string>(&c.to_sequencer62_gateway62_link.host)->default_value("sequencer62"))
        ("link-to_sequencer62_gateway62.port", po::value<unsigned short>(&c.to_sequencer62_gateway62_link.port)->default_value(19009))
        ("link-to_sequencer68_gateway68.host", po::value<std::string>(&c.to_sequencer68_gateway68_link.host)->default_value("sequencer68"))
        ("link-to_sequencer68_gateway68.port", po::value<unsigned short>(&c.to_sequencer68_gateway68_link.port)->default_value(19010))
        ("link-to_sequencer70_gateway70.host", po::value<std::string>(&c.to_sequencer70_gateway70_link.host)->default_value("sequencer70"))
        ("link-to_sequencer70_gateway70.port", po::value<unsigned short>(&c.to_sequencer70_gateway70_link.port)->default_value(19011))
        ("link-to_sequencer71_gateway71.host", po::value<std::string>(&c.to_sequencer71_gateway71_link.host)->default_value("sequencer71"))
        ("link-to_sequencer71_gateway71.port", po::value<unsigned short>(&c.to_sequencer71_gateway71_link.port)->default_value(19012))
        ("link-to_sequencer72_gateway72.host", po::value<std::string>(&c.to_sequencer72_gateway72_link.host)->default_value("sequencer72"))
        ("link-to_sequencer72_gateway72.port", po::value<unsigned short>(&c.to_sequencer72_gateway72_link.port)->default_value(19013))
        ("link-to_sequencer74_gateway74.host", po::value<std::string>(&c.to_sequencer74_gateway74_link.host)->default_value("sequencer74"))
        ("link-to_sequencer74_gateway74.port", po::value<unsigned short>(&c.to_sequencer74_gateway74_link.port)->default_value(19014))
        ("link-to_sequencer76_gateway76.host", po::value<std::string>(&c.to_sequencer76_gateway76_link.host)->default_value("sequencer76"))
        ("link-to_sequencer76_gateway76.port", po::value<unsigned short>(&c.to_sequencer76_gateway76_link.port)->default_value(19015))
        ("link-to_sequencer78_gateway78.host", po::value<std::string>(&c.to_sequencer78_gateway78_link.host)->default_value("sequencer78"))
        ("link-to_sequencer78_gateway78.port", po::value<unsigned short>(&c.to_sequencer78_gateway78_link.port)->default_value(19016))
        ("link-to_sequencer80_gateway80.host", po::value<std::string>(&c.to_sequencer80_gateway80_link.host)->default_value("sequencer80"))
        ("link-to_sequencer80_gateway80.port", po::value<unsigned short>(&c.to_sequencer80_gateway80_link.port)->default_value(19017))
        ("link-to_sequencer84_gateway84.host", po::value<std::string>(&c.to_sequencer84_gateway84_link.host)->default_value("sequencer84"))
        ("link-to_sequencer84_gateway84.port", po::value<unsigned short>(&c.to_sequencer84_gateway84_link.port)->default_value(19018))
        ("link-to_sequencer88_gateway88.host", po::value<std::string>(&c.to_sequencer88_gateway88_link.host)->default_value("sequencer88"))
        ("link-to_sequencer88_gateway88.port", po::value<unsigned short>(&c.to_sequencer88_gateway88_link.port)->default_value(19019))
        ("link-to_sequencer90_gateway90.host", po::value<std::string>(&c.to_sequencer90_gateway90_link.host)->default_value("sequencer90"))
        ("link-to_sequencer90_gateway90.port", po::value<unsigned short>(&c.to_sequencer90_gateway90_link.port)->default_value(19020))
        ("link-to_sequencer64_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer64_gatewayconvenience_link.host)->default_value("sequencer64"))
        ("link-to_sequencer64_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer64_gatewayconvenience_link.port)->default_value(19021))
        ("link-to_sequencer54_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer54_gatewayconvenience_link.host)->default_value("sequencer54"))
        ("link-to_sequencer54_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer54_gatewayconvenience_link.port)->default_value(19022))
        ("link-to_sequencer50_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer50_gatewayconvenience_link.host)->default_value("sequencer50"))
        ("link-to_sequencer50_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer50_gatewayconvenience_link.port)->default_value(19023))
        ("link-to_sequencer82_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer82_gatewayconvenience_link.host)->default_value("sequencer82"))
        ("link-to_sequencer82_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer82_gatewayconvenience_link.port)->default_value(19024))
        ("link-to_sequencer52_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer52_gatewayconvenience_link.host)->default_value("sequencer52"))
        ("link-to_sequencer52_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer52_gatewayconvenience_link.port)->default_value(19025))
        ("link-to_sequencer56_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer56_gatewayconvenience_link.host)->default_value("sequencer56"))
        ("link-to_sequencer56_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer56_gatewayconvenience_link.port)->default_value(19026))
        ("link-to_sequencer58_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer58_gatewayconvenience_link.host)->default_value("sequencer58"))
        ("link-to_sequencer58_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer58_gatewayconvenience_link.port)->default_value(19027))
        ("link-to_sequencer60_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer60_gatewayconvenience_link.host)->default_value("sequencer60"))
        ("link-to_sequencer60_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer60_gatewayconvenience_link.port)->default_value(19028))
        ("link-to_sequencer61_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer61_gatewayconvenience_link.host)->default_value("sequencer61"))
        ("link-to_sequencer61_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer61_gatewayconvenience_link.port)->default_value(19029))
        ("link-to_sequencer62_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer62_gatewayconvenience_link.host)->default_value("sequencer62"))
        ("link-to_sequencer62_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer62_gatewayconvenience_link.port)->default_value(19030))
        ("link-to_sequencer68_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer68_gatewayconvenience_link.host)->default_value("sequencer68"))
        ("link-to_sequencer68_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer68_gatewayconvenience_link.port)->default_value(19031))
        ("link-to_sequencer70_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer70_gatewayconvenience_link.host)->default_value("sequencer70"))
        ("link-to_sequencer70_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer70_gatewayconvenience_link.port)->default_value(19032))
        ("link-to_sequencer71_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer71_gatewayconvenience_link.host)->default_value("sequencer71"))
        ("link-to_sequencer71_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer71_gatewayconvenience_link.port)->default_value(19033))
        ("link-to_sequencer72_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer72_gatewayconvenience_link.host)->default_value("sequencer72"))
        ("link-to_sequencer72_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer72_gatewayconvenience_link.port)->default_value(19034))
        ("link-to_sequencer74_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer74_gatewayconvenience_link.host)->default_value("sequencer74"))
        ("link-to_sequencer74_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer74_gatewayconvenience_link.port)->default_value(19035))
        ("link-to_sequencer76_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer76_gatewayconvenience_link.host)->default_value("sequencer76"))
        ("link-to_sequencer76_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer76_gatewayconvenience_link.port)->default_value(19036))
        ("link-to_sequencer78_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer78_gatewayconvenience_link.host)->default_value("sequencer78"))
        ("link-to_sequencer78_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer78_gatewayconvenience_link.port)->default_value(19037))
        ("link-to_sequencer80_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer80_gatewayconvenience_link.host)->default_value("sequencer80"))
        ("link-to_sequencer80_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer80_gatewayconvenience_link.port)->default_value(19038))
        ("link-to_sequencer84_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer84_gatewayconvenience_link.host)->default_value("sequencer84"))
        ("link-to_sequencer84_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer84_gatewayconvenience_link.port)->default_value(19039))
        ("link-to_sequencer88_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer88_gatewayconvenience_link.host)->default_value("sequencer88"))
        ("link-to_sequencer88_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer88_gatewayconvenience_link.port)->default_value(19040))
        ("link-to_sequencer90_gatewayconvenience.host", po::value<std::string>(&c.to_sequencer90_gatewayconvenience_link.host)->default_value("sequencer90"))
        ("link-to_sequencer90_gatewayconvenience.port", po::value<unsigned short>(&c.to_sequencer90_gatewayconvenience_link.port)->default_value(19041))
        ("link-from_day64.host", po::value<std::string>(&c.from_day64_link.host)->default_value("sequencer64"))
        ("link-from_day64.port", po::value<unsigned short>(&c.from_day64_link.port)->default_value(19042))
        ("link-from_day54.host", po::value<std::string>(&c.from_day54_link.host)->default_value("sequencer54"))
        ("link-from_day54.port", po::value<unsigned short>(&c.from_day54_link.port)->default_value(19043))
        ("link-from_day50.host", po::value<std::string>(&c.from_day50_link.host)->default_value("sequencer50"))
        ("link-from_day50.port", po::value<unsigned short>(&c.from_day50_link.port)->default_value(19044))
        ("link-from_day82.host", po::value<std::string>(&c.from_day82_link.host)->default_value("sequencer82"))
        ("link-from_day82.port", po::value<unsigned short>(&c.from_day82_link.port)->default_value(19045))
        ("link-from_day52.host", po::value<std::string>(&c.from_day52_link.host)->default_value("sequencer52"))
        ("link-from_day52.port", po::value<unsigned short>(&c.from_day52_link.port)->default_value(19046))
        ("link-from_day56.host", po::value<std::string>(&c.from_day56_link.host)->default_value("sequencer56"))
        ("link-from_day56.port", po::value<unsigned short>(&c.from_day56_link.port)->default_value(19047))
        ("link-from_day58.host", po::value<std::string>(&c.from_day58_link.host)->default_value("sequencer58"))
        ("link-from_day58.port", po::value<unsigned short>(&c.from_day58_link.port)->default_value(19048))
        ("link-from_day60.host", po::value<std::string>(&c.from_day60_link.host)->default_value("sequencer60"))
        ("link-from_day60.port", po::value<unsigned short>(&c.from_day60_link.port)->default_value(19049))
        ("link-from_day61.host", po::value<std::string>(&c.from_day61_link.host)->default_value("sequencer61"))
        ("link-from_day61.port", po::value<unsigned short>(&c.from_day61_link.port)->default_value(19050))
        ("link-from_day62.host", po::value<std::string>(&c.from_day62_link.host)->default_value("sequencer62"))
        ("link-from_day62.port", po::value<unsigned short>(&c.from_day62_link.port)->default_value(19051))
        ("link-from_day68.host", po::value<std::string>(&c.from_day68_link.host)->default_value("sequencer68"))
        ("link-from_day68.port", po::value<unsigned short>(&c.from_day68_link.port)->default_value(19052))
        ("link-from_day70.host", po::value<std::string>(&c.from_day70_link.host)->default_value("sequencer70"))
        ("link-from_day70.port", po::value<unsigned short>(&c.from_day70_link.port)->default_value(19053))
        ("link-from_day71.host", po::value<std::string>(&c.from_day71_link.host)->default_value("sequencer71"))
        ("link-from_day71.port", po::value<unsigned short>(&c.from_day71_link.port)->default_value(19054))
        ("link-from_day72.host", po::value<std::string>(&c.from_day72_link.host)->default_value("sequencer72"))
        ("link-from_day72.port", po::value<unsigned short>(&c.from_day72_link.port)->default_value(19055))
        ("link-from_day74.host", po::value<std::string>(&c.from_day74_link.host)->default_value("sequencer74"))
        ("link-from_day74.port", po::value<unsigned short>(&c.from_day74_link.port)->default_value(19056))
        ("link-from_day76.host", po::value<std::string>(&c.from_day76_link.host)->default_value("sequencer76"))
        ("link-from_day76.port", po::value<unsigned short>(&c.from_day76_link.port)->default_value(19057))
        ("link-from_day78.host", po::value<std::string>(&c.from_day78_link.host)->default_value("sequencer78"))
        ("link-from_day78.port", po::value<unsigned short>(&c.from_day78_link.port)->default_value(19058))
        ("link-from_day80.host", po::value<std::string>(&c.from_day80_link.host)->default_value("sequencer80"))
        ("link-from_day80.port", po::value<unsigned short>(&c.from_day80_link.port)->default_value(19059))
        ("link-from_day84.host", po::value<std::string>(&c.from_day84_link.host)->default_value("sequencer84"))
        ("link-from_day84.port", po::value<unsigned short>(&c.from_day84_link.port)->default_value(19060))
        ("link-from_day88.host", po::value<std::string>(&c.from_day88_link.host)->default_value("sequencer88"))
        ("link-from_day88.port", po::value<unsigned short>(&c.from_day88_link.port)->default_value(19061))
        ("link-from_day90.host", po::value<std::string>(&c.from_day90_link.host)->default_value("sequencer90"))
        ("link-from_day90.port", po::value<unsigned short>(&c.from_day90_link.port)->default_value(19062))
        ("link-sequenced64.host", po::value<std::string>(&c.sequenced64_link.host)->default_value("board64"))
        ("link-sequenced64.port", po::value<unsigned short>(&c.sequenced64_link.port)->default_value(19063))
        ("link-sequenced54.host", po::value<std::string>(&c.sequenced54_link.host)->default_value("board54"))
        ("link-sequenced54.port", po::value<unsigned short>(&c.sequenced54_link.port)->default_value(19064))
        ("link-sequenced50.host", po::value<std::string>(&c.sequenced50_link.host)->default_value("board50"))
        ("link-sequenced50.port", po::value<unsigned short>(&c.sequenced50_link.port)->default_value(19065))
        ("link-sequenced82.host", po::value<std::string>(&c.sequenced82_link.host)->default_value("board82"))
        ("link-sequenced82.port", po::value<unsigned short>(&c.sequenced82_link.port)->default_value(19066))
        ("link-sequenced52.host", po::value<std::string>(&c.sequenced52_link.host)->default_value("board52"))
        ("link-sequenced52.port", po::value<unsigned short>(&c.sequenced52_link.port)->default_value(19067))
        ("link-sequenced56.host", po::value<std::string>(&c.sequenced56_link.host)->default_value("board56"))
        ("link-sequenced56.port", po::value<unsigned short>(&c.sequenced56_link.port)->default_value(19068))
        ("link-sequenced58.host", po::value<std::string>(&c.sequenced58_link.host)->default_value("board58"))
        ("link-sequenced58.port", po::value<unsigned short>(&c.sequenced58_link.port)->default_value(19069))
        ("link-sequenced60.host", po::value<std::string>(&c.sequenced60_link.host)->default_value("board60"))
        ("link-sequenced60.port", po::value<unsigned short>(&c.sequenced60_link.port)->default_value(19070))
        ("link-sequenced61.host", po::value<std::string>(&c.sequenced61_link.host)->default_value("board61"))
        ("link-sequenced61.port", po::value<unsigned short>(&c.sequenced61_link.port)->default_value(19071))
        ("link-sequenced62.host", po::value<std::string>(&c.sequenced62_link.host)->default_value("board62"))
        ("link-sequenced62.port", po::value<unsigned short>(&c.sequenced62_link.port)->default_value(19072))
        ("link-sequenced68.host", po::value<std::string>(&c.sequenced68_link.host)->default_value("board68"))
        ("link-sequenced68.port", po::value<unsigned short>(&c.sequenced68_link.port)->default_value(19073))
        ("link-sequenced70.host", po::value<std::string>(&c.sequenced70_link.host)->default_value("board70"))
        ("link-sequenced70.port", po::value<unsigned short>(&c.sequenced70_link.port)->default_value(19074))
        ("link-sequenced71.host", po::value<std::string>(&c.sequenced71_link.host)->default_value("board71"))
        ("link-sequenced71.port", po::value<unsigned short>(&c.sequenced71_link.port)->default_value(19075))
        ("link-sequenced72.host", po::value<std::string>(&c.sequenced72_link.host)->default_value("board72"))
        ("link-sequenced72.port", po::value<unsigned short>(&c.sequenced72_link.port)->default_value(19076))
        ("link-sequenced74.host", po::value<std::string>(&c.sequenced74_link.host)->default_value("board74"))
        ("link-sequenced74.port", po::value<unsigned short>(&c.sequenced74_link.port)->default_value(19077))
        ("link-sequenced76.host", po::value<std::string>(&c.sequenced76_link.host)->default_value("board76"))
        ("link-sequenced76.port", po::value<unsigned short>(&c.sequenced76_link.port)->default_value(19078))
        ("link-sequenced78.host", po::value<std::string>(&c.sequenced78_link.host)->default_value("board78"))
        ("link-sequenced78.port", po::value<unsigned short>(&c.sequenced78_link.port)->default_value(19079))
        ("link-sequenced80.host", po::value<std::string>(&c.sequenced80_link.host)->default_value("board80"))
        ("link-sequenced80.port", po::value<unsigned short>(&c.sequenced80_link.port)->default_value(19080))
        ("link-sequenced84.host", po::value<std::string>(&c.sequenced84_link.host)->default_value("board84"))
        ("link-sequenced84.port", po::value<unsigned short>(&c.sequenced84_link.port)->default_value(19081))
        ("link-sequenced88.host", po::value<std::string>(&c.sequenced88_link.host)->default_value("board88"))
        ("link-sequenced88.port", po::value<unsigned short>(&c.sequenced88_link.port)->default_value(19082))
        ("link-sequenced90.host", po::value<std::string>(&c.sequenced90_link.host)->default_value("board90"))
        ("link-sequenced90.port", po::value<unsigned short>(&c.sequenced90_link.port)->default_value(19083))
        ("link-to_clients64_gateway64.host", po::value<std::string>(&c.to_clients64_gateway64_link.host)->default_value("gateway64"))
        ("link-to_clients64_gateway64.port", po::value<unsigned short>(&c.to_clients64_gateway64_link.port)->default_value(19084))
        ("link-to_clients64_gatewayconvenience.host", po::value<std::string>(&c.to_clients64_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients64_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients64_gatewayconvenience_link.port)->default_value(19085))
        ("link-to_clients54_gateway54.host", po::value<std::string>(&c.to_clients54_gateway54_link.host)->default_value("gateway54"))
        ("link-to_clients54_gateway54.port", po::value<unsigned short>(&c.to_clients54_gateway54_link.port)->default_value(19086))
        ("link-to_clients54_gatewayconvenience.host", po::value<std::string>(&c.to_clients54_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients54_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients54_gatewayconvenience_link.port)->default_value(19087))
        ("link-to_clients50_gateway50.host", po::value<std::string>(&c.to_clients50_gateway50_link.host)->default_value("gateway50"))
        ("link-to_clients50_gateway50.port", po::value<unsigned short>(&c.to_clients50_gateway50_link.port)->default_value(19088))
        ("link-to_clients50_gatewayconvenience.host", po::value<std::string>(&c.to_clients50_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients50_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients50_gatewayconvenience_link.port)->default_value(19089))
        ("link-to_clients82_gateway82.host", po::value<std::string>(&c.to_clients82_gateway82_link.host)->default_value("gateway82"))
        ("link-to_clients82_gateway82.port", po::value<unsigned short>(&c.to_clients82_gateway82_link.port)->default_value(19090))
        ("link-to_clients82_gatewayconvenience.host", po::value<std::string>(&c.to_clients82_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients82_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients82_gatewayconvenience_link.port)->default_value(19091))
        ("link-to_clients52_gateway52.host", po::value<std::string>(&c.to_clients52_gateway52_link.host)->default_value("gateway52"))
        ("link-to_clients52_gateway52.port", po::value<unsigned short>(&c.to_clients52_gateway52_link.port)->default_value(19092))
        ("link-to_clients52_gatewayconvenience.host", po::value<std::string>(&c.to_clients52_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients52_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients52_gatewayconvenience_link.port)->default_value(19093))
        ("link-to_clients56_gateway56.host", po::value<std::string>(&c.to_clients56_gateway56_link.host)->default_value("gateway56"))
        ("link-to_clients56_gateway56.port", po::value<unsigned short>(&c.to_clients56_gateway56_link.port)->default_value(19094))
        ("link-to_clients56_gatewayconvenience.host", po::value<std::string>(&c.to_clients56_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients56_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients56_gatewayconvenience_link.port)->default_value(19095))
        ("link-to_clients58_gateway58.host", po::value<std::string>(&c.to_clients58_gateway58_link.host)->default_value("gateway58"))
        ("link-to_clients58_gateway58.port", po::value<unsigned short>(&c.to_clients58_gateway58_link.port)->default_value(19096))
        ("link-to_clients58_gatewayconvenience.host", po::value<std::string>(&c.to_clients58_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients58_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients58_gatewayconvenience_link.port)->default_value(19097))
        ("link-to_clients60_gateway60.host", po::value<std::string>(&c.to_clients60_gateway60_link.host)->default_value("gateway60"))
        ("link-to_clients60_gateway60.port", po::value<unsigned short>(&c.to_clients60_gateway60_link.port)->default_value(19098))
        ("link-to_clients60_gatewayconvenience.host", po::value<std::string>(&c.to_clients60_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients60_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients60_gatewayconvenience_link.port)->default_value(19099))
        ("link-to_clients61_gateway61.host", po::value<std::string>(&c.to_clients61_gateway61_link.host)->default_value("gateway61"))
        ("link-to_clients61_gateway61.port", po::value<unsigned short>(&c.to_clients61_gateway61_link.port)->default_value(19100))
        ("link-to_clients61_gatewayconvenience.host", po::value<std::string>(&c.to_clients61_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients61_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients61_gatewayconvenience_link.port)->default_value(19101))
        ("link-to_clients62_gateway62.host", po::value<std::string>(&c.to_clients62_gateway62_link.host)->default_value("gateway62"))
        ("link-to_clients62_gateway62.port", po::value<unsigned short>(&c.to_clients62_gateway62_link.port)->default_value(19102))
        ("link-to_clients62_gatewayconvenience.host", po::value<std::string>(&c.to_clients62_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients62_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients62_gatewayconvenience_link.port)->default_value(19103))
        ("link-to_clients68_gateway68.host", po::value<std::string>(&c.to_clients68_gateway68_link.host)->default_value("gateway68"))
        ("link-to_clients68_gateway68.port", po::value<unsigned short>(&c.to_clients68_gateway68_link.port)->default_value(19104))
        ("link-to_clients68_gatewayconvenience.host", po::value<std::string>(&c.to_clients68_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients68_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients68_gatewayconvenience_link.port)->default_value(19105))
        ("link-to_clients70_gateway70.host", po::value<std::string>(&c.to_clients70_gateway70_link.host)->default_value("gateway70"))
        ("link-to_clients70_gateway70.port", po::value<unsigned short>(&c.to_clients70_gateway70_link.port)->default_value(19106))
        ("link-to_clients70_gatewayconvenience.host", po::value<std::string>(&c.to_clients70_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients70_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients70_gatewayconvenience_link.port)->default_value(19107))
        ("link-to_clients71_gateway71.host", po::value<std::string>(&c.to_clients71_gateway71_link.host)->default_value("gateway71"))
        ("link-to_clients71_gateway71.port", po::value<unsigned short>(&c.to_clients71_gateway71_link.port)->default_value(19108))
        ("link-to_clients71_gatewayconvenience.host", po::value<std::string>(&c.to_clients71_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients71_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients71_gatewayconvenience_link.port)->default_value(19109))
        ("link-to_clients72_gateway72.host", po::value<std::string>(&c.to_clients72_gateway72_link.host)->default_value("gateway72"))
        ("link-to_clients72_gateway72.port", po::value<unsigned short>(&c.to_clients72_gateway72_link.port)->default_value(19110))
        ("link-to_clients72_gatewayconvenience.host", po::value<std::string>(&c.to_clients72_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients72_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients72_gatewayconvenience_link.port)->default_value(19111))
        ("link-to_clients74_gateway74.host", po::value<std::string>(&c.to_clients74_gateway74_link.host)->default_value("gateway74"))
        ("link-to_clients74_gateway74.port", po::value<unsigned short>(&c.to_clients74_gateway74_link.port)->default_value(19112))
        ("link-to_clients74_gatewayconvenience.host", po::value<std::string>(&c.to_clients74_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients74_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients74_gatewayconvenience_link.port)->default_value(19113))
        ("link-to_clients76_gateway76.host", po::value<std::string>(&c.to_clients76_gateway76_link.host)->default_value("gateway76"))
        ("link-to_clients76_gateway76.port", po::value<unsigned short>(&c.to_clients76_gateway76_link.port)->default_value(19114))
        ("link-to_clients76_gatewayconvenience.host", po::value<std::string>(&c.to_clients76_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients76_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients76_gatewayconvenience_link.port)->default_value(19115))
        ("link-to_clients78_gateway78.host", po::value<std::string>(&c.to_clients78_gateway78_link.host)->default_value("gateway78"))
        ("link-to_clients78_gateway78.port", po::value<unsigned short>(&c.to_clients78_gateway78_link.port)->default_value(19116))
        ("link-to_clients78_gatewayconvenience.host", po::value<std::string>(&c.to_clients78_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients78_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients78_gatewayconvenience_link.port)->default_value(19117))
        ("link-to_clients80_gateway80.host", po::value<std::string>(&c.to_clients80_gateway80_link.host)->default_value("gateway80"))
        ("link-to_clients80_gateway80.port", po::value<unsigned short>(&c.to_clients80_gateway80_link.port)->default_value(19118))
        ("link-to_clients80_gatewayconvenience.host", po::value<std::string>(&c.to_clients80_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients80_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients80_gatewayconvenience_link.port)->default_value(19119))
        ("link-to_clients84_gateway84.host", po::value<std::string>(&c.to_clients84_gateway84_link.host)->default_value("gateway84"))
        ("link-to_clients84_gateway84.port", po::value<unsigned short>(&c.to_clients84_gateway84_link.port)->default_value(19120))
        ("link-to_clients84_gatewayconvenience.host", po::value<std::string>(&c.to_clients84_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients84_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients84_gatewayconvenience_link.port)->default_value(19121))
        ("link-to_clients88_gateway88.host", po::value<std::string>(&c.to_clients88_gateway88_link.host)->default_value("gateway88"))
        ("link-to_clients88_gateway88.port", po::value<unsigned short>(&c.to_clients88_gateway88_link.port)->default_value(19122))
        ("link-to_clients88_gatewayconvenience.host", po::value<std::string>(&c.to_clients88_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients88_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients88_gatewayconvenience_link.port)->default_value(19123))
        ("link-to_clients90_gateway90.host", po::value<std::string>(&c.to_clients90_gateway90_link.host)->default_value("gateway90"))
        ("link-to_clients90_gateway90.port", po::value<unsigned short>(&c.to_clients90_gateway90_link.port)->default_value(19124))
        ("link-to_clients90_gatewayconvenience.host", po::value<std::string>(&c.to_clients90_gatewayconvenience_link.host)->default_value("gatewayconvenience"))
        ("link-to_clients90_gatewayconvenience.port", po::value<unsigned short>(&c.to_clients90_gatewayconvenience_link.port)->default_value(19125))
        ("link-to_equity.host", po::value<std::string>(&c.to_equity_link.host)->default_value("equity"))
        ("link-to_equity.port", po::value<unsigned short>(&c.to_equity_link.port)->default_value(19126))
        ("link-to_equityoptions.host", po::value<std::string>(&c.to_equityoptions_link.host)->default_value("equityoptions"))
        ("link-to_equityoptions.port", po::value<unsigned short>(&c.to_equityoptions_link.port)->default_value(19127))
        ("link-to_rates.host", po::value<std::string>(&c.to_rates_link.host)->default_value("rates"))
        ("link-to_rates.port", po::value<unsigned short>(&c.to_rates_link.port)->default_value(19128))
        ("link-to_rateoptions.host", po::value<std::string>(&c.to_rateoptions_link.host)->default_value("rateoptions"))
        ("link-to_rateoptions.port", po::value<unsigned short>(&c.to_rateoptions_link.port)->default_value(19129))
        ("link-to_fxfutures.host", po::value<std::string>(&c.to_fxfutures_link.host)->default_value("fxfutures"))
        ("link-to_fxfutures.port", po::value<unsigned short>(&c.to_fxfutures_link.port)->default_value(19130))
        ("link-to_commodityfutures.host", po::value<std::string>(&c.to_commodityfutures_link.host)->default_value("commodityfutures"))
        ("link-to_commodityfutures.port", po::value<unsigned short>(&c.to_commodityfutures_link.port)->default_value(19131))
        ("link-to_equityfutures318.host", po::value<std::string>(&c.to_equityfutures318_link.host)->default_value("equityfutures318"))
        ("link-to_equityfutures318.port", po::value<unsigned short>(&c.to_equityfutures318_link.port)->default_value(19132))
        ("link-to_equityoptions319.host", po::value<std::string>(&c.to_equityoptions319_link.host)->default_value("equityoptions319"))
        ("link-to_equityoptions319.port", po::value<unsigned short>(&c.to_equityoptions319_link.port)->default_value(19133))
        ("link-to_fxoptions.host", po::value<std::string>(&c.to_fxoptions_link.host)->default_value("fxoptions"))
        ("link-to_fxoptions.port", po::value<unsigned short>(&c.to_fxoptions_link.port)->default_value(19134))
        ("link-to_channel324.host", po::value<std::string>(&c.to_channel324_link.host)->default_value("channel324"))
        ("link-to_channel324.port", po::value<unsigned short>(&c.to_channel324_link.port)->default_value(19135))
        ("link-to_eventbasedcontracts.host", po::value<std::string>(&c.to_eventbasedcontracts_link.host)->default_value("eventbasedcontracts"))
        ("link-to_eventbasedcontracts.port", po::value<unsigned short>(&c.to_eventbasedcontracts_link.port)->default_value(19136))
        ("link-to_eventcontractsii.host", po::value<std::string>(&c.to_eventcontractsii_link.host)->default_value("eventcontractsii"))
        ("link-to_eventcontractsii.port", po::value<unsigned short>(&c.to_eventcontractsii_link.port)->default_value(19137))
        ("link-to_cbotcommodityfutures.host", po::value<std::string>(&c.to_cbotcommodityfutures_link.host)->default_value("cbotcommodityfutures"))
        ("link-to_cbotcommodityfutures.port", po::value<unsigned short>(&c.to_cbotcommodityfutures_link.port)->default_value(19138))
        ("link-to_cbotcommodityoptions.host", po::value<std::string>(&c.to_cbotcommodityoptions_link.host)->default_value("cbotcommodityoptions"))
        ("link-to_cbotcommodityoptions.port", po::value<unsigned short>(&c.to_cbotcommodityoptions_link.port)->default_value(19139))
        ("link-to_cbotinterestratefutures.host", po::value<std::string>(&c.to_cbotinterestratefutures_link.host)->default_value("cbotinterestratefutures"))
        ("link-to_cbotinterestratefutures.port", po::value<unsigned short>(&c.to_cbotinterestratefutures_link.port)->default_value(19140))
        ("link-to_cbotinterestrateoptions.host", po::value<std::string>(&c.to_cbotinterestrateoptions_link.host)->default_value("cbotinterestrateoptions"))
        ("link-to_cbotinterestrateoptions.port", po::value<unsigned short>(&c.to_cbotinterestrateoptions_link.port)->default_value(19141))
        ("link-to_cbotinterestratefuturesii.host", po::value<std::string>(&c.to_cbotinterestratefuturesii_link.host)->default_value("cbotinterestratefuturesii"))
        ("link-to_cbotinterestratefuturesii.port", po::value<unsigned short>(&c.to_cbotinterestratefuturesii_link.port)->default_value(19142))
        ("link-to_channel352.host", po::value<std::string>(&c.to_channel352_link.host)->default_value("channel352"))
        ("link-to_channel352.port", po::value<unsigned short>(&c.to_channel352_link.port)->default_value(19143))
        ("link-to_channel353.host", po::value<std::string>(&c.to_channel353_link.host)->default_value("channel353"))
        ("link-to_channel353.port", po::value<unsigned short>(&c.to_channel353_link.port)->default_value(19144))
        ("link-to_comexoptions.host", po::value<std::string>(&c.to_comexoptions_link.host)->default_value("comexoptions"))
        ("link-to_comexoptions.port", po::value<unsigned short>(&c.to_comexoptions_link.port)->default_value(19145))
        ("link-to_nymexcrudeandcruderefinedfutures.host", po::value<std::string>(&c.to_nymexcrudeandcruderefinedfutures_link.host)->default_value("nymexcrudeandcruderefinedfutures"))
        ("link-to_nymexcrudeandcruderefinedfutures.port", po::value<unsigned short>(&c.to_nymexcrudeandcruderefinedfutures_link.port)->default_value(19146))
        ("link-to_nymexcrudeandcruderefinedoptions.host", po::value<std::string>(&c.to_nymexcrudeandcruderefinedoptions_link.host)->default_value("nymexcrudeandcruderefinedoptions"))
        ("link-to_nymexcrudeandcruderefinedoptions.port", po::value<unsigned short>(&c.to_nymexcrudeandcruderefinedoptions_link.port)->default_value(19147))
        ("link-to_nymexnatgasandothernoncrudeenergyfutures.host", po::value<std::string>(&c.to_nymexnatgasandothernoncrudeenergyfutures_link.host)->default_value("nymexnatgasandothernoncrudeenergyfutures"))
        ("link-to_nymexnatgasandothernoncrudeenergyfutures.port", po::value<unsigned short>(&c.to_nymexnatgasandothernoncrudeenergyfutures_link.port)->default_value(19148))
        ("link-to_bmdfutures.host", po::value<std::string>(&c.to_bmdfutures_link.host)->default_value("bmdfutures"))
        ("link-to_bmdfutures.port", po::value<unsigned short>(&c.to_bmdfutures_link.port)->default_value(19149))
        ("link-to_equityoptions323.host", po::value<std::string>(&c.to_equityoptions323_link.host)->default_value("equityoptions323"))
        ("link-to_equityoptions323.port", po::value<unsigned short>(&c.to_equityoptions323_link.port)->default_value(19150))
        ("link-to_cbotequityindexfutures.host", po::value<std::string>(&c.to_cbotequityindexfutures_link.host)->default_value("cbotequityindexfutures"))
        ("link-to_cbotequityindexfutures.port", po::value<unsigned short>(&c.to_cbotequityindexfutures_link.port)->default_value(19151))
        ("link-to_makerbasic64.host", po::value<std::string>(&c.to_makerbasic64_link.host)->default_value("makerbasic64"))
        ("link-to_makerbasic64.port", po::value<unsigned short>(&c.to_makerbasic64_link.port)->default_value(19152))
        ("link-from_makerbasic64.host", po::value<std::string>(&c.from_makerbasic64_link.host)->default_value("gateway64"))
        ("link-from_makerbasic64.port", po::value<unsigned short>(&c.from_makerbasic64_link.port)->default_value(19153))
        ("link-to_takerbasic64.host", po::value<std::string>(&c.to_takerbasic64_link.host)->default_value("takerbasic64"))
        ("link-to_takerbasic64.port", po::value<unsigned short>(&c.to_takerbasic64_link.port)->default_value(19154))
        ("link-from_takerbasic64.host", po::value<std::string>(&c.from_takerbasic64_link.host)->default_value("gateway64"))
        ("link-from_takerbasic64.port", po::value<unsigned short>(&c.from_takerbasic64_link.port)->default_value(19155))
        ("link-to_makerbasic54.host", po::value<std::string>(&c.to_makerbasic54_link.host)->default_value("makerbasic54"))
        ("link-to_makerbasic54.port", po::value<unsigned short>(&c.to_makerbasic54_link.port)->default_value(19156))
        ("link-from_makerbasic54.host", po::value<std::string>(&c.from_makerbasic54_link.host)->default_value("gateway54"))
        ("link-from_makerbasic54.port", po::value<unsigned short>(&c.from_makerbasic54_link.port)->default_value(19157))
        ("link-to_takerbasic54.host", po::value<std::string>(&c.to_takerbasic54_link.host)->default_value("takerbasic54"))
        ("link-to_takerbasic54.port", po::value<unsigned short>(&c.to_takerbasic54_link.port)->default_value(19158))
        ("link-from_takerbasic54.host", po::value<std::string>(&c.from_takerbasic54_link.host)->default_value("gateway54"))
        ("link-from_takerbasic54.port", po::value<unsigned short>(&c.from_takerbasic54_link.port)->default_value(19159))
        ("link-to_makerbasic50.host", po::value<std::string>(&c.to_makerbasic50_link.host)->default_value("makerbasic50"))
        ("link-to_makerbasic50.port", po::value<unsigned short>(&c.to_makerbasic50_link.port)->default_value(19160))
        ("link-from_makerbasic50.host", po::value<std::string>(&c.from_makerbasic50_link.host)->default_value("gateway50"))
        ("link-from_makerbasic50.port", po::value<unsigned short>(&c.from_makerbasic50_link.port)->default_value(19161))
        ("link-to_takerbasic50.host", po::value<std::string>(&c.to_takerbasic50_link.host)->default_value("takerbasic50"))
        ("link-to_takerbasic50.port", po::value<unsigned short>(&c.to_takerbasic50_link.port)->default_value(19162))
        ("link-from_takerbasic50.host", po::value<std::string>(&c.from_takerbasic50_link.host)->default_value("gateway50"))
        ("link-from_takerbasic50.port", po::value<unsigned short>(&c.from_takerbasic50_link.port)->default_value(19163))
        ("link-to_makerbasic82.host", po::value<std::string>(&c.to_makerbasic82_link.host)->default_value("makerbasic82"))
        ("link-to_makerbasic82.port", po::value<unsigned short>(&c.to_makerbasic82_link.port)->default_value(19164))
        ("link-from_makerbasic82.host", po::value<std::string>(&c.from_makerbasic82_link.host)->default_value("gateway82"))
        ("link-from_makerbasic82.port", po::value<unsigned short>(&c.from_makerbasic82_link.port)->default_value(19165))
        ("link-to_takerbasic82.host", po::value<std::string>(&c.to_takerbasic82_link.host)->default_value("takerbasic82"))
        ("link-to_takerbasic82.port", po::value<unsigned short>(&c.to_takerbasic82_link.port)->default_value(19166))
        ("link-from_takerbasic82.host", po::value<std::string>(&c.from_takerbasic82_link.host)->default_value("gateway82"))
        ("link-from_takerbasic82.port", po::value<unsigned short>(&c.from_takerbasic82_link.port)->default_value(19167))
        ("link-to_makerbasic52.host", po::value<std::string>(&c.to_makerbasic52_link.host)->default_value("makerbasic52"))
        ("link-to_makerbasic52.port", po::value<unsigned short>(&c.to_makerbasic52_link.port)->default_value(19168))
        ("link-from_makerbasic52.host", po::value<std::string>(&c.from_makerbasic52_link.host)->default_value("gateway52"))
        ("link-from_makerbasic52.port", po::value<unsigned short>(&c.from_makerbasic52_link.port)->default_value(19169))
        ("link-to_takerbasic52.host", po::value<std::string>(&c.to_takerbasic52_link.host)->default_value("takerbasic52"))
        ("link-to_takerbasic52.port", po::value<unsigned short>(&c.to_takerbasic52_link.port)->default_value(19170))
        ("link-from_takerbasic52.host", po::value<std::string>(&c.from_takerbasic52_link.host)->default_value("gateway52"))
        ("link-from_takerbasic52.port", po::value<unsigned short>(&c.from_takerbasic52_link.port)->default_value(19171))
        ("link-to_makerbasic56.host", po::value<std::string>(&c.to_makerbasic56_link.host)->default_value("makerbasic56"))
        ("link-to_makerbasic56.port", po::value<unsigned short>(&c.to_makerbasic56_link.port)->default_value(19172))
        ("link-from_makerbasic56.host", po::value<std::string>(&c.from_makerbasic56_link.host)->default_value("gateway56"))
        ("link-from_makerbasic56.port", po::value<unsigned short>(&c.from_makerbasic56_link.port)->default_value(19173))
        ("link-to_takerbasic56.host", po::value<std::string>(&c.to_takerbasic56_link.host)->default_value("takerbasic56"))
        ("link-to_takerbasic56.port", po::value<unsigned short>(&c.to_takerbasic56_link.port)->default_value(19174))
        ("link-from_takerbasic56.host", po::value<std::string>(&c.from_takerbasic56_link.host)->default_value("gateway56"))
        ("link-from_takerbasic56.port", po::value<unsigned short>(&c.from_takerbasic56_link.port)->default_value(19175))
        ("link-to_makerbasic58.host", po::value<std::string>(&c.to_makerbasic58_link.host)->default_value("makerbasic58"))
        ("link-to_makerbasic58.port", po::value<unsigned short>(&c.to_makerbasic58_link.port)->default_value(19176))
        ("link-from_makerbasic58.host", po::value<std::string>(&c.from_makerbasic58_link.host)->default_value("gateway58"))
        ("link-from_makerbasic58.port", po::value<unsigned short>(&c.from_makerbasic58_link.port)->default_value(19177))
        ("link-to_takerbasic58.host", po::value<std::string>(&c.to_takerbasic58_link.host)->default_value("takerbasic58"))
        ("link-to_takerbasic58.port", po::value<unsigned short>(&c.to_takerbasic58_link.port)->default_value(19178))
        ("link-from_takerbasic58.host", po::value<std::string>(&c.from_takerbasic58_link.host)->default_value("gateway58"))
        ("link-from_takerbasic58.port", po::value<unsigned short>(&c.from_takerbasic58_link.port)->default_value(19179))
        ("link-to_makerbasic60.host", po::value<std::string>(&c.to_makerbasic60_link.host)->default_value("makerbasic60"))
        ("link-to_makerbasic60.port", po::value<unsigned short>(&c.to_makerbasic60_link.port)->default_value(19180))
        ("link-from_makerbasic60.host", po::value<std::string>(&c.from_makerbasic60_link.host)->default_value("gateway60"))
        ("link-from_makerbasic60.port", po::value<unsigned short>(&c.from_makerbasic60_link.port)->default_value(19181))
        ("link-to_takerbasic60.host", po::value<std::string>(&c.to_takerbasic60_link.host)->default_value("takerbasic60"))
        ("link-to_takerbasic60.port", po::value<unsigned short>(&c.to_takerbasic60_link.port)->default_value(19182))
        ("link-from_takerbasic60.host", po::value<std::string>(&c.from_takerbasic60_link.host)->default_value("gateway60"))
        ("link-from_takerbasic60.port", po::value<unsigned short>(&c.from_takerbasic60_link.port)->default_value(19183))
        ("link-to_makerbasic62.host", po::value<std::string>(&c.to_makerbasic62_link.host)->default_value("makerbasic62"))
        ("link-to_makerbasic62.port", po::value<unsigned short>(&c.to_makerbasic62_link.port)->default_value(19184))
        ("link-from_makerbasic62.host", po::value<std::string>(&c.from_makerbasic62_link.host)->default_value("gateway62"))
        ("link-from_makerbasic62.port", po::value<unsigned short>(&c.from_makerbasic62_link.port)->default_value(19185))
        ("link-to_takerbasic62.host", po::value<std::string>(&c.to_takerbasic62_link.host)->default_value("takerbasic62"))
        ("link-to_takerbasic62.port", po::value<unsigned short>(&c.to_takerbasic62_link.port)->default_value(19186))
        ("link-from_takerbasic62.host", po::value<std::string>(&c.from_takerbasic62_link.host)->default_value("gateway62"))
        ("link-from_takerbasic62.port", po::value<unsigned short>(&c.from_takerbasic62_link.port)->default_value(19187))
        ("link-to_makerbasic68.host", po::value<std::string>(&c.to_makerbasic68_link.host)->default_value("makerbasic68"))
        ("link-to_makerbasic68.port", po::value<unsigned short>(&c.to_makerbasic68_link.port)->default_value(19188))
        ("link-from_makerbasic68.host", po::value<std::string>(&c.from_makerbasic68_link.host)->default_value("gateway68"))
        ("link-from_makerbasic68.port", po::value<unsigned short>(&c.from_makerbasic68_link.port)->default_value(19189))
        ("link-to_takerbasic68.host", po::value<std::string>(&c.to_takerbasic68_link.host)->default_value("takerbasic68"))
        ("link-to_takerbasic68.port", po::value<unsigned short>(&c.to_takerbasic68_link.port)->default_value(19190))
        ("link-from_takerbasic68.host", po::value<std::string>(&c.from_takerbasic68_link.host)->default_value("gateway68"))
        ("link-from_takerbasic68.port", po::value<unsigned short>(&c.from_takerbasic68_link.port)->default_value(19191))
        ("link-to_makerbasic70.host", po::value<std::string>(&c.to_makerbasic70_link.host)->default_value("makerbasic70"))
        ("link-to_makerbasic70.port", po::value<unsigned short>(&c.to_makerbasic70_link.port)->default_value(19192))
        ("link-from_makerbasic70.host", po::value<std::string>(&c.from_makerbasic70_link.host)->default_value("gateway70"))
        ("link-from_makerbasic70.port", po::value<unsigned short>(&c.from_makerbasic70_link.port)->default_value(19193))
        ("link-to_takerbasic70.host", po::value<std::string>(&c.to_takerbasic70_link.host)->default_value("takerbasic70"))
        ("link-to_takerbasic70.port", po::value<unsigned short>(&c.to_takerbasic70_link.port)->default_value(19194))
        ("link-from_takerbasic70.host", po::value<std::string>(&c.from_takerbasic70_link.host)->default_value("gateway70"))
        ("link-from_takerbasic70.port", po::value<unsigned short>(&c.from_takerbasic70_link.port)->default_value(19195))
        ("link-to_makerbasic72.host", po::value<std::string>(&c.to_makerbasic72_link.host)->default_value("makerbasic72"))
        ("link-to_makerbasic72.port", po::value<unsigned short>(&c.to_makerbasic72_link.port)->default_value(19196))
        ("link-from_makerbasic72.host", po::value<std::string>(&c.from_makerbasic72_link.host)->default_value("gateway72"))
        ("link-from_makerbasic72.port", po::value<unsigned short>(&c.from_makerbasic72_link.port)->default_value(19197))
        ("link-to_takerbasic72.host", po::value<std::string>(&c.to_takerbasic72_link.host)->default_value("takerbasic72"))
        ("link-to_takerbasic72.port", po::value<unsigned short>(&c.to_takerbasic72_link.port)->default_value(19198))
        ("link-from_takerbasic72.host", po::value<std::string>(&c.from_takerbasic72_link.host)->default_value("gateway72"))
        ("link-from_takerbasic72.port", po::value<unsigned short>(&c.from_takerbasic72_link.port)->default_value(19199))
        ("link-to_makerbasic74.host", po::value<std::string>(&c.to_makerbasic74_link.host)->default_value("makerbasic74"))
        ("link-to_makerbasic74.port", po::value<unsigned short>(&c.to_makerbasic74_link.port)->default_value(19200))
        ("link-from_makerbasic74.host", po::value<std::string>(&c.from_makerbasic74_link.host)->default_value("gateway74"))
        ("link-from_makerbasic74.port", po::value<unsigned short>(&c.from_makerbasic74_link.port)->default_value(19201))
        ("link-to_takerbasic74.host", po::value<std::string>(&c.to_takerbasic74_link.host)->default_value("takerbasic74"))
        ("link-to_takerbasic74.port", po::value<unsigned short>(&c.to_takerbasic74_link.port)->default_value(19202))
        ("link-from_takerbasic74.host", po::value<std::string>(&c.from_takerbasic74_link.host)->default_value("gateway74"))
        ("link-from_takerbasic74.port", po::value<unsigned short>(&c.from_takerbasic74_link.port)->default_value(19203))
        ("link-to_makerbasic76.host", po::value<std::string>(&c.to_makerbasic76_link.host)->default_value("makerbasic76"))
        ("link-to_makerbasic76.port", po::value<unsigned short>(&c.to_makerbasic76_link.port)->default_value(19204))
        ("link-from_makerbasic76.host", po::value<std::string>(&c.from_makerbasic76_link.host)->default_value("gateway76"))
        ("link-from_makerbasic76.port", po::value<unsigned short>(&c.from_makerbasic76_link.port)->default_value(19205))
        ("link-to_takerbasic76.host", po::value<std::string>(&c.to_takerbasic76_link.host)->default_value("takerbasic76"))
        ("link-to_takerbasic76.port", po::value<unsigned short>(&c.to_takerbasic76_link.port)->default_value(19206))
        ("link-from_takerbasic76.host", po::value<std::string>(&c.from_takerbasic76_link.host)->default_value("gateway76"))
        ("link-from_takerbasic76.port", po::value<unsigned short>(&c.from_takerbasic76_link.port)->default_value(19207))
        ("link-to_makerbasic78.host", po::value<std::string>(&c.to_makerbasic78_link.host)->default_value("makerbasic78"))
        ("link-to_makerbasic78.port", po::value<unsigned short>(&c.to_makerbasic78_link.port)->default_value(19208))
        ("link-from_makerbasic78.host", po::value<std::string>(&c.from_makerbasic78_link.host)->default_value("gateway78"))
        ("link-from_makerbasic78.port", po::value<unsigned short>(&c.from_makerbasic78_link.port)->default_value(19209))
        ("link-to_takerbasic78.host", po::value<std::string>(&c.to_takerbasic78_link.host)->default_value("takerbasic78"))
        ("link-to_takerbasic78.port", po::value<unsigned short>(&c.to_takerbasic78_link.port)->default_value(19210))
        ("link-from_takerbasic78.host", po::value<std::string>(&c.from_takerbasic78_link.host)->default_value("gateway78"))
        ("link-from_takerbasic78.port", po::value<unsigned short>(&c.from_takerbasic78_link.port)->default_value(19211))
        ("link-to_makerbasic80.host", po::value<std::string>(&c.to_makerbasic80_link.host)->default_value("makerbasic80"))
        ("link-to_makerbasic80.port", po::value<unsigned short>(&c.to_makerbasic80_link.port)->default_value(19212))
        ("link-from_makerbasic80.host", po::value<std::string>(&c.from_makerbasic80_link.host)->default_value("gateway80"))
        ("link-from_makerbasic80.port", po::value<unsigned short>(&c.from_makerbasic80_link.port)->default_value(19213))
        ("link-to_takerbasic80.host", po::value<std::string>(&c.to_takerbasic80_link.host)->default_value("takerbasic80"))
        ("link-to_takerbasic80.port", po::value<unsigned short>(&c.to_takerbasic80_link.port)->default_value(19214))
        ("link-from_takerbasic80.host", po::value<std::string>(&c.from_takerbasic80_link.host)->default_value("gateway80"))
        ("link-from_takerbasic80.port", po::value<unsigned short>(&c.from_takerbasic80_link.port)->default_value(19215))
        ("link-to_makerbasic84.host", po::value<std::string>(&c.to_makerbasic84_link.host)->default_value("makerbasic84"))
        ("link-to_makerbasic84.port", po::value<unsigned short>(&c.to_makerbasic84_link.port)->default_value(19216))
        ("link-from_makerbasic84.host", po::value<std::string>(&c.from_makerbasic84_link.host)->default_value("gateway84"))
        ("link-from_makerbasic84.port", po::value<unsigned short>(&c.from_makerbasic84_link.port)->default_value(19217))
        ("link-to_takerbasic84.host", po::value<std::string>(&c.to_takerbasic84_link.host)->default_value("takerbasic84"))
        ("link-to_takerbasic84.port", po::value<unsigned short>(&c.to_takerbasic84_link.port)->default_value(19218))
        ("link-from_takerbasic84.host", po::value<std::string>(&c.from_takerbasic84_link.host)->default_value("gateway84"))
        ("link-from_takerbasic84.port", po::value<unsigned short>(&c.from_takerbasic84_link.port)->default_value(19219))
        ("link-to_makerbasic88.host", po::value<std::string>(&c.to_makerbasic88_link.host)->default_value("makerbasic88"))
        ("link-to_makerbasic88.port", po::value<unsigned short>(&c.to_makerbasic88_link.port)->default_value(19220))
        ("link-from_makerbasic88.host", po::value<std::string>(&c.from_makerbasic88_link.host)->default_value("gateway88"))
        ("link-from_makerbasic88.port", po::value<unsigned short>(&c.from_makerbasic88_link.port)->default_value(19221))
        ("link-to_takerbasic88.host", po::value<std::string>(&c.to_takerbasic88_link.host)->default_value("takerbasic88"))
        ("link-to_takerbasic88.port", po::value<unsigned short>(&c.to_takerbasic88_link.port)->default_value(19222))
        ("link-from_takerbasic88.host", po::value<std::string>(&c.from_takerbasic88_link.host)->default_value("gateway88"))
        ("link-from_takerbasic88.port", po::value<unsigned short>(&c.from_takerbasic88_link.port)->default_value(19223))
        ("link-to_makerbasic90.host", po::value<std::string>(&c.to_makerbasic90_link.host)->default_value("makerbasic90"))
        ("link-to_makerbasic90.port", po::value<unsigned short>(&c.to_makerbasic90_link.port)->default_value(19224))
        ("link-from_makerbasic90.host", po::value<std::string>(&c.from_makerbasic90_link.host)->default_value("gateway90"))
        ("link-from_makerbasic90.port", po::value<unsigned short>(&c.from_makerbasic90_link.port)->default_value(19225))
        ("link-to_takerbasic90.host", po::value<std::string>(&c.to_takerbasic90_link.host)->default_value("takerbasic90"))
        ("link-to_takerbasic90.port", po::value<unsigned short>(&c.to_takerbasic90_link.port)->default_value(19226))
        ("link-from_takerbasic90.host", po::value<std::string>(&c.from_takerbasic90_link.host)->default_value("gateway90"))
        ("link-from_takerbasic90.port", po::value<unsigned short>(&c.from_takerbasic90_link.port)->default_value(19227))
        ("day.64.evening.preopen", po::value<std::string>(&c.day_given[0])->default_value(""))
        ("day.54.evening.preopen", po::value<std::string>(&c.day_given[1])->default_value(""))
        ("day.50.evening.preopen", po::value<std::string>(&c.day_given[2])->default_value(""))
        ("day.82.evening.preopen", po::value<std::string>(&c.day_given[3])->default_value(""))
        ("day.52.evening.preopen", po::value<std::string>(&c.day_given[4])->default_value(""))
        ("day.56.evening.preopen", po::value<std::string>(&c.day_given[5])->default_value(""))
        ("day.58.evening.preopen", po::value<std::string>(&c.day_given[6])->default_value(""))
        ("day.60.midnight.preopen", po::value<std::string>(&c.day_given[7])->default_value(""))
        ("day.62.evening.preopen", po::value<std::string>(&c.day_given[8])->default_value(""))
        ("day.68.evening.preopen", po::value<std::string>(&c.day_given[9])->default_value(""))
        ("day.68.halted.pause", po::value<std::string>(&c.day_given[10])->default_value(""))
        ("day.70.evening.preopen", po::value<std::string>(&c.day_given[11])->default_value(""))
        ("day.70.preopen.preopen", po::value<std::string>(&c.day_given[12])->default_value(""))
        ("day.72.evening.preopen", po::value<std::string>(&c.day_given[13])->default_value(""))
        ("day.74.evening.preopen", po::value<std::string>(&c.day_given[14])->default_value(""))
        ("day.76.evening.preopen", po::value<std::string>(&c.day_given[15])->default_value(""))
        ("day.78.evening.preopen", po::value<std::string>(&c.day_given[16])->default_value(""))
        ("day.80.evening.preopen", po::value<std::string>(&c.day_given[17])->default_value(""))
        ("day.84.evening.preopen", po::value<std::string>(&c.day_given[18])->default_value(""))
        ("day.88.evening.preopen", po::value<std::string>(&c.day_given[19])->default_value(""))
        ("day.88.halted.pause", po::value<std::string>(&c.day_given[20])->default_value(""))
        ("day.90.evening.preopen", po::value<std::string>(&c.day_given[21])->default_value(""))
        ("day.64.evening.nocancel", po::value<std::string>(&c.day_given[22])->default_value(""))
        ("day.54.evening.nocancel", po::value<std::string>(&c.day_given[23])->default_value(""))
        ("day.50.evening.nocancel", po::value<std::string>(&c.day_given[24])->default_value(""))
        ("day.82.evening.nocancel", po::value<std::string>(&c.day_given[25])->default_value(""))
        ("day.52.evening.nocancel", po::value<std::string>(&c.day_given[26])->default_value(""))
        ("day.56.evening.nocancel", po::value<std::string>(&c.day_given[27])->default_value(""))
        ("day.58.evening.nocancel", po::value<std::string>(&c.day_given[28])->default_value(""))
        ("day.62.evening.nocancel", po::value<std::string>(&c.day_given[29])->default_value(""))
        ("day.68.evening.nocancel", po::value<std::string>(&c.day_given[30])->default_value(""))
        ("day.70.evening.nocancel", po::value<std::string>(&c.day_given[31])->default_value(""))
        ("day.72.evening.nocancel", po::value<std::string>(&c.day_given[32])->default_value(""))
        ("day.74.evening.nocancel", po::value<std::string>(&c.day_given[33])->default_value(""))
        ("day.76.evening.nocancel", po::value<std::string>(&c.day_given[34])->default_value(""))
        ("day.78.evening.nocancel", po::value<std::string>(&c.day_given[35])->default_value(""))
        ("day.80.evening.nocancel", po::value<std::string>(&c.day_given[36])->default_value(""))
        ("day.84.evening.nocancel", po::value<std::string>(&c.day_given[37])->default_value(""))
        ("day.88.evening.nocancel", po::value<std::string>(&c.day_given[38])->default_value(""))
        ("day.90.evening.nocancel", po::value<std::string>(&c.day_given[39])->default_value(""))
        ("day.64.evening.open", po::value<std::string>(&c.day_given[40])->default_value(""))
        ("day.54.evening.open", po::value<std::string>(&c.day_given[41])->default_value(""))
        ("day.50.evening.open", po::value<std::string>(&c.day_given[42])->default_value(""))
        ("day.82.evening.open", po::value<std::string>(&c.day_given[43])->default_value(""))
        ("day.52.evening.open", po::value<std::string>(&c.day_given[44])->default_value(""))
        ("day.56.evening.open", po::value<std::string>(&c.day_given[45])->default_value(""))
        ("day.58.evening.open", po::value<std::string>(&c.day_given[46])->default_value(""))
        ("day.62.evening.open", po::value<std::string>(&c.day_given[47])->default_value(""))
        ("day.68.evening.open", po::value<std::string>(&c.day_given[48])->default_value(""))
        ("day.70.evening.open", po::value<std::string>(&c.day_given[49])->default_value(""))
        ("day.72.evening.open", po::value<std::string>(&c.day_given[50])->default_value(""))
        ("day.74.evening.open", po::value<std::string>(&c.day_given[51])->default_value(""))
        ("day.76.evening.open", po::value<std::string>(&c.day_given[52])->default_value(""))
        ("day.78.evening.open", po::value<std::string>(&c.day_given[53])->default_value(""))
        ("day.80.evening.open", po::value<std::string>(&c.day_given[54])->default_value(""))
        ("day.84.evening.open", po::value<std::string>(&c.day_given[55])->default_value(""))
        ("day.88.evening.open", po::value<std::string>(&c.day_given[56])->default_value(""))
        ("day.90.evening.open", po::value<std::string>(&c.day_given[57])->default_value(""))
        ("day.60.midnight.nocancel", po::value<std::string>(&c.day_given[58])->default_value(""))
        ("day.60.midnight.open", po::value<std::string>(&c.day_given[59])->default_value(""))
        ("day.64.evening.close", po::value<std::string>(&c.day_given[60])->default_value(""))
        ("day.54.evening.close", po::value<std::string>(&c.day_given[61])->default_value(""))
        ("day.50.evening.close", po::value<std::string>(&c.day_given[62])->default_value(""))
        ("day.82.evening.close", po::value<std::string>(&c.day_given[63])->default_value(""))
        ("day.52.evening.close", po::value<std::string>(&c.day_given[64])->default_value(""))
        ("day.56.evening.close", po::value<std::string>(&c.day_given[65])->default_value(""))
        ("day.58.evening.close", po::value<std::string>(&c.day_given[66])->default_value(""))
        ("day.60.midnight.close", po::value<std::string>(&c.day_given[67])->default_value(""))
        ("day.62.evening.close", po::value<std::string>(&c.day_given[68])->default_value(""))
        ("day.68.evening.close", po::value<std::string>(&c.day_given[69])->default_value(""))
        ("day.68.halted.close", po::value<std::string>(&c.day_given[70])->default_value(""))
        ("day.70.evening.close", po::value<std::string>(&c.day_given[71])->default_value(""))
        ("day.72.evening.close", po::value<std::string>(&c.day_given[72])->default_value(""))
        ("day.74.evening.close", po::value<std::string>(&c.day_given[73])->default_value(""))
        ("day.76.evening.close", po::value<std::string>(&c.day_given[74])->default_value(""))
        ("day.78.evening.close", po::value<std::string>(&c.day_given[75])->default_value(""))
        ("day.80.evening.close", po::value<std::string>(&c.day_given[76])->default_value(""))
        ("day.84.evening.close", po::value<std::string>(&c.day_given[77])->default_value(""))
        ("day.88.evening.close", po::value<std::string>(&c.day_given[78])->default_value(""))
        ("day.88.halted.close", po::value<std::string>(&c.day_given[79])->default_value(""))
        ("day.90.evening.close", po::value<std::string>(&c.day_given[80])->default_value(""))
        ("recording.directory", po::value<std::string>(&c.recording_directory)->default_value("recordings"))
        ("clock.mode", po::value<std::string>(&c.clock_mode)->default_value("Elapsed"))
        ("clock.start", po::value<std::string>(&c.clock_start)->default_value("16:00"))
        ("clock.end", po::value<std::string>(&c.clock_end)->default_value("16:00"))
        ("clock.day", po::value<std::string>(&c.clock_day)->default_value("venue"))
        ("clock.speed", po::value<int>(&c.clock_speed)->default_value(1))
        ("clock.zone", po::value<std::string>(&c.clock_zone)->default_value("America/Chicago"));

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
        if (c.clock_day != "venue" && c.clock_day != "compressed") { throw std::runtime_error("[clock] day '" + c.clock_day + "' is neither \"venue\", each change at the venue's own time, nor \"compressed\", at the declared seconds"); } for (std::size_t at = 0; at < c.day_given.size(); ++at) { if (c.day_given[at].empty()) { c.day_given[at] = std::string(c.clock_day == "venue" ? day_venue[at] : day_compressed[at]); } }   // the [day] keys left out: the [clock] day's
        sim::resolve_day(day_keys, c.day_given, c.day_at, c.day_off, c.clock_start, c.clock_end);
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
