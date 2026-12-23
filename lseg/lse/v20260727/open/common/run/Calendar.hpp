#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

// The days London Stock Exchange Open trades on, as its schedule Lseg.Lse.Equities.Open.v20260727 states them: a trading day is
// one of its weekdays that is no holiday. An instrument's trading days are the exchange's, less the days it is suspended
// on, from the first day it is listed on. Written from the venue's models: change them, not this file.
namespace sim::calendar {

using Day = std::chrono::sys_days;

constexpr Day on(int year, unsigned month, unsigned day) {
    return Day{ std::chrono::year_month_day{ std::chrono::year(year), std::chrono::month(month), std::chrono::day(day) } };
}

// The days of the week the exchange trades on.
inline constexpr std::array<std::chrono::weekday, 5> weekdays{ std::chrono::Monday, std::chrono::Tuesday, std::chrono::Wednesday, std::chrono::Thursday, std::chrono::Friday };

// The days it does not trade on, though they are such weekdays.
inline constexpr std::array<Day, 0> holidays{  };

// One instrument's days suspended, both included: the board of its instrument model it is on (none for the model's
// unnamed board), its symbol, and the first and last day.
struct Suspension {
    std::string_view board;
    std::string_view symbol;
    Day from;
    Day to;
};

// Every day an instrument is suspended on: its schedule's dated suspensions, and those its engine model's rules work out.
inline constexpr std::array<Suspension, 0> suspensions{};

// Does the exchange trade on a day?
inline constexpr bool trades(Day day) {
    const std::chrono::weekday weekday{ day };
    bool listed = false;
    for (const auto each : weekdays) listed = listed || each == weekday;
    if (!listed) return false;
    for (const auto holiday : holidays) if (holiday == day) return false;
    return true;
}

// Is an instrument suspended on a day?
inline constexpr bool suspended(std::string_view board, std::string_view symbol, Day day) {
    for (const auto& each : suspensions) {
        if (each.board == board && each.symbol == symbol && each.from <= day && day <= each.to) return true;
    }
    return false;
}

// The exchange's first trading day after a day. Its calendar trades on at least one weekday and states finitely many
// holidays, so there always is one. Read by the trading day, which tells the exchange state the day it carries from, and
// by the carry rules that last to a next trading day; each is handed the dates it works from, and reads no clock.
inline constexpr Day next_trading_day(Day day) {
    do {
        day += std::chrono::days(1);
    } while (!trades(day));
    return day;
}

// The exchange's last trading day before a day.
inline constexpr Day previous_trading_day(Day day) {
    do {
        day -= std::chrono::days(1);
    } while (!trades(day));
    return day;
}

// An instrument's first trading day after a day: the exchange's next trading day that it is not suspended on. Its
// suspensions cover finitely many days, so there always is one.
inline constexpr Day next_trading_day(std::string_view board, std::string_view symbol, Day day) {
    do {
        day = next_trading_day(day);
    } while (suspended(board, symbol, day));
    return day;
}

// An instrument's last trading day before a day: the exchange's previous trading day that it is not suspended on.
inline constexpr Day previous_trading_day(std::string_view board, std::string_view symbol, Day day) {
    do {
        day = previous_trading_day(day);
    } while (suspended(board, symbol, day));
    return day;
}

// An instrument's trading days before `today`, from the first day it is listed on: the exchange's trading days less its
// own suspensions. Its first day of trading counts none before it; its fourth, three.
inline std::int64_t trading_days_since(std::string_view board, std::string_view symbol, Day first, Day today) {
    std::int64_t days = 0;
    for (Day day = first; day < today; day += std::chrono::days(1)) {
        if (trades(day) && !suspended(board, symbol, day)) ++days;
    }
    return days;
}

// The whole calendar months from the first day it is listed on to `today`: six on the day six months after it.
inline constexpr std::int64_t months_since(Day first, Day today) {
    if (today < first) return 0;
    const std::chrono::year_month_day from{ first }, to{ today };
    std::int64_t months = (static_cast<int>(to.year()) - static_cast<int>(from.year())) * 12
                        + static_cast<std::int64_t>(static_cast<unsigned>(to.month())) - static_cast<std::int64_t>(static_cast<unsigned>(from.month()));
    if (to.day() < from.day()) --months;
    return months;
}

// The calendar days from the first day it is listed on to `today`.
inline constexpr std::int64_t calendar_days_since(Day first, Day today) {
    return today < first ? 0 : (today - first).count();
}

// A date as an instrument model writes it, YYYY-MM-DD; none where it is not one.
inline std::optional<Day> parse(std::string_view text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') return std::nullopt;
    int parts[3] = { 0, 0, 0 };
    for (std::size_t at = 0, part = 0; at < text.size(); ++at) {
        if (at == 4 || at == 7) { ++part; continue; }
        if (text[at] < '0' || text[at] > '9') return std::nullopt;
        parts[part] = parts[part] * 10 + (text[at] - '0');
    }
    const std::chrono::year_month_day ymd{ std::chrono::year(parts[0]), std::chrono::month(static_cast<unsigned>(parts[1])), std::chrono::day(static_cast<unsigned>(parts[2])) };
    if (!ymd.ok()) return std::nullopt;
    return Day{ ymd };
}

// A session held on the last day the exchange trades before a day of every year.
struct Eve {
    std::string_view session;
    unsigned month;
    unsigned day;
};

inline constexpr std::array<Eve, 2> eves{ {
    { "EarlyClose", 12, 25 },   // Christmas
    { "EarlyClose", 1, 1 },   // the new year
} };

// Is a day the last the exchange trades before that day of the year?
inline constexpr bool last_before(Day day, const Eve& eve) {
    if (!trades(day)) return false;
    const std::chrono::year_month_day at{ day };
    Day due{ at.year() / std::chrono::month(eve.month) / std::chrono::day(eve.day) };
    if (due <= day) due = Day{ (at.year() + std::chrono::years(1)) / std::chrono::month(eve.month) / std::chrono::day(eve.day) };
    return next_trading_day(day) >= due;
}

// The sessions a run holds, by name, apart by commas: those it asks for, `asked`, and on the venue's own day those the
// calendar holds on its business date. A compressed day keeps no calendar's times, and holds what is asked alone.
inline std::string held(std::string_view asked, bool venue_day, Day day) {
    std::string sessions(asked);
    if (!venue_day) return sessions;
    for (const auto& eve : eves) {
        if (last_before(day, eve)) sessions += (sessions.empty() ? "" : ",") + std::string(eve.session);
    }
    return sessions;
}

}  // namespace sim::calendar
