#pragma once

#include <cerrno>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <unistd.h>

namespace sim::restart {

// Where a file is written before it takes its place: beside it, under a name of this process's own,
// so two processes writing the same file at once each write their own and neither renames the other's
// away.
inline std::string written_by_this_process(const std::string& path) {
    return path + ".new." + std::to_string(::getpid());
}

// Written whole, beside where it goes.
inline void write_whole(const std::string& written, const std::string& text, const char* what) {
    std::ofstream out(written, std::ios::trunc);
    out << text << '\n';
    out.flush();
    if (!out) {
        throw std::runtime_error(std::string("cannot keep ") + what + " in " + written);
    }
}

// A file replaced whole: written beside it and renamed over it, so one read at any moment holds
// either what was there or what replaces it, never part of either.
inline void replace(const std::string& path, const std::string& text, const char* what) {
    const std::string written = written_by_this_process(path);
    write_whole(written, text, what);
    std::filesystem::rename(written, path);
}

// A file kept by whichever process writes it first, and read by every other: written beside it and
// linked into place, which fails where it is there already - another process came first - and that
// one's is then the file. What the file holds, either way.
inline std::string first(const std::string& path, const std::string& text, const char* what) {
    const std::string written = written_by_this_process(path);
    write_whole(written, text, what);
    const bool placed = ::link(written.c_str(), path.c_str()) == 0;
    const int failed = errno;
    ::unlink(written.c_str());
    if (placed) {
        return text;
    }
    if (failed != EEXIST) {
        throw std::runtime_error(std::string("cannot keep ") + what + " in " + path + ": " + std::strerror(failed));
    }

    std::string kept;
    if (std::ifstream in(path); in >> kept) {
        return kept;
    }
    throw std::runtime_error(std::string("cannot read ") + what + " from " + path);
}

// What the venue's journals hold, each stated first in a journal as its protocol states it (Omi.Link.Statement): a journal
// written in another - by a build of another version of it - is refused rather than read as this one's.
struct Statement {
    std::string_view opening;   // the same in every journal
    std::string_view holds;     // what this one holds
    std::string_view ending;    // what ends what it holds
};
inline constexpr Statement journal_statement{"journal of ", "Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026", "\012"};
inline constexpr Statement inputs_statement{"journal of ", "Nasdaq.NsmEquities.Orders.Ouch.v5.0, Nasdaq.NsmEquities.OrderEntry.Fix.v4.2 and Nasdaq.NsmEquities.CompleteMatchingEngine.Ipc.v2026", "\012"};

// A journal's statement, whole.
inline std::string statement(const Statement& stating) {
    return std::string(stating.opening) + std::string(stating.holds) + std::string(stating.ending);
}

// How many of a journal's first bytes state what it holds: none where it holds nothing, or was cut short before its statement
// was whole - its keeper (keeps) then empties it, to start it again. One stating another protocol, or none, is refused.
inline std::size_t stated(const std::string& path, std::string_view content, const Statement& stating, bool keeps = true) {
    const std::string said = statement(stating);
    if (content.size() < said.size() && said.compare(0, content.size(), content) == 0) {
        if (keeps && !content.empty()) std::filesystem::resize_file(path, 0);
        return 0;
    }
    if (content.substr(0, said.size()) == said) return said.size();
    const auto end = content.find(stating.ending, stating.opening.size());
    if (content.substr(0, stating.opening.size()) == stating.opening && end != std::string_view::npos) {
        throw std::runtime_error(path + " holds " + std::string(content.substr(stating.opening.size(), end - stating.opening.size())) + "; this build speaks " + std::string(stating.holds) + ": refused");
    }
    throw std::runtime_error(path + " states no protocol it holds, written before journals stated theirs: refused");
}

// A journal opened to write after what it holds states what it holds first, where it holds nothing yet.
inline void state(std::FILE* out, const std::string& path, const Statement& stating, std::size_t stated_bytes) {
    if (stated_bytes > 0) return;
    const std::string said = statement(stating);
    if (std::fwrite(said.data(), 1, said.size(), out) != said.size() || std::fflush(out) != 0) throw std::runtime_error("cannot write " + path);
}

// A served venue's journal: every message its sequencer put in order, one after another, framed as
// the Ipc frames it ([length u16][type u8][struct]), after its statement of the Ipc (journal_statement). Opened on one already there it holds the day
// so far - every whole frame in it, a frame cut short at its end let go - and what is written
// after carries that day on. Opened where there is none, the day is new.
class Journal {
public:
    explicit Journal(std::string path) : path_(std::move(path)) {
        recovered();
        out_ = std::fopen(path_.c_str(), "ab");
        if (out_ == nullptr) throw std::runtime_error("cannot write the journal " + path_);
        state(out_, path_, journal_statement, stated_);
    }

    ~Journal() {
        if (out_ != nullptr) std::fclose(out_);
    }

    Journal(const Journal&)            = delete;
    Journal& operator=(const Journal&) = delete;

    const std::string& path() const { return path_; }

    // How many messages the day it was opened on holds.
    std::size_t held() const { return starts_.size(); }

