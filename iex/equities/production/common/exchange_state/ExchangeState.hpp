#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace sim::components {

// A buy-in twin: its instrument, its main listing's, and the place of the engine trading it among the exchange state's links.
struct ExchangeStateTwin {
    std::uint32_t twin = 0;
    std::uint32_t main = 0;
    std::size_t   engine = 0;
};

// The exchange state. `emit(engine, bytes, length)` says a frame to the sequencer of the engine at that place among
// `engines`, the parts its engines carry as; `gateways` are the parts its gateways say owners as. Each day's exchange state is
// kept in `directory`/YYYYMMDD/<part>.exchangestate, committed once whole (ended) - none where `directory` is empty - and the day taken back is the one the
// trading day asks for, or `from`, YYYYMMDD, where the settings name one: always a day before the one served.
template <typename Emit>
class ExchangeState {
public:
    ExchangeState(Emit emit, std::string directory, std::string from, std::vector<std::string> engines, std::vector<std::string> gateways, std::vector<ExchangeStateTwin> twins)
        : emit_(emit), directory_(std::move(directory)), from_(dated(from)), engines_(std::move(engines)), gateways_(std::move(gateways)), twins_(std::move(twins)) {
        settle();
    }

    // A message heard: the trading day asking for the day before, or what an engine or a gateway carries as its day
    // ends. What an engine says on as it takes an exchange state back - its start and end blank - is the exchange state's own, and passes.
    void heard(std::string_view frame) {
        const char kind = sim::exchange_state::kind_of(frame);
        if (kind == sim::IpcType::ExchangeStateAsked) {
            if (const auto asked = sim::exchange_state::asked_of(frame); asked && (said_ == 0 || asked->date != said_date_)) {   // each sequencer asks; the day is said once
                said_date_ = asked->date;
                say(*asked);
            }
            return;
        }
        if (kind == sim::IpcType::ExchangeStateStart) {
            const auto start = sim::exchange_state::start_of(frame);
            if (!start || start->part.empty()) {
                return;
            }
            // an engine's exchange state is said whole once; a gateway's owners come in a batch as each engine's exchange state ends
            Held& held = held_[start->part];
            if (held.date != start->date || std::find(engines_.begin(), engines_.end(), start->part) != engines_.end()) {
                held = Held{};
                held.date = start->date;
            }
            held.open = true;
            held.count = 0;
            held.sum = sim::exchange_state::basis;
            return;
        }
        if (kind == sim::IpcType::ExchangeStateEnd) {
            const auto end = sim::exchange_state::end_of(frame);
            if (!end || end->part.empty()) {
                return;
            }
            const auto at = held_.find(end->part);
            if (at == held_.end() || !at->second.open) {
                return;
            }
            Held& held = at->second;
            held.open = false;
            if (end->count != held.count || end->checksum != held.sum) {
                throw std::runtime_error("the exchange state heard " + std::to_string(held.count) + " messages of " + end->part + ", and its end counts " + std::to_string(end->count) + " or its checksum differs: refused");
            }
            keep(end->part, held);
            ended(held.date, end->part);
            return;
        }
        const std::string part = part_of(frame, kind);
        const auto at = held_.find(part);
        if (part.empty() || at == held_.end() || !at->second.open) {
            return;
        }
        at->second.count += 1;
        at->second.sum = sim::exchange_state::summed(at->second.sum, frame);
        at->second.frames.emplace_back(frame);
    }

    // How many days' exchange states it has said, and how many orders it said back the last time.
    std::size_t said() const { return said_; }
    std::size_t carried() const { return carried_; }

private:
    // What one part has said of the day ending: its date, its frames - every batch of a gateway's, one after another -
    // and the count and checksum of the batch it is in.
    struct Held {
        std::uint32_t date = 0;
        std::vector<std::string> frames;
        bool open = false;
        std::uint32_t count = 0;
        std::uint64_t sum = sim::exchange_state::basis;
    };

    // What one engine's exchange state holds as a day starts.
    struct Said {
        std::vector<std::string> orders;
        std::vector<std::string> references;
        std::vector<std::string> owners;
        std::vector<std::string> restrictions;
    };

    static std::uint32_t dated(const std::string& text) {
        if (text.empty()) {
            return 0;
        }
        if (text.size() != 8 || !std::all_of(text.begin(), text.end(), [](char c) { return c >= '0' && c <= '9'; })) {
            throw std::runtime_error("[exchange-state] from '" + text + "' is no day; it is YYYYMMDD");
        }
        return static_cast<std::uint32_t>(std::stoul(text));
    }

