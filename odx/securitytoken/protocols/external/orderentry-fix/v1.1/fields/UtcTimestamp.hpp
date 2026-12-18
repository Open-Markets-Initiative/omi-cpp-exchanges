#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace odxsecuritytoken::order_entry::utc_timestamp {

// the digits text holds from at, count of them: false where one is not a digit
inline bool digits(std::string_view text, std::size_t at, std::size_t count, std::int64_t& number) {
    number = 0;
    for (std::size_t index = at; index < at + count; ++index) {
        const char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        number = number * 10 + (digit - '0');
    }
    return true;
}

// read a UTCTimestamp, YYYYMMDD-HH:MM:SS[.s{1,9}], as nanoseconds since the Unix epoch: false where the text is none
inline bool parse(std::string_view text, std::uint64_t& nanoseconds) {
    if (text.size() < 17 || text[8] != '-' || text[11] != ':' || text[14] != ':') {
        return false;
    }

    std::int64_t year = 0;
    std::int64_t month = 0;
    std::int64_t day = 0;
    std::int64_t hour = 0;
    std::int64_t minute = 0;
    std::int64_t second = 0;

    if (!digits(text, 0, 4, year) || !digits(text, 4, 2, month) || !digits(text, 6, 2, day)
        || !digits(text, 9, 2, hour) || !digits(text, 12, 2, minute) || !digits(text, 15, 2, second)) {
        return false;
    }

    if (month < 1 || month > 12 || day < 1 || day > 31 || hour > 23 || minute > 59 || second > 60 || year < 1970) {
        return false;
    }

    std::int64_t fraction = 0;

    if (text.size() > 17) {
        const std::size_t places = text.size() - 18;
        if (text[17] != '.' || places < 1 || places > 9 || !digits(text, 18, places, fraction)) {
            return false;
        }
        for (std::size_t place = places; place < 9; ++place) {
            fraction *= 10;
        }
    }

    const std::int64_t shifted_year = month <= 2 ? year - 1 : year;
    const std::int64_t era = (shifted_year >= 0 ? shifted_year : shifted_year - 399) / 400;
    const std::int64_t year_of_era = shifted_year - era * 400;
    const std::int64_t day_of_year = (153 * (month > 2 ? month - 3 : month + 9) + 2) / 5 + day - 1;
    const std::int64_t day_of_era = year_of_era * 365 + year_of_era / 4 - year_of_era / 100 + day_of_year;
    const std::int64_t days = era * 146'097 + day_of_era - 719'468;

    nanoseconds = static_cast<std::uint64_t>(((days * 24 + hour) * 60 + minute) * 60 + second) * 1'000'000'000u
        + static_cast<std::uint64_t>(fraction);
    return true;
}

// the digits of value, width of them, from at
inline void place(char* at, std::uint64_t value, const int width) {
    for (int index = width - 1; index >= 0; --index) {
        at[index] = static_cast<char>('0' + value % 10);
        value /= 10;
    }
}

// write nanoseconds since the Unix epoch as a UTCTimestamp, to the millisecond or as much finer as the
// value holds, into out, which has room for 27 characters: where it ends
inline char* format(char* out, const std::uint64_t nanoseconds) {
    const std::int64_t days = static_cast<std::int64_t>(nanoseconds / 86'400'000'000'000u);
    const std::uint64_t in_day = nanoseconds % 86'400'000'000'000u;

    const std::int64_t shifted = days + 719'468;
    const std::int64_t era = shifted / 146'097;
    const std::int64_t of_era = shifted - era * 146'097;
    const std::int64_t year_of_era = (of_era - of_era / 1'460 + of_era / 36'524 - of_era / 146'096) / 365;
    const std::int64_t of_year = of_era - (365 * year_of_era + year_of_era / 4 - year_of_era / 100);
    const std::int64_t shifted_month = (5 * of_year + 2) / 153;
    const std::int64_t day = of_year - (153 * shifted_month + 2) / 5 + 1;
    const std::int64_t month = shifted_month < 10 ? shifted_month + 3 : shifted_month - 9;
    const std::int64_t year = year_of_era + era * 400 + (month <= 2 ? 1 : 0);

    const std::uint64_t seconds = in_day / 1'000'000'000u;
    const std::uint64_t fraction = in_day % 1'000'000'000u;
    const int places = fraction % 1'000'000u == 0 ? 3 : fraction % 1'000u == 0 ? 6 : 9;

    place(out, static_cast<std::uint64_t>(year), 4);
    place(out + 4, static_cast<std::uint64_t>(month), 2);
    place(out + 6, static_cast<std::uint64_t>(day), 2);
    out[8] = '-';
    place(out + 9, seconds / 3'600, 2);
    out[11] = ':';
    place(out + 12, seconds / 60 % 60, 2);
    out[14] = ':';
    place(out + 15, seconds % 60, 2);
    out[17] = '.';
    place(out + 18, places == 3 ? fraction / 1'000'000u : places == 6 ? fraction / 1'000u : fraction, places);

    return out + 18 + places;
}

}