    // The day it was opened on, each message as it was put in order, then let go: it is handed on once.
    template <typename Each>
    void hand(Each each) {
        for (std::size_t at = 0; at < starts_.size(); ++at) {
            const std::size_t end = at + 1 < starts_.size() ? starts_[at + 1] : day_.size();
            each(day_.data() + starts_[at], end - starts_[at]);
        }
        day_.clear();
        day_.shrink_to_fit();
        starts_.clear();
        starts_.shrink_to_fit();
    }

    // A message put in order, after the day so far.
    void write(const char* frame, std::size_t length) {
        if (std::fwrite(frame, 1, length, out_) != length) throw std::runtime_error("cannot write the journal " + path_);
        unflushed_ = true;
    }

    // What was written handed to the system, before anything of it is said: a process killed then loses none of it. One
    // the system does not take is said by stopping: what its reader would be told is not kept.
    void flush() {
        if (!unflushed_) return;
        if (std::fflush(out_) != 0) throw std::runtime_error("cannot write the journal " + path_);
        unflushed_ = false;
    }

private:
    // The day so far, from a journal already there: every whole frame in it. A frame cut short at
    // its end - the sequencer stopped part way through writing it - is let go, so the day carries on
    // from a whole one.
    void recovered() {
        std::ifstream in(path_, std::ios::binary);
        if (!in) return;
        day_.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
        in.close();

        stated_ = stated(path_, std::string_view(day_.data(), day_.size()), journal_statement);
        if (stated_ == 0) day_.clear();
        std::size_t at = stated_;
        while (day_.size() - at >= 3) {
            std::uint16_t counted = 0;
            std::memcpy(&counted, day_.data() + at + 0, 2);
            const std::size_t size = 2 + std::size_t{counted};
            if (counted < 1 || day_.size() - at < size) break;
            starts_.push_back(at);
            at += size;
        }
        if (at < day_.size()) {
            std::printf("JOURNAL %zu bytes of a message cut short let go from %s\n", day_.size() - at, path_.c_str());
            day_.resize(at);
            std::filesystem::resize_file(path_, at);
        }
    }

    std::string              path_;
    std::FILE*               out_ = nullptr;
    std::vector<char>        day_;                 // the day it was opened on, until it is handed on
    std::vector<std::size_t> starts_;              // where each of its messages starts
    bool                     unflushed_ = false;   // written since the system was last handed it
    std::size_t              stated_ = 0;          // the bytes of its statement of what it holds
};

// What a component that decides an order - a sequencer, the outbound sequencer - has to say of it this pass, held until its
// journal is with the system: kept first, then said, each to where it was bound, in the order held. Said before it was
// kept, what a component killed in between had said would be missing from its journal, and the day carried on from that
// journal would give the same place to something else.
class Unsaid {
public:
    void hold(std::size_t to, const char* bytes, std::size_t length) {
        bytes_.append(bytes, length);
        ends_.push_back({ to, bytes_.size() });
    }