    static std::chrono::year_month_day ymd_of(std::uint64_t yyyymmdd) {
        return std::chrono::year_month_day{ std::chrono::year(static_cast<int>(yyyymmdd / 10000)), std::chrono::month(static_cast<unsigned>(yyyymmdd / 100 % 100)), std::chrono::day(static_cast<unsigned>(yyyymmdd % 100)) };
    }

    // The part a carried order, reference or owner is of: the board or the gateway that said it.
    static std::string part_of(std::string_view frame, char kind) {
        if (kind == sim::IpcType::ExchangeStateRestriction) {
            const auto restriction = sim::exchange_state::restriction_of(frame);
            return restriction ? restriction->part : std::string();
        }
        return std::string();
    }

    std::string path_of(std::uint32_t date, const std::string& part) const {
        return directory_ + "/" + std::to_string(date) + "/" + part + ".exchangestate";
    }

    // Where a day's exchange state is written until it is whole: beside the day's own directory, which it then becomes.
    std::string written_of(std::uint32_t date) const {
        return directory_ + "/" + std::to_string(date) + ".written";
    }

    // Where a day kept by an earlier run is put while this run's takes its place, and taken back from if this one is stopped
    // between the two.
    std::string superseded_of(std::uint32_t date) const {
        return directory_ + "/" + std::to_string(date) + ".superseded";
    }

    // A day's exchange state is committed once, whole: once each engine has said its own of the day, and each gateway its
    // owners as each engine's ended - an empty batch where it carries none. The day's directory then takes its place in one
    // rename, replacing what an earlier run kept of the day. A venue stopped part way through a day leaves the day kept
    // before it as it was.
    // Decision (coordinator, 2026-12-22): one commit per date, every engine's end and each gateway's batch for each engine
    // (JUDGEMENT; no venue document states it).
    void ended(std::uint32_t date, const std::string& part) {
        if (directory_.empty()) {
            return;
        }
        auto& counts = ended_[date];
        counts[part] += 1;
        for (const auto& engine : engines_) {
            if (counts[engine] < 1) {
                return;
            }
        }
        for (const auto& gateway : gateways_) {
            if (counts[gateway] < engines_.size()) {
                return;
            }
        }
        commit(date);
        ended_.erase(date);
    }

    void commit(std::uint32_t date) {
        const std::string day = directory_ + "/" + std::to_string(date);
        const std::string superseded = superseded_of(date);
        std::filesystem::remove_all(superseded);
        if (std::filesystem::exists(day)) {
            std::filesystem::rename(day, superseded);
        }
        std::filesystem::rename(written_of(date), day);
        std::filesystem::remove_all(superseded);
        std::printf("EXCHANGE STATE committed: %u in %s\n", date, day.c_str());
    }

    // A day left part way through its commit by a run stopped between its two renames: the earlier run's taken back where
    // this run's had not yet taken its place, and let go where it had.
    void settle() {
        if (directory_.empty() || !std::filesystem::is_directory(directory_)) {
            return;
        }
        std::vector<std::filesystem::path> superseded;
        for (const auto& entry : std::filesystem::directory_iterator(directory_)) {
            const std::string name = entry.path().filename().string();
            if (entry.is_directory() && name.size() == 19 && name.substr(8) == ".superseded") {
                superseded.push_back(entry.path());
            }
        }
        for (const auto& path : superseded) {
            const auto day = path.parent_path() / path.filename().string().substr(0, 8);
            if (std::filesystem::exists(day)) {
                std::filesystem::remove_all(path);
            } else {
                std::filesystem::rename(path, day);
            }
        }
    }

    // A part's exchange state kept whole, as its frames: a start, each frame, and an end counting and summing them, each its
    // length first, four bytes, least first. Written where the day is written until it is whole (written_of).
    void keep(const std::string& part, const Held& held) {
        if (directory_.empty()) {
            return;
        }
        std::string text;
        std::uint64_t sum = sim::exchange_state::basis;
        const auto framed = [&](const char* frame, std::size_t size) {
            const auto length = static_cast<std::uint32_t>(size);
            for (int at = 0; at < 4; ++at) {
                text.push_back(static_cast<char>((length >> (8 * at)) & 0xFF));
            }
            text.append(frame, size);
        };
        sim::exchange_state::emit_start(framed, held.date, part);
        for (const auto& frame : held.frames) {
            sum = sim::exchange_state::summed(sum, frame);
            framed(frame.data(), frame.size());
        }
        sim::exchange_state::emit_end(framed, held.date, part, static_cast<std::uint32_t>(held.frames.size()), sum);
        const std::string path = written_of(held.date) + "/" + part + ".exchangestate";
        std::filesystem::create_directories(written_of(held.date));
        {
            std::ofstream out(path, std::ios::binary | std::ios::trunc);
            out.write(text.data(), static_cast<std::streamsize>(text.size()));
            if (!out) {
                throw std::runtime_error("the exchange state cannot write " + path);
            }
        }
        std::printf("EXCHANGE STATE kept: %zu messages of %s in %s\n", held.frames.size(), part.c_str(), path.c_str());
    }

    // A part's exchange state read back: its frames between its start and its end, refused where it is cut short.
    std::vector<std::string> read(const std::string& path, const std::string& part, std::uint32_t date) const {
        std::ifstream in(path, std::ios::binary);
        if (!in) {
            throw std::runtime_error("the exchange state finds no " + path + ": what " + part + " carried on " + std::to_string(date) + " is missing; refused");
        }
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::vector<std::string> frames;
        for (std::size_t at = 0; at < text.size();) {
            if (at + 4 > text.size()) {
                throw std::runtime_error(path + " is cut short: refused");
            }
            std::uint32_t length = 0;
            for (int byte = 0; byte < 4; ++byte) {
                length |= static_cast<std::uint32_t>(static_cast<unsigned char>(text[at + byte])) << (8 * byte);
            }
            at += 4;
            if (at + length > text.size()) {
                throw std::runtime_error(path + " is cut short: refused");
            }
            frames.emplace_back(text.substr(at, length));
            at += length;
        }
        const auto start = frames.empty() ? std::nullopt : sim::exchange_state::start_of(frames.front());
        const auto end = frames.size() < 2 ? std::nullopt : sim::exchange_state::end_of(frames.back());
        if (!start || !end || start->part != part || end->part != part || start->date != date) {
            throw std::runtime_error(path + " does not start and end as " + part + "'s exchange state of " + std::to_string(date) + ": refused");
        }
        std::uint64_t sum = sim::exchange_state::basis;
        for (std::size_t at = 1; at + 1 < frames.size(); ++at) {
            sum = sim::exchange_state::summed(sum, frames[at]);
        }
        if (end->count != frames.size() - 2 || end->checksum != sum) {
            throw std::runtime_error(path + " holds " + std::to_string(frames.size() - 2) + " messages, and its end counts " + std::to_string(end->count) + " or its checksum differs: refused");
        }
        return std::vector<std::string>(frames.begin() + 1, frames.end() - 1);
    }

    // The days kept, oldest first: each a directory named YYYYMMDD.
    std::vector<std::uint32_t> kept_days() const {
        std::vector<std::uint32_t> days;
        if (std::filesystem::is_directory(directory_)) {
            for (const auto& entry : std::filesystem::directory_iterator(directory_)) {
                const std::string name = entry.path().filename().string();
                if (entry.is_directory() && name.size() == 8 && std::all_of(name.begin(), name.end(), [](char c) { return c >= '0' && c <= '9'; })) {
                    days.push_back(static_cast<std::uint32_t>(std::stoul(name)));
                }
            }
        }
        std::sort(days.begin(), days.end());
        return days;
    }

    // What is kept of the day served and of later ones, as where an earlier day is run again: never read, said once for
    // each part by its dates, and left as it is - the day's own until this run keeps its own in its place.
    void ignored(const std::vector<std::uint32_t>& days, std::uint32_t date) const {
        for (const auto* parts : { &engines_, &gateways_ }) {
            for (const auto& part : *parts) {
                std::string dates;
                for (const std::uint32_t day : days) {
                    if (day >= date && std::filesystem::exists(path_of(day, part))) {
                        dates += (dates.empty() ? "" : ", ") + std::to_string(day);
                    }
                }
                if (!dates.empty()) {
                    std::printf("EXCHANGE STATE ignored for %s: %s, kept by an earlier run, and only days before %u are taken back\n", part.c_str(), dates.c_str(), date);
                }
            }
        }
    }