    // Everything held said, then let go: say(to, bytes, length).
    template <typename Say>
    void say(Say say) {
        std::size_t at = 0;
        for (const auto& each : ends_) {
            say(each.to, bytes_.data() + at, each.end - at);
            at = each.end;
        }
        bytes_.clear();
        ends_.clear();
    }

private:
    struct End {
        std::size_t to;    // where it is bound
        std::size_t end;   // where it ends in bytes_
    };
    std::string      bytes_;   // what is held, one message after another, kept so it costs no allocation once grown
    std::vector<End> ends_;
};

// The day a journal another component keeps holds, each whole message in the order it was put, read and never
// written: a message cut short at its end is left for its keeper to let go. How many it read; none where there is no
// journal yet, or its statement of what it holds is not yet whole; one stating another protocol is refused. The trading day reads back its decisions this way from its first engine's sequencer.
template <typename Each>
inline std::size_t read_journal(const std::string& path, Each each) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return 0;
    const std::vector<char> day((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::size_t at = stated(path, std::string_view(day.data(), day.size()), journal_statement, false);
    if (at == 0) return 0;
    std::size_t read = 0;
    while (day.size() - at >= 3) {
        std::uint16_t counted = 0;
        std::memcpy(&counted, day.data() + at, 2);
        const std::size_t size = 2 + std::size_t{counted};
        if (counted < 1 || day.size() - at < size) break;
        each(std::string_view(day.data() + at, size));
        at += size;
        ++read;
    }
    return read;
}

// When a served venue's day started: kept the first time the day is served, read back each time
// after, so a day started again carries on at the time it had reached rather than starting over.
// Nanoseconds since the Unix epoch.
//
// The first time, several components serve the day at once, and they must agree on when it began:
// so it is the one moment the launcher gave them all (SIM_CLOCK_ANCHOR), where it gave one, and
// only otherwise this process's now; and the first of them to keep it decides it for every other
// (first). A component started on its own, by hand, keeps its own now.
inline std::chrono::system_clock::time_point day_started(const std::string& path) {
    long long kept = 0;
    if (std::ifstream in(path); in >> kept)
        return std::chrono::system_clock::time_point(std::chrono::duration_cast<std::chrono::system_clock::duration>(std::chrono::nanoseconds(kept)));

    const char* anchor = std::getenv("SIM_CLOCK_ANCHOR");
    const long long began = anchor != nullptr && *anchor != '\0'
        ? std::stoll(anchor)
        : std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count();

    kept = std::stoll(first(path, std::to_string(began), "the day's start"));
    return std::chrono::system_clock::time_point(std::chrono::duration_cast<std::chrono::system_clock::duration>(std::chrono::nanoseconds(kept)));
}

// The numbers a served venue's gateway gives the orders it admits, kept across its being started
// again: it takes a block of them at a time and keeps where the next block starts before giving any
// of this one, so a gateway stopped at any moment - killed, even - never gives a number twice.
// Started again, it skips what was left of the block it had.
class Numbers {
public:
    static constexpr std::uint64_t block = 4096;

    explicit Numbers(std::string path) : path_(std::move(path)) {
        unsigned long long kept = 0;
        if (std::ifstream in(path_); in >> kept) next_ = kept;
        reserved_ = next_;
    }

    // The next number, from the block it holds or the next one, kept first.
    std::uint64_t next() {
        if (next_ == reserved_) {
            reserved_ = next_ + block;
            replace(path_, std::to_string(reserved_), "the gateway's numbers");
        }
        return next_++;
    }

private:
    std::string   path_;
    std::uint64_t next_     = 1;   // the number the next order is given
    std::uint64_t reserved_ = 1;   // the first number past the block it holds
};

// What a gateway keeping a journal took in, one input after another, each [kind u8][time i64][connection u64][length u32]
// [bytes]: 'C' a connection opened, 'B' bytes from it, 'D' it gone, 'E' an engine event, framed as its Ipc frames it;
// and an order router's, of a client: 'L' its login taken at the router's target, at a message's number, 'A' an answer of
// the target's, 'T' the time its session told it something by;
// the time the venue's clock read as the gateway took it; after its statement of what it holds (inputs_statement). Opened on one already there it holds the day so far - every
// whole input in it, one cut short at its end let go - and what is written after carries that day on.
class Inputs {
public:
    struct Input {
        char kind;
        std::int64_t at;
        std::uint64_t connection;
        std::string bytes;
    };

    explicit Inputs(std::string path) : path_(std::move(path)) {
        recovered();
        out_ = std::fopen(path_.c_str(), "ab");
        if (out_ == nullptr) throw std::runtime_error("cannot write the gateway's journal " + path_);
        state(out_, path_, inputs_statement, stated_);
    }

    ~Inputs() {
        if (out_ != nullptr) std::fclose(out_);
    }

    Inputs(const Inputs&)            = delete;
    Inputs& operator=(const Inputs&) = delete;

    // The day it was opened on, each input in the order it was taken, handed on once.
    std::vector<Input> taken() { return std::move(day_); }

    // An input taken, after the day so far.
    void write(char kind, std::int64_t at, std::uint64_t connection, const char* bytes, std::size_t length) {
        const auto counted = static_cast<std::uint32_t>(length);
        char head[header];
        head[0] = kind;
        std::memcpy(head + 1, &at, sizeof at);
        std::memcpy(head + 9, &connection, sizeof connection);
        std::memcpy(head + 17, &counted, sizeof counted);
        if (std::fwrite(head, 1, header, out_) != header || (length > 0 && std::fwrite(bytes, 1, length, out_) != length))
            throw std::runtime_error("cannot write the gateway's journal " + path_);
        unflushed_ = true;
    }

    // What was written handed to the system: a process killed then loses none of it.
    void flush() {
        if (!unflushed_) return;
        std::fflush(out_);
        unflushed_ = false;
    }

private:
    static constexpr std::size_t header = 21;

    // The day so far, from a journal already there: every whole input in it. One cut short at its end - the gateway
    // stopped part way through writing it - is let go, so the day carries on from a whole one.
    void recovered() {
        std::ifstream in(path_, std::ios::binary);
        if (!in) return;
        const std::string held((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        in.close();

        stated_ = stated(path_, held, inputs_statement);
        if (stated_ == 0) return;
        std::size_t at = stated_;
        while (held.size() - at >= header) {
            Input input{ held[at], 0, 0, {} };
            std::uint32_t counted = 0;
            std::memcpy(&input.at, held.data() + at + 1, sizeof input.at);
            std::memcpy(&input.connection, held.data() + at + 9, sizeof input.connection);
            std::memcpy(&counted, held.data() + at + 17, sizeof counted);
            if (held.size() - at - header < counted) break;
            input.bytes.assign(held.data() + at + header, counted);
            day_.push_back(std::move(input));
            at += header + counted;
        }
        if (at < held.size()) {
            std::printf("JOURNAL %zu bytes of an input cut short let go from %s\n", held.size() - at, path_.c_str());
            std::filesystem::resize_file(path_, at);
        }
    }

    std::string        path_;
    std::FILE*         out_ = nullptr;
    std::vector<Input> day_;                 // the day it was opened on, until it is handed on
    bool               unflushed_ = false;   // written since the system was last handed it
    std::size_t        stated_ = 0;          // the bytes of its statement of what it holds
};

}