    // The day taken back for the day asked: the one the settings name, or the trading day before; none on a first day,
    // with nothing kept before it. Only a day before the one served is taken back. A newest exchange state before it older than
    // the day asked for is a gap, refused by name.
    std::uint32_t taken_from(const sim::exchange_state::Asked& asked) const {
        if (directory_.empty()) {
            return 0;
        }
        if (from_ >= asked.date && from_ != 0) {
            throw std::runtime_error("[exchange-state] from names " + std::to_string(from_) + ", and the day served is " + std::to_string(asked.date) + ": only a day before it is taken back; refused");
        }
        const std::vector<std::uint32_t> days = kept_days();
        ignored(days, asked.date);
        const std::uint32_t from = from_ != 0 ? from_ : asked.previous;
        if (std::find(days.begin(), days.end(), from) != days.end()) {
            return from;
        }
        if (from_ != 0 && !days.empty()) {
            throw std::runtime_error("[exchange-state] from names " + std::to_string(from_) + ", and " + directory_ + " keeps none of that day: refused");
        }
        const auto later = std::lower_bound(days.begin(), days.end(), asked.date);
        if (later == days.begin()) {
            std::printf("EXCHANGE STATE keeps no day before %u: it starts as a first day\n", asked.date);
            return 0;
        }
        if (asked.previous == 0) {
            return *std::prev(later);   // no calendar: the newest day kept before the day served is the trading day before it
        }
        throw std::runtime_error("the exchange state is asked for " + std::to_string(from) + ", and its newest exchange state before " + std::to_string(asked.date) + " in " + directory_ + " is " + std::to_string(*std::prev(later)) + ": a gap, refused; [exchange-state] from names the day to take back");
    }

    // The day before, said back to each engine as the trading day asks: what lives on of each board's orders, each
    // book's reference - a twin's its main listing's close - and whose each order is, between a start and an end of
    // their count and checksum, their part blank.
    void say(const sim::exchange_state::Asked& asked) {
        const std::uint32_t from = taken_from(asked);
        std::vector<Said> said(engines_.size());
        std::map<std::uint32_t, std::int64_t> closes;
        std::map<std::uint64_t, std::size_t> engine_of;
        std::size_t let_go = 0;
        carried_ = 0;
        if (from != 0) {
            for (std::size_t engine = 0; engine < engines_.size(); ++engine) {
                for (auto& frame : read(path_of(from, engines_[engine]), engines_[engine], from)) {
                    const char kind = sim::exchange_state::kind_of(frame);
                    if (kind == sim::IpcType::ExchangeStateRestriction) {   // kept through the next trading day: the day before's are said back whole
                        said[engine].restrictions.push_back(std::move(frame));
                    }
                }
            }
        }
        for (std::size_t engine = 0; engine < engines_.size(); ++engine) {
            auto to = [&](const char* bytes, std::size_t size) { emit_(engine, bytes, size); };
            std::uint32_t count = 0;
            std::uint64_t sum = sim::exchange_state::basis;
            sim::exchange_state::emit_start(to, asked.date, std::string_view{});
            for (const auto* frames : { &said[engine].orders, &said[engine].references, &said[engine].owners, &said[engine].restrictions }) {
                for (const auto& frame : *frames) {
                    sum = sim::exchange_state::summed(sum, frame);
                    ++count;
                    emit_(engine, frame.data(), frame.size());
                }
            }
            sim::exchange_state::emit_end(to, asked.date, std::string_view{}, count, sum);
            carried_ += said[engine].orders.size();
            std::printf("EXCHANGE STATE said to %s: %zu orders, %zu references, %zu owners, %zu restrictions of %u, for %u\n", engines_[engine].c_str(), said[engine].orders.size(), said[engine].references.size(), said[engine].owners.size(), said[engine].restrictions.size(), from, asked.date);
        }
        if (let_go > 0) {
            std::printf("EXCHANGE STATE let go: %zu orders past their days\n", let_go);
        }
        ++said_;
    }

    Emit emit_;
    std::string directory_;
    std::uint32_t from_ = 0;
    std::vector<std::string> engines_;
    std::vector<std::string> gateways_;
    std::vector<ExchangeStateTwin> twins_;
    std::map<std::string, Held> held_;   // each part's exchange state of the day ending, by its part
    std::map<std::uint32_t, std::map<std::string, std::size_t>> ended_;   // each day not yet committed: how often each part has ended it
    std::size_t said_ = 0;
    std::size_t carried_ = 0;
    std::uint32_t said_date_ = 0;   // the day it said last, which a second sequencer's asking says not again
};

}   // namespace sim::